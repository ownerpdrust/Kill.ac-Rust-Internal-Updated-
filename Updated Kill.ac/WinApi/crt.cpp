#include "pch.h"


#define EX_FUNC(func, modee, pattern)                                                                                 \
    []() -> decltype(&func) {                                                                                          \
        auto mod   = LI_MODULE(modee).get();                                              \
        auto result = Memory::IDAScan((void*)mod, _(pattern));                                                                 \
        return reinterpret_cast<decltype(&func)>(result);                                                              \
    }()


extern "C" void* __cdecl malloc(size_t size)
{
    // static auto fn = LI_FN(malloc).in_safe(crtbaseModule.get());
    // PMALLOC_HEADER mhdr     = NULL;
    // const size_t   new_size = size + sizeof(MALLOC_HEADER);

    // mhdr = (PMALLOC_HEADER)LI_FN(RtlAllocateHeap).nt_cached()(M_PROCESSHEAP, 0x00000008, new_size);
    // if (mhdr)
    // {
    //     mhdr->Magic = MALLOC_MAGIC;
    //     mhdr->Size  = size;
    //     return GET_MALLOC_ADDRESS(mhdr);
    // }
    // return nullptr;

    // static auto fn = []() -> decltype(&malloc) {

    // }();

    // static auto mod    = (void*)mem ::GetModuleAddressEX(Ryb<CompileTimeFnv1aHash(L"UnityPlayer.dll")>::value);
    // static auto result = Forza ::IDAScan(mod, "40 53 48 83 EC ? 48 8B D9 48 83 F9");
    // auto        fn     = reinterpret_cast<decltype(&malloc)>(result);
 //  uwd_engine::gwd_nigger.generate
#ifdef DEBUG
    using LocalP = void* (*)(size_t);
    static auto fn = EX_FUNC(malloc, ("UnityPlayer.dll"), "40 53 48 83 EC ? 48 8B D9 48 83 F9");

    static auto func_info = uwd_engine::gwd_nigger.generate(fn);

    return uwd_engine::gwd_nigger.call<void*>(&func_info, size);
#else
    return o1heapAllocate(gHeap, size);
#endif


    // return safe.call<void*>(fn, size);
}


extern "C" void __cdecl free(void* block)
{
    // auto ss = block;
    // LI_FN(RtlFreeHeap).nt_cached()(M_PROCESSHEAP, 0, GET_MALLOC_HEADER(ss));

#ifdef DEBUG
    using LocalP = void (*)(void*);
    static auto fn = EX_FUNC(free, ("UnityPlayer.dll"), "C7 44 24 ? ? ? ? ? 8B 44 24 ? E9 ? ? ? ? CC");

    static auto func_info = uwd_engine::gwd_nigger.generate(fn);

    return uwd_engine::gwd_nigger.call<void>(&func_info, block);
#else
    return o1heapFree(gHeap, block);
#endif

    // static auto fn = EX_FUNC(free, ("UnityPlayer.dll"), "C7 44 24 ? ? ? ? ? 8B 44 24 ? E9 ? ? ? ? CC");
   //  safe.call<void*>(fn, block);
}

extern "C" void* __cdecl realloc(void* block, size_t size)
{
    // if (!block)
    //     return malloc(size);
    // else if (size == 0)
    // {
    //     free(block);
    //     return nullptr;
    // }
    // else
    // {
    //     size_t old_size = GET_MALLOC_SIZE(block);
    //     if (size <= old_size)
    //         return block;
    //     else
    //     {
    //         void* new_ptr = malloc(size);
    //         if (new_ptr)
    //         {
    //             memcpy(new_ptr, block, old_size);
    //             free(block);
    //             return new_ptr;
    //         }
    //     }
    // }
    // return nullptr;

    using LocalP = void* (*)(void*, size_t);
    static auto fn =
        EX_FUNC(realloc, ("UnityPlayer.dll"), "48 89 5C 24 ? 57 48 83 EC ? 48 8B DA 48 8B F9 48 85 C9 75 ? 48 8B CA");
    static auto func_info = uwd_engine::gwd_nigger.generate(fn);

    return uwd_engine::gwd_nigger.call<void*>(&func_info, block, size);


    // return safe.call<void*>(fn, block, size);
}

