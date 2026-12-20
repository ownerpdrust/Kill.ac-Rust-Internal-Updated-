#ifndef TIDMAP_ENTRIES_PER_BUCKET
#define TIDMAP_ENTRIES_PER_BUCKET 4   
#endif
#ifndef TIDMAP_MAX_COUNT
#define TIDMAP_MAX_COUNT 0xFFFFFFFFu  
#endif

static __forceinline LONG64 tidmap_atomic_load64(volatile LONG64* p) {
    return InterlockedCompareExchange64(p, 0, 0);
}

static __forceinline uint32_t tidmap_hash32(uint32_t x) {
    return x * 2654435761u;
}

static __forceinline LONG64 tidmap_pack(DWORD tid, uint32_t count) {
    return ((LONG64)tid << 32) | (LONG64)count;
}
static __forceinline DWORD     tidmap_unpack_tid(LONG64 v) { return (DWORD)(v >> 32); }
static __forceinline uint32_t  tidmap_unpack_count(LONG64 v) { return (uint32_t)(v & 0xFFFFFFFFu); }

static __forceinline int tidmap_is_pow2(uint32_t x) { return x && ((x & (x - 1)) == 0); }
static __forceinline uint32_t tidmap_sat_add(uint32_t a, uint32_t b) {
    uint64_t s = (uint64_t)a + (uint64_t)b;
    return (s > TIDMAP_MAX_COUNT) ? TIDMAP_MAX_COUNT : (uint32_t)s;
}
static __forceinline uint32_t tidmap_sat_sub(uint32_t a, uint32_t b) {
    return (a < b) ? 0u : (a - b);
}

typedef struct TidMap {
    volatile LONG64* page;
    uint32_t         buckets;
    uint32_t         mask;
    size_t           page_size;
} TidMap;

inline size_t TidMap_Capacity(const TidMap* m) {
    return m ? (size_t)m->buckets * (size_t)TIDMAP_ENTRIES_PER_BUCKET : 0;
}

static __forceinline void tidmap_dedup_merge(volatile LONG64* bucket, int canonical_idx) {
    LONG64 canon = tidmap_atomic_load64(&bucket[canonical_idx]);
    if (!canon) return;
    const DWORD tid = tidmap_unpack_tid(canon);

    for (int i = 0; i < TIDMAP_ENTRIES_PER_BUCKET; ++i) {
        if (i == canonical_idx) continue;

        for (;;) {
            LONG64 dup = tidmap_atomic_load64(&bucket[i]);
            if (!dup || tidmap_unpack_tid(dup) != tid) break;

            uint32_t dup_cnt = tidmap_unpack_count(dup);
            if (dup_cnt == 0) {

                if (InterlockedCompareExchange64(&bucket[i], 0, dup) == dup) break;
                else continue;
            }

            for (;;) {
                LONG64 cur_canon = tidmap_atomic_load64(&bucket[canonical_idx]);
                if (!cur_canon || tid != tidmap_unpack_tid(cur_canon)) goto next_slot;
                uint32_t c = tidmap_unpack_count(cur_canon);
                uint32_t new_c = tidmap_sat_add(c, dup_cnt);
                LONG64 new_canon = tidmap_pack(tid, new_c);
                if (InterlockedCompareExchange64(&bucket[canonical_idx], new_canon, cur_canon) == cur_canon) {

                    if (InterlockedCompareExchange64(&bucket[i], 0, dup) == dup) break;

                    break;
                }

            }
        }
    next_slot:
        (void)0;
    }

    for (int i = 0; i < TIDMAP_ENTRIES_PER_BUCKET; ++i) {
        if (i == canonical_idx) continue;
        LONG64 v = tidmap_atomic_load64(&bucket[i]);
        if (v == canon && i > canonical_idx) {
            (void)InterlockedCompareExchange64(&bucket[i], 0, v);
        }
    }
}

