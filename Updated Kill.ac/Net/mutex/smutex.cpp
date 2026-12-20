#include "pch.h"
#include "smutex.hpp"
#include <Windows.h>

//forward declaration
typedef struct _KSYSTEM_TIME {
    unsigned long LowPart;
    long High1Time;
    long High2Time;
} KSYSTEM_TIME, * PKSYSTEM_TIME;

typedef struct _KUSER_SHARED_DATA {
    unsigned long TickCountLowDeprecated;
    unsigned long TickCountMultiplier;

    volatile KSYSTEM_TIME InterruptTime;
    volatile KSYSTEM_TIME SystemTime;
    volatile KSYSTEM_TIME TimeZoneBias;
} KUSER_SHARED_DATA, * PKUSER_SHARED_DATA;

inline float system_time() {
    LARGE_INTEGER systime;
    auto& usrhd_systemtime = ((KUSER_SHARED_DATA*)(0x7ffe0000))->SystemTime;

    do {
        systime.HighPart = usrhd_systemtime.High1Time;
        systime.LowPart = usrhd_systemtime.LowPart;
    } while (systime.HighPart != usrhd_systemtime.High2Time);

    constexpr auto MSPERSEC = 1000ll;
    constexpr auto SECSPERDAY = 86400ll;
    constexpr auto TICKSPERSEC = 10000000ll;
    constexpr auto TICKSPERMSEC = 10000ll;

    auto ms_sincestart = systime.QuadPart / TICKSPERMSEC;
    auto weekly_time = ms_sincestart % (SECSPERDAY * MSPERSEC * 7);
    return weekly_time / 1000.f;
}


namespace rb {

#pragma optimize(off, "")
    void smutex::lock() {
        lock_cnt++;

        float timeout = 0.2f;
        if (lock_cnt - unlock_cnt > 1 && locked)
            timeout = 0.5f;

        auto enter_time = system_time();
        auto check_timedout = [&]() {
            return system_time() - enter_time > timeout;
        };

        for (;;) {
            if (check_timedout()) {
                // #ifdef _DEBUG
                //  Shouldn't happen

                // #endif
                unlock();
            }

            while (locked.load(std::memory_order_relaxed)) {
                yield_processor();

                if (check_timedout())
                    unlock();
            }

            if (try_lock())
                break;
        }
    }

    bool smutex::try_lock() {
        return locked.exchange(true, std::memory_order_acquire) == false;
    }

    void smutex::unlock() {
        unlock_cnt++;
        locked.store(false, std::memory_order_release);
    }
#pragma optimize(off, "")

} // namespace rb