void* __cdecl operator new(size_t size)
{
    return malloc(size);
}

void* __cdecl operator new[](size_t size)
{
    return malloc(size);
}

void __cdecl operator delete(void* ptr) noexcept
{
    free(ptr);
}

void __cdecl operator delete(void* ptr, size_t) noexcept
{
    free(ptr);
}

void __cdecl operator delete[](void* ptr) noexcept
{
    free(ptr);
}

void* operator new[](size_t size, const char*, int, unsigned, const char*, int)
{
    return malloc(size);
}

void* operator new[](size_t size, size_t, size_t, const char*, int, unsigned, const char*, int)
{
    return malloc(size);
}


#pragma function( memset )
void* memset(void* destination, int value, std::size_t size)
{
    const auto dst = static_cast<std::uint8_t*>(destination);
    const auto val = static_cast<std::uint8_t>(value);

    __stosb(dst, val, size);
    return destination;
}
#pragma optimize("", off)
#pragma function( memcpy )
void* memcpy(void* destination, const void* source, std::size_t size)
{
    const auto dst = static_cast<std::uint8_t*>(destination);
    const auto src = static_cast<const std::uint8_t*>(source);

    __movsb(dst, src, size);
    return destination;
}
#pragma optimize("", on)

#pragma optimize("", off) // or the loop below gets turned back into a call to memmove
#pragma function( memmove )
void* memmove(void* destination, const void* source, std::size_t size)
{
    const auto dst = static_cast<std::uint8_t*>(destination);
    const auto src = static_cast<const std::uint8_t*>(source);

    // moving data up over itself has to copy from the end, or the first bytes are smeared over the rest
    if (dst > src && dst < src + size)
    {
        for (std::size_t i = size; i != 0; --i)
            dst[i - 1] = src[i - 1];
        return destination;
    }

    __movsb(dst, src, size);
    return destination;
}
#pragma optimize("", on)

#pragma function( memcmp )
int memcmp(const void* rcx, const void* rdx, std::size_t size)
{
    if (size > 0)
    {
        const unsigned char* first = reinterpret_cast<const unsigned char*>(rcx);
        const unsigned char* second = reinterpret_cast<const unsigned char*>(rdx);

        if (first && second)
        {
            do
            {
                if (*first++ != *second++)
                    return (*--first - *--second);
            } while (--size != 0);
        }
    }

    return 0;
}

#pragma function( memchr )
const void* memchr(const void* rcx, int character, std::size_t size)
{
    if (size > 0)
    {
        const char* data = reinterpret_cast<const char*>(rcx);

        if (data)
        {
            do
            {
                if (*data++ == character)
                    return (void*)(data - 1);
            } while (--size != 0);
        }
    }

    return 0;
}

constexpr float XM_PI = 3.141592654f;
constexpr float XM_2PI = 6.283185307f;
constexpr float XM_1DIVPI = 0.318309886f;
constexpr float XM_1DIV2PI = 0.159154943f;
constexpr float XM_PIDIV2 = 1.570796327f;
constexpr float XM_PIDIV4 = 0.785398163f;

#define GET_FLOAT_WORD( i, d )  \
  do {                          \
    ieee_float_shape_type gf_u; \
    gf_u.value = ( d );         \
    ( i ) = gf_u.word;          \
  } while ( 0 )

#define SET_FLOAT_WORD( d, i )  \
  do {                          \
    ieee_float_shape_type sf_u; \
    sf_u.word = ( i );          \
    ( d ) = sf_u.value;         \
  } while ( 0 )

#define IS_DIGIT( character ) ( character >= '0' && character <= '9' )

//
// [ procedure ] implementation
//

union ieee_float_shape_type
{
    float value;
    std::uint32_t word;
};