inline int TidMap_Enter(TidMap* m, DWORD tid) {
    if (!m || !m->page || tid == 0) return 0;

    const uint32_t b = tidmap_hash32(tid) & m->mask;
    volatile LONG64* const bucket = m->page + (size_t)b * (size_t)TIDMAP_ENTRIES_PER_BUCKET;

    for (int i = 0; i < TIDMAP_ENTRIES_PER_BUCKET; ++i) {
        volatile LONG64* slot = &bucket[i];
        LONG64 cur = tidmap_atomic_load64(slot);
        if (!cur) continue;
        if (tidmap_unpack_tid(cur) == tid) {
            for (;;) {
                uint32_t cnt = tidmap_unpack_count(cur);
                uint32_t new_cnt = tidmap_sat_add(cnt, 1);
                LONG64 newv = tidmap_pack(tid, new_cnt);
                LONG64 prev = InterlockedCompareExchange64(slot, newv, cur);
                if (prev == cur) {
                    tidmap_dedup_merge(bucket, i);
                    return 1;
                }
                cur = prev;
                if (!cur || tidmap_unpack_tid(cur) != tid) break;
            }
        }
    }

    for (int i = 0; i < TIDMAP_ENTRIES_PER_BUCKET; ++i) {
        volatile LONG64* slot = &bucket[i];
        LONG64 want = tidmap_pack(tid, 1u);
        if (InterlockedCompareExchange64(slot, want, 0) == 0) {
            tidmap_dedup_merge(bucket, i);
            return 1;
        }
    }

    for (int i = 0; i < TIDMAP_ENTRIES_PER_BUCKET; ++i) {
        volatile LONG64* slot = &bucket[i];
        LONG64 cur = tidmap_atomic_load64(slot);
        if (cur && tidmap_unpack_count(cur) == 0) {
            LONG64 want = tidmap_pack(tid, 1u);
            if (InterlockedCompareExchange64(slot, want, cur) == cur) {
                tidmap_dedup_merge(bucket, i);
                return 1;
            }
        }
    }

    return 0;
}

inline int TidMap_Leave(TidMap* m, DWORD tid) {
    if (!m || !m->page || tid == 0) return 0;

    const uint32_t b = tidmap_hash32(tid) & m->mask;
    volatile LONG64* const bucket = m->page + (size_t)b * (size_t)TIDMAP_ENTRIES_PER_BUCKET;

    for (int i = 0; i < TIDMAP_ENTRIES_PER_BUCKET; ++i) {
        volatile LONG64* slot = &bucket[i];
        LONG64 cur = tidmap_atomic_load64(slot);
        if (!cur || tidmap_unpack_tid(cur) != tid) continue;

        for (;;) {
            uint32_t cnt = tidmap_unpack_count(cur);
            if (cnt == 0) {

                return 0;
            }
            uint32_t new_cnt = cnt - 1u;
            LONG64 newv = tidmap_pack(tid, new_cnt);
            LONG64 prev = InterlockedCompareExchange64(slot, newv, cur);
            if (prev == cur) {

                return 1;
            }
            cur = prev;
            if (!cur || tidmap_unpack_tid(cur) != tid) break;
        }

        i = -1;
    }
    return 0;
}

inline int TidMap_GetCount(const TidMap* m, DWORD tid, uint32_t* out_count) {
    if (!m || !m->page || tid == 0) return 0;
    const uint32_t b = tidmap_hash32(tid) & m->mask;
    volatile LONG64* const bucket = m->page + (size_t)b * (size_t)TIDMAP_ENTRIES_PER_BUCKET;

    uint64_t sum = 0;
    int seen = 0;
    for (int i = 0; i < TIDMAP_ENTRIES_PER_BUCKET; ++i) {
        LONG64 cur = tidmap_atomic_load64(&bucket[i]);
        if (!cur || tidmap_unpack_tid(cur) != tid) continue;
        seen = 1;
        sum += (uint64_t)tidmap_unpack_count(cur);
    }
    if (!seen) return 0;
    if (out_count) *out_count = (sum > TIDMAP_MAX_COUNT) ? TIDMAP_MAX_COUNT : (uint32_t)sum;
    return 1;
}

inline int TidMap_IsSetFast(const TidMap* m, DWORD tid) {
    if (!m || !m->page || tid == 0) return 0;
    const uint32_t b = tidmap_hash32(tid) & m->mask;
    volatile LONG64* const bucket = m->page + (size_t)b * (size_t)TIDMAP_ENTRIES_PER_BUCKET;

    for (int i = 0; i < TIDMAP_ENTRIES_PER_BUCKET; ++i) {
        LONG64 cur = tidmap_atomic_load64(&bucket[i]);
        if (!cur || tidmap_unpack_tid(cur) != tid) continue;
        if (tidmap_unpack_count(cur) > 0) return 1;
    }
    return 0;
}

inline void TidMap_Clear(TidMap* m) {
    if (!m || !m->page) return;
    const size_t qwords = m->page_size / sizeof(LONG64);
    for (size_t i = 0; i < qwords; ++i) {
        InterlockedExchange64(&m->page[i], 0);
    }
}