#pragma function( roundf )
float roundf(float x)
{
    std::uint32_t w;
    GET_FLOAT_WORD(w, x);

    const auto exponent_less_127 = static_cast<std::int32_t>((w & 0x7f800000) >> 23) - 127;

    if (exponent_less_127 < 23)
    {
        if (exponent_less_127 < 0)
        {
            w &= 0x80000000;

            if (exponent_less_127 == -1)
            {
                w |= (static_cast<std::uint32_t>(127) << 23);
            }
        }
        else
        {
            const auto exponent_mask = 0x007fffffu >> exponent_less_127;

            if ((w & exponent_mask) == 0)
            {
                return x;
            }

            w += 0x00400000 >> exponent_less_127;
            w &= ~exponent_mask;
        }
    }
    else
    {
        if (exponent_less_127 == 128)
        {
            return x + x;
        }
        else
        {
            return x;
        }
    }

    SET_FLOAT_WORD(x, w);
    return x;
}

#pragma function( fabs )
double fabs(double x)
{
    return (x < 0.f ? -x : x);
}

#pragma function( sqrtf )
float sqrtf(float x)
{
    auto root = _mm_set_ss(x);
    root = _mm_sqrt_ss(root);
    return _mm_cvtss_f32(root);
}

#pragma function( sinf )
float sinf(float x)
{
    auto quotient = XM_1DIV2PI * x;

    if (x >= 0.f)
    {
        quotient = static_cast<float>(static_cast<int>(quotient + 0.5f));
    }
    else
    {
        quotient = static_cast<float>(static_cast<int>(quotient - 0.5f));
    }

    auto y = x - XM_2PI * quotient;
    auto sign = 0.f;

    if (y > XM_PIDIV2)
    {
        y = XM_PI - y;
        sign = -1.f;
    }
    else if (y < -XM_PIDIV2)
    {
        y = -XM_PI - y;
        sign = -1.f;
    }
    else
    {
        sign = +1.f;
    }

    auto y2 = y * y;
    return ((((((-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f) * y2 + 0.0083333310f) * y2
        - 0.16666667f)
        * y2
        + 1.f)
        * y);
}

#pragma function( cosf )
float cosf(float x)
{
    auto quotient = XM_1DIV2PI * x;

    if (x >= 0.f)
    {
        quotient = static_cast<float>(static_cast<int>(quotient + 0.5f));
    }
    else
    {
        quotient = static_cast<float>(static_cast<int>(quotient - 0.5f));
    }

    auto y = x - XM_2PI * quotient;
    auto sign = 0.f;

    if (y > XM_PIDIV2)
    {
        y = XM_PI - y;
        sign = -1.f;
    }
    else if (y < -XM_PIDIV2)
    {
        y = -XM_PI - y;
        sign = -1.f;
    }
    else
    {
        sign = +1.f;
    }

    auto y2 = y * y;
    auto p = (((((-2.6051615e-07f * y2 + 2.4760495e-05f) * y2 - 0.0013888378f) * y2 + 0.041666638f) * y2 - 0.5f)
        * y2
        + 1.f);

    return (sign * p);
}

#pragma function( tanf )
float tanf(float x)
{
    auto s = sinf(x);
    auto c = cosf(x);

    return (s / c);
}

#pragma function( asinf )
float asinf(float x)
{
    float negate = float(x < 0);
    x = abs(x);
    float ret = -0.0187293;
    ret *= x;
    ret += 0.0742610;
    ret *= x;
    ret -= 0.2121144;
    ret *= x;
    ret += 1.5707288;
    ret = 3.14159265358979 * 0.5 - sqrtf(1.0 - x) * ret;
    return ret - 2 * negate * ret;
}

#pragma function( acosf )
float acosf(float x)
{
    auto non_negative = (x >= 0.f);

    auto pox = fabsf(x);
    auto omx = 1.f - pox;

    if (omx < 0.f)
    {
        omx = 0.f;
    }

    auto root = sqrtf(omx);
    auto result
        = (((((((-0.0012624911f * pox + 0.0066700901f) * pox - 0.0170881256f) * pox + 0.0308918810f) * pox
            - 0.0501743046f)
            * pox
            + 0.0889789874f)
            * pox
            - 0.2145988016f)
            * pox
            + 1.5707963050f);

    result *= root;
    return (non_negative ? result : (XM_PI - result));
}

#pragma function( atanf )
float atanf(float x)
{
    auto x2 = x * x;
    auto root = sqrtf(1.f + x2);
    return asinf(x / root);
}

#pragma function( atan2f )
float atan2f(float y, float x)
{
    if (x == 0 && y == 0)
        return 0;

    float a = std::min(abs(x), abs(y)) / std::max(abs(x), abs(y));
    float s = a * a;
    float r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a + a;

    if (abs(y) > abs(x))
        r = (float)(XM_PI / 2) - r;

    if (x < 0)
        r = (float)XM_PI - r;

    if (y < 0)
        r = -r;

    return r;
}

#pragma function( atan2 )
double atan2(double y, double x)
{
    return static_cast<double>(atan2f(static_cast<float>(y), static_cast<float>(x)));
}

#pragma function( atoi )
int atoi(const char* data)
{
    auto result = 0;

    for (auto i = 0; data[i] != '\0'; ++i)
        result = (result * 10 + data[i] - '0');

    return result;
}

#pragma function( atof )
double atof(const char* s)
{
    double a = 0.0;
    int e = 0;
    int c;

    while ((c = *s++) != '\0' && IS_DIGIT(c))
    {
        a = a * 10.0 + (c - '0');
    }

    if (c == '.')
    {
        while ((c = *s++) != '\0' && IS_DIGIT(c))
        {
            a = a * 10.0 + (c - '0');
            e = e - 1;
        }
    }

    if (c == 'e' || c == 'E')
    {
        int sign = 1;
        int i = 0;
        c = *s++;
        if (c == '+')
            c = *s++;
        else if (c == '-')
        {
            c = *s++;
            sign = -1;
        }
        while (IS_DIGIT(c))
        {
            i = i * 10 + (c - '0');
            c = *s++;
        }
        e += i * sign;
    }

    while (e > 0)
    {
        a *= 10.0;
        e--;
    }

    while (e < 0)
    {
        a *= 0.1;
        e++;
    }

    return a;
}

#pragma function( powf )
float powf(float a, float b)
{
    union
    {
        double d;
        int x[2];
    } u = { a };

    u.x[1] = (int)(b * (u.x[1] - 1072632447) + 1072632447);
    u.x[0] = 0;

    return u.d;
}

#pragma function( pow )
double pow(double x, double y)
{
    return static_cast<double>(powf(static_cast<float>(x), static_cast<float>(y)));
}

constexpr float One = 1.0;

constexpr float Zero[] = {
  0.0,
  -0.0,
};

#pragma function( fmodf )
float fmodf(float x, float y)
{
    int32_t n, hx, hy, hz, ix, iy, sx, i;

    hx = LODWORD(x);
    hy = LODWORD(y);

    sx = hx & 0x80000000; /* sign of x */
    hx ^= sx;             /* |x| */
    hy &= 0x7fffffff;     /* |y| */

    /* purge off exception values */
    if (hy == 0 || (hx >= 0x7f800000) || /* y=0,or x not finite */
        (hy > 0x7f800000))               /* or y is NaN */
        return (x * y) / (x * y);
    if (hx < hy)
        return x;                        /* |x|<|y| return x */
    if (hx == hy)
        return Zero[(uint32_t)sx >> 31]; /* |x|=|y| return x*0*/

    /* determine ix = ilogb(x) */
    if (hx < 0x00800000)
    { /* subnormal x */
        for (ix = -126, i = (hx << 8); i > 0; i <<= 1)
            ix -= 1;
    }
    else
        ix = (hx >> 23) - 127;

    /* determine iy = ilogb(y) */
    if (hy < 0x00800000)
    { /* subnormal y */
        for (iy = -126, i = (hy << 8); i >= 0; i <<= 1)
            iy -= 1;
    }
    else
        iy = (hy >> 23) - 127;

    /* set up {hx,lx}, {hy,ly} and align y to x */
    if (ix >= -126)
        hx = 0x00800000 | (0x007fffff & hx);
    else
    { /* subnormal x, shift x to normal */
        n = -126 - ix;
        hx = hx << n;
    }
    if (iy >= -126)
        hy = 0x00800000 | (0x007fffff & hy);
    else
    { /* subnormal y, shift y to normal */
        n = -126 - iy;
        hy = hy << n;
    }

    /* fix point fmod */
    n = ix - iy;
    while (n--)
    {
        hz = hx - hy;
        if (hz < 0)
        {
            hx = hx + hx;
        }
        else
        {
            if (hz == 0) /* return sign(x)*0 */
                return Zero[(uint32_t)sx >> 31];
            hx = hz + hz;
        }
    }

    hz = hx - hy;

    if (hz >= 0)
    {
        hx = hz;
    }

    if (hx == 0)
        return Zero[(uint32_t)sx >> 31];

    while (hx < 0x00800000)
    { /* normalize x */
        hx = hx + hx;
        iy -= 1;
    }

    if (iy >= -126)
    { /* normalize output */
        hx = ((hx - 0x00800000) | ((iy + 127) << 23));
        LODWORD(x) = hx | sx;
        // SET_FLOAT_WORD( x, hx | sx );
    }
    else
    { /* subnormal output */
        n = -126 - iy;
        hx >>= n;
        LODWORD(x) = hx | sx;

        x *= One;
    }

    return x;
}

#pragma function( floorf )
float floorf(float X)
{
    float v1;        // edx
    unsigned int v2; // eax
    UCHAR v3;        // r8
    int v4;          // eax

    v1 = X;
    v2 = LODWORD(X) & 0x7FFFFFFF;
    v3 = LODWORD(X) != (LODWORD(X) & 0x7FFFFFFF);

    if ((LODWORD(X) & 0x7FFFFFFFu) < 0x4B800000)
    {
        if (v2 >= 0x3F800000)
        {
            v4 = LODWORD(X) & (-1 << (-106 - (LODWORD(X) >> 23)));
            LODWORD(X) &= -1 << (-106 - (LODWORD(X) >> 23));
            if (v3 && LODWORD(v1) != v4)
                X = X - 1.f;
        }
        else if (v2)
        {
            if (LODWORD(X) != (LODWORD(X) & 0x7FFFFFFF))
                X = -1.0;
            else
                X = 0.0;
        }
    }
    else if (v2 > 0x7F800000)
    {
        int ret = SLODWORD(X) | 0x400000;
        X = *(float*)&ret;
    }

    return X;
}

#pragma function( ceilf )
float ceilf(float X)
{
    float v1;        // edx
    unsigned int v2; // eax
    UCHAR v3;        // r8
    int v4;          // eax

    v1 = X;
    v2 = LODWORD(X) & 0x7FFFFFFF;
    v3 = LODWORD(X) != (LODWORD(X) & 0x7FFFFFFF);

    if ((LODWORD(X) & 0x7FFFFFFFu) < 0x4B800000)
    {
        if (v2 >= 0x3F800000)
        {
            v4 = LODWORD(X) & (-1 << (-106 - (LODWORD(X) >> 23)));
            LODWORD(X) &= -1 << (-106 - (LODWORD(X) >> 23));
            if (!v3 && LODWORD(v1) != v4)
                X = X + 1.f;
        }
        else if (v2)
        {
            if (LODWORD(X) != (LODWORD(X) & 0x7FFFFFFF))
                X = -0.0;
            else
                X = 1.0;
        }
    }
    else if (v2 > 0x7F800000)
    {
        int ret = SLODWORD(X) | 0x400000;
        X = *(float*)&ret;
    }

    return X;
}

typedef int (*__compar_fn_t)(const void*, const void*);
typedef int (*__compar_d_fn_t)(const void*, const void*, const void*);
struct msort_param
{
    size_t s;
    size_t var;
    __compar_d_fn_t cmp;
    void* arg;
    char* t;
};

void* mempcpy(void* destination, const void* source, std::size_t size)
{
    const auto result = static_cast<std::uint8_t*>(memcpy(destination, source, size));
    return (result + size);
}


static void msort_with_tmp(const struct msort_param* p, void* b, size_t n)
{
    char* b1, * b2;
    size_t n1, n2;

    if (n <= 1)
        return;

    n1 = n / 2;
    n2 = n - n1;
    b1 = (char*)b;
    b2 = (char*)b + (n1 * p->s);

    msort_with_tmp(p, b1, n1);
    msort_with_tmp(p, b2, n2);

    char* tmp = p->t;
    const size_t s = p->s;
    __compar_d_fn_t cmp = p->cmp;
    void* arg = p->arg;
    switch (p->var)
    {
    case 0:
        while (n1 > 0 && n2 > 0)
        {
            if ((*cmp)(b1, b2, arg) <= 0)
            {
                *(uint32_t*)tmp = *(uint32_t*)b1;
                b1 += sizeof(uint32_t);
                --n1;
            }
            else
            {
                *(uint32_t*)tmp = *(uint32_t*)b2;
                b2 += sizeof(uint32_t);
                --n2;
            }
            tmp += sizeof(uint32_t);
        }
        break;
    case 1:
        while (n1 > 0 && n2 > 0)
        {
            if ((*cmp)(b1, b2, arg) <= 0)
            {
                *(uint64_t*)tmp = *(uint64_t*)b1;
                b1 += sizeof(uint64_t);
                --n1;
            }
            else
            {
                *(uint64_t*)tmp = *(uint64_t*)b2;
                b2 += sizeof(uint64_t);
                --n2;
            }
            tmp += sizeof(uint64_t);
        }
        break;
    case 2:
        while (n1 > 0 && n2 > 0)
        {
            unsigned long* tmpl = (unsigned long*)tmp;
            unsigned long* bl;

            tmp += s;
            if ((*cmp)(b1, b2, arg) <= 0)
            {
                bl = (unsigned long*)b1;
                b1 += s;
                --n1;
            }
            else
            {
                bl = (unsigned long*)b2;
                b2 += s;
                --n2;
            }
            while (tmpl < (unsigned long*)tmp)
                *tmpl++ = *bl++;
        }
        break;
    case 3:
        while (n1 > 0 && n2 > 0)
        {
            if ((*cmp)(*(const void**)b1, *(const void**)b2, arg) <= 0)
            {
                *(void**)tmp = *(void**)b1;
                b1 += sizeof(void*);
                --n1;
            }
            else
            {
                *(void**)tmp = *(void**)b2;
                b2 += sizeof(void*);
                --n2;
            }
            tmp += sizeof(void*);
        }
        break;
    default:
        while (n1 > 0 && n2 > 0)
        {
            if ((*cmp)(b1, b2, arg) <= 0)
            {
                tmp = (char*)mempcpy(tmp, b1, s);
                b1 += s;
                --n1;
            }
            else
            {
                tmp = (char*)mempcpy(tmp, b2, s);
                b2 += s;
                --n2;
            }
        }
        break;
    }

    if (n1 > 0)
        memcpy(tmp, b1, n1 * s);
    memcpy(b, p->t, (n - n2) * s);
}


void __qsort_r(void* b, size_t n, size_t s, __compar_d_fn_t cmp, void* arg)
{
    size_t size = n * s;
    char* tmp = NULL;
    struct msort_param p;

    /* For large object sizes use indirect sorting.  */
    if (s > 32)
        size = 2 * n * sizeof(void*) + s;

    if (size < 1024)
        /* The temporary array is small, so put it on the stack.  */
        p.t = (char*)alloca(size);
    else
    {
        p.t = tmp = (char*)malloc(size);
    }

    p.s = s;
    p.var = 4;
    p.cmp = cmp;
    p.arg = arg;

    if (s > 32)
    {
        /* Indirect sorting.  */
        char* ip = (char*)b;
        void** tp = (void**)(p.t + n * sizeof(void*));
        void** t = tp;
        void* tmp_storage = (void*)(tp + n);

        while ((void*)t < tmp_storage)
        {
            *t++ = ip;
            ip += s;
        }
        p.s = sizeof(void*);
        p.var = 3;
        msort_with_tmp(&p, p.t + n * sizeof(void*), n);

        /* tp[0] .. tp[n - 1] is now sorted, copy around entries of
         the original array.  Knuth vol. 3 (2nd ed.) exercise 5.2-10.  */
        char* kp;
        size_t i;
        for (i = 0, ip = (char*)b; i < n; i++, ip += s)
            if ((kp = (char*)tp[i]) != ip)
            {
                size_t j = i;
                char* jp = ip;
                memcpy(tmp_storage, ip, s);

                do
                {
                    size_t k = (kp - (char*)b) / s;
                    tp[j] = jp;
                    memcpy(jp, kp, s);
                    j = k;
                    jp = kp;
                    kp = (char*)tp[k];
                } while (kp != ip);

                tp[j] = jp;
                memcpy(jp, tmp_storage, s);
            }
    }
    else
    {
        if ((s & (sizeof(uint32_t) - 1)) == 0 && ((char*)b - (char*)0) % alignof(uint32_t) == 0)
        {
            if (s == sizeof(uint32_t))
                p.var = 0;
            else if (s == sizeof(uint64_t) && ((char*)b - (char*)0) % alignof(uint64_t) == 0)
                p.var = 1;
            else if ((s & (sizeof(unsigned long) - 1)) == 0
                && ((char*)b - (char*)0) % alignof(unsigned long) == 0)
                p.var = 2;
        }
        msort_with_tmp(&p, b, n);
    }
    if (tmp)
        free(tmp);
}

void qsort(void* b, size_t n, size_t s, __compar_fn_t cmp)
{
    return __qsort_r(b, n, s, (__compar_d_fn_t)cmp, NULL);
}


float ln(float x)
{
    unsigned int bx = *(unsigned int*)(&x);
    unsigned int ex = bx >> 23;
    signed int t = (signed int)ex - (signed int)127;
    unsigned int s = (t < 0) ? (-t) : t;
    bx = 1065353216 | (bx & 8388607);
    x = *(float*)(&bx);
    return -1.49278 + (2.11263 + (-0.729104 + 0.10969 * x) * x) * x + 0.6931471806 * t;
}

// ============================================
// Exact same function, with added comments:

float natural_log(float x)
{


    unsigned int bx = *(unsigned int*)(&x);

    // extract exp, since x>0, sign bit must be 0
    unsigned int ex = bx >> 23;
    signed int t = (signed int)ex - (signed int)127;
    unsigned int s = (t < 0) ? (-t) : t;

    // reinterpret back to float
    //   127 << 23 = 1065353216
    //   0b11111111111111111111111 = 8388607
    bx = 1065353216 | (bx & 8388607);
    x = *(float*)(&bx);


    // use remez algorithm to find approximation between [1,2]
    // - see this answer https://stackoverflow.com/a/44232045
    // - or this usage of C++/boost's remez implementation
    //   https://computingandrecording.wordpress.com/2017/04/24/
    // e.g.
    // boost::tools::remez_minimax<double> approx(
    //    [](const double& x) { return log(x); },
    // 4, 0, 1, 2, false, 0, 0, 64);
    //
    // 4th order is:
    // { -1.74178, 2.82117, -1.46994, 0.447178, -0.0565717 }
    //
    // 3rd order is:
    // { -1.49278, 2.11263, -0.729104, 0.10969 }

    return

        /* less accurate */
        -1.49278
        + (2.11263 + (-0.729104 + 0.10969 * x) * x) * x

        /* OR more accurate */
        // -1.7417939+(2.8212026+(-1.4699568+(0.44717955-0.056570851*x)*x)*x)*x

        /* compensate for the ln(2)s. ln(2)=0.6931471806 */
        +0.6931471806 * t;
}

#pragma function( log )
double log(double x)
{
    return static_cast<double>(natural_log(static_cast<double>(x)));
}

#pragma function( logf )
float logf(float x)
{
    return natural_log(x);
}

std::uint16_t lfsrrr = 0xACE1;
std::uint32_t bittt = 0;

int rand()
{
    bittt = ((lfsrrr >> 0) ^ (lfsrrr >> 2) ^ (lfsrrr >> 3) ^ (lfsrrr >> 5)) & 1;
    return lfsrrr = (lfsrrr >> 1) | (bittt << 15);
}
