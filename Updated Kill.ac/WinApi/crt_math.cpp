#include "pch.h"
//#pragma optimize("", off)

//#pragma function(strlen)
//std::size_t strlen(const char* str)
//{
//    if (!str) // never dereference null
//        return 0;
//
//    std::size_t len = 0;
//    // Optionally limit the scan to prevent reading invalid memory
//    const std::size_t max_scan = 1024;
//    while (len < max_scan && str[len] != '\0')
//        len++;
//
//    return len;
//}
//#pragma optimize("", on)

#pragma function(strlen)
std::size_t strlen(const char* const string)
{
    if (!string)
        return 0;

    std::size_t length = 0;
    const std::size_t max_size = 1024; // maximum string length to check

    // no address check: the game's main thread stack sits below 0x400000, so decrypted
    // strings there all measured 0 and every method lookup shared one cache entry
    while (length < max_size && string[length] != '\0')
        length++;

    return length;
}

#pragma function( wcslen )
std::size_t wcslen(const wchar_t* const string)
{
    std::size_t length = 0;

    while (string[length] != L'\0')
        length++;

    return length;
}

#pragma function( strnlen )
std::size_t strnlen(const char* const string, std::size_t size)
{
    for (std::size_t i = 0; i < size; i++)
    {
        if (string[i] == '\0')
            return i;
    }

    return size;
}

#pragma function( wcsnlen )
std::size_t wcsnlen(const wchar_t* const string, std::size_t size)
{
    for (std::size_t i = 0; i < size; i++)
    {
        if (string[i] == L'\0')
            return i;
    }

    return size;
}

#pragma function( strcpy )
char* strcpy(char* destination, const char* const source)
{
    for (std::size_t i = 0; source[i] != '\0'; i++)
        destination[i] = source[i];

    return destination;
}

#pragma function( wcscpy )
wchar_t* wcscpy(wchar_t* destination, const wchar_t* const source)
{
    for (std::size_t i = 0; source[i] != L'\0'; i++)
        destination[i] = source[i];

    return destination;
}

#pragma function( strncpy )
char* strncpy(char* destination, const char* const source, std::size_t size)
{
    for (std::size_t i = 0; i < size; i++)
    {
        if (source[i] == '\0')
            break;

        destination[i] = source[i];
    }

    return destination;
}

#pragma function( wcsncpy )
wchar_t* wcsncpy(wchar_t* destination, const wchar_t* const source, std::size_t size)
{
    for (std::size_t i = 0; i < size; i++)
    {
        if (source[i] == L'\0')
            break;

        destination[i] = source[i];
    }

    return destination;
}

#pragma function( strcmp )
int strcmp(const char* const left, const char* const right)
{
    std::size_t i = 0;

    while (left[i] == right[i])
    {
        if (left[i] == '\0')
            return 0;

        i++;
    }

    return (left[i] - right[i]);
}

#pragma function( wcscmp )
int wcscmp(const wchar_t* const left, const wchar_t* const right)
{
    std::size_t i = 0;

    while (left[i] == right[i])
    {
        if (left[i] == L'\0')
            return 0;

        i++;
    }

    return (left[i] - right[i]);
}

#pragma function( strncmp )
int strncmp(const char* left, const char* right, std::size_t size)
{
    std::int8_t result = 0;

    while (size--)
    {
        if ((result = (left[0] - right[0])) != 0 || !*left++ || !*right++)
            break;
    }

    return result;
}

#pragma function( wcsncmp )
int wcsncmp(const wchar_t* left, const wchar_t* right, std::size_t size)
{
    std::int8_t result = 0;

    while (size--)
    {
        if ((result = (left[0] - right[0])) != 0 || !*left++ || !*right++)
            break;
    }

    return result;
}

#pragma function( tolower )
char tolower(char character)
{
    if (character >= 'A' && character <= 'Z')
        return (character - ('A' - 'a'));

    return character;
}

#pragma function( towlower )
wchar_t towlower(wchar_t character)
{
    if (character >= L'A' && character <= L'Z')
        return (character - (L'A' - L'a'));

    return character;
}

#pragma function( toupper )
char toupper(char character)
{
    if (character >= 'a' && character <= 'z')
        return (character - ('a' - 'A'));

    return character;
}

#pragma function( towupper )
wchar_t towupper(wchar_t character)
{
    if (character >= L'a' && character <= L'z')
        return (character - (L'a' - L'A'));

    return character;
}

#pragma function( wcschr )
const wchar_t* wcschr(const wchar_t* string, wchar_t character)
{
    const wchar_t* current = nullptr;

    for (current = string; *current; current++)
    {
        if (*current == character)
            return current;
    }

    return nullptr;
}

#pragma function( strchr )
const char* strchr(const char* string, int character)
{
    const char* current = nullptr;

    for (current = string; *current; current++)
    {
        if (*current == character)
            return (char*)(current);
    }

    return nullptr;
}

#pragma function( strstr )
const char* strstr(const char* left, const char* right)
{
    auto size = std::strlen(right);
    auto string = static_cast<char*>(nullptr);

    for (string = (char*)(left); string != 0; string = std::strchr(string, right[0]))
    {
        if (!std::strncmp(string, right, size))
            break;

        string++;
    }

    return string;
}

#pragma function( wcsstr )
const wchar_t* wcsstr(const wchar_t* left, const wchar_t* right)
{
    auto size = std::wcslen(right);
    auto string = static_cast<wchar_t*>(nullptr);

    for (string = (wchar_t*)(left); string != 0; string = std::wcschr(string, right[0]))
    {
        if (!std::wcsncmp(string, right, size))
            break;

        string++;
    }

    return string;
}

#pragma function( stricmp )
int stricmp(const char* const left, const char* const right)
{
    std::size_t i = 0;

    while (toupper(left[i]) == toupper(right[i]))
    {
        if (left[i] == '\0')
            return 0;

        i++;
    }

    return (toupper(left[i]) - toupper(right[i]));
}

#pragma function( wcsicmp )
int wcsicmp(const wchar_t* const left, const wchar_t* const right)
{
    std::size_t i = 0;

    while (towupper(left[i]) == towupper(right[i]))
    {
        if (left[i] == L'\0')
            return 0;

        i++;
    }

    return (towupper(left[i]) - towupper(right[i]));
}

#pragma function( strnicmp )
int strnicmp(const char* const left, const char* const right, std::size_t size)
{
    std::size_t i = 0;

    while (toupper(left[i]) == toupper(right[i]))
    {
        if (i >= size)
            break;

        if (left[i] == '\0')
            return 0;

        i++;
    }

    return (toupper(left[i]) - toupper(right[i]));
}

#pragma function( wcsnicmp )
int wcsnicmp(const wchar_t* const left, const wchar_t* const right, std::size_t size)
{
    std::size_t i = 0;

    while (towupper(left[i]) == towupper(right[i]))
    {
        if (i >= size)
            break;

        if (left[i] == L'\0')
            return 0;

        i++;
    }

    return (towupper(left[i]) - towupper(right[i]));
}

#pragma function( isdigit )
int isdigit(int C)
{
    return C >= (int)'0' && C <= (int)'9';
}

#pragma function( isspace )
int isspace(int C)
{
    return C == (int)' ';
}

#pragma function( stoul )
unsigned long __cdecl stoul(const std::string& _Str, size_t* _Idx = nullptr, int _Base = 10)
{
    const char* _Ptr = _Str.c_str();
    char* _Eptr;
    const unsigned long _Ans = strtoul(_Ptr, &_Eptr, _Base);

    if (_Idx)
    {
        *_Idx = static_cast<size_t>(_Eptr - _Ptr);
    }

    return _Ans;
}

#pragma function( strtoul )
unsigned long __cdecl strtoul(const char* str, char** endptr, int base)
{
    volatile const char* s = str;
    volatile unsigned long acc;
    volatile int c;
    volatile unsigned long cutoff;
    volatile int neg = 0, any, cutlim;

    do
    {
        c = *s++;
    } while (isspace(c));
    if (c == '-')
    {
        neg = 1;
        c = *s++;
    }
    else if (c == '+')
        c = *s++;
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X'))
    {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;
    cutoff = (unsigned long)ULONG_MAX / (unsigned long)base;
    cutlim = (unsigned long)ULONG_MAX % (unsigned long)base;
    for (acc = 0, any = 0;; c = *s++)
    {
        if (isdigit(c))
            c -= '0';
        else if (constant::is_alpha(c))
            c -= constant::is_upper(c) ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (c >= base)
            break;
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim))
            any = -1;
        else
        {
            any = 1;
            acc *= base;
            acc += c;
        }
    }
    if (any < 0)
    {
        acc = ULONG_MAX;
    }
    else if (neg)
        acc = -(long)acc;
    if (endptr != 0)
        *endptr = (char*)(any ? s - 1 : str);
    return (acc);
}



#pragma function( strcat )
char* strcat(char* dest, const char* src)
{
    char* rdest = dest;

    while (*dest)
        dest++;
    while (*dest++ = *src++)
        ;
    return rdest;
}

/*
 *  llatob(vp,p,base)
 *      converts p to binary result in vp, rtn 1 on success
 */


 /*
  *  char *btoa(dst,value,base)
  *      converts value to ascii, result in dst
  */
char* btoa(char* dst, uint32_t value, int base)
{
    char buf[34], digit;
    int i, j, rem, neg;

    if (value == 0)
    {
        dst[0] = '0';
        dst[1] = 0;
        return (dst);
    }

    neg = 0;
    if (base == -10)
    {
        base = 10;
        if (value & (1L << 31))
        {
            value = (~value) + 1;
            neg = 1;
        }
    }

    for (i = 0; value != 0; i++)
    {
        rem = value % base;
        value /= base;
        if (rem >= 0 && rem <= 9)
            digit = rem + '0';
        else if (rem >= 10 && rem <= 36)
            digit = (rem - 10) + 'a';
        buf[i] = digit;
    }

    buf[i] = 0;
    if (neg)
        strcat(buf, "-");

    /* reverse the string */
    for (i = 0, j = strlen(buf) - 1; j >= 0; i++, j--)
        dst[i] = buf[j];
    dst[i] = 0;
    return (dst);
}

/*
 *  char *btoa(dst,value,base)
 *      converts value to ascii, result in dst
 */
char* llbtoa(char* dst, DWORD_PTR value, int base)
{
    char buf[66], digit;
    int i, j, rem, neg;

    if (value == 0)
    {
        dst[0] = '0';
        dst[1] = 0;
        return (dst);
    }

    neg = 0;
    if (base == -10)
    {
        base = 10;
        if (value & (1LL << 63))
        {
            value = (~value) + 1;
            neg = 1;
        }
    }

    for (i = 0; value != 0; i++)
    {
        rem = value % base;
        value /= base;
        if (rem >= 0 && rem <= 9)
            digit = rem + '0';
        else if (rem >= 10 && rem <= 36)
            digit = (rem - 10) + 'a';
        buf[i] = digit;
    }

    buf[i] = 0;
    if (neg)
        strcat(buf, "-");

    /* reverse the string */
    for (i = 0, j = strlen(buf) - 1; j >= 0; i++, j--)
        dst[i] = buf[j];
    dst[i] = 0;
    return (dst);
}

/*
 *  gethex(vp,p,n)
 *      convert n hex digits from p to binary, result in vp,
 *      rtn 1 on success
 */
int gethex(int32_t* vp, char* p, int n)
{
    DWORD v;
    int digit;

    for (v = 0; n > 0; n--)
    {
        if (*p == 0)
            return (0);
        if (*p >= '0' && *p <= '9')
            digit = *p - '0';
        else if (*p >= 'a' && *p <= 'f')
            digit = *p - 'a' + 10;
        else if (*p >= 'A' && *p <= 'F')
            digit = *p - 'A' + 10;
        else
            return (0);

        v <<= 4;
        v |= digit;
        p++;
    }
    *vp = v;
    return (1);
}

static char* _getbase(char* p, int* basep)
{
    if (p[0] == '0')
    {
        switch (p[1])
        {
        case 'x': *basep = 16; break;
        case 't':
        case 'n': *basep = 10; break;
        case 'o': *basep = 8; break;
        default: *basep = 10; return (p);
        }
        return (p + 2);
    }
    *basep = 10;
    return (p);
}


struct HANDLE_FILE
{
    HANDLE hFile = nullptr;
};

HANDLE_FILE Handlers[3] = {
  nullptr,
  nullptr,
  nullptr,
};

FILE* __acrt_iob_func(unsigned i)
{
    const auto pointer = *(UINT64*)(__readgsqword(0x60) + 32);

    if (!(pointer))
    {
        return nullptr;
    }

    const auto pointer_array = reinterpret_cast<HANDLE*>(pointer + 32);

    if (!(pointer_array))
    {
        return nullptr;
    }

    Handlers[i] = { pointer_array[i] };
    return (FILE*)&Handlers[i];
}

//FILE* freopen(const char* name, const char* mode, FILE* stream)
//{
//    HANDLE_FILE* result = reinterpret_cast<HANDLE_FILE*>(stream);
//
//    if (!result)
//    {
//        return nullptr;
//    }
//
//    const auto pointer = *(UINT64*)(__readgsqword(0x60) + 32);
//
//    if (!(pointer))
//    {
//        return nullptr;
//    }
//
//    const auto pointer_array = reinterpret_cast<HANDLE*>(pointer + 32);
//
//    if (!(pointer_array))
//    {
//        return nullptr;
//    }
//
//    if (std::strstr(name, _("CONIN")))
//    {
//        result->hFile = pointer_array[0];
//    }
//    else if (std::strstr(name, _("CONOUT")))
//    {
//        result->hFile = pointer_array[1];
//    }
//    else if (std::strstr(name, _("CONERR")))
//    {
//        result->hFile = pointer_array[2];
//    }
//
//    return stream;
//}
//

static int _atob(unsigned long long* vp, char* p, int base)
{
    unsigned long long value, v1, v2;
    char* q, tmp[20];
    int digit;

    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X'))
    {
        base = 16;
        p += 2;
    }

    if (base == 16 && (q = strchr(p, '.')) != 0)
    {
        if (q - p > sizeof(tmp) - 1)
            return (0);

        strncpy(tmp, p, q - p);
        tmp[q - p] = '\0';
        if (!_atob(&v1, tmp, 16))
            return (0);

        q++;
        if (strchr(q, '.'))
            return (0);

        if (!_atob(&v2, q, 16))
            return (0);
        *vp = (v1 << 16) + v2;
        return (1);
    }

    value = *vp = 0;
    for (; *p; p++)
    {
        if (*p >= '0' && *p <= '9')
            digit = *p - '0';
        else if (*p >= 'a' && *p <= 'f')
            digit = *p - 'a' + 10;
        else if (*p >= 'A' && *p <= 'F')
            digit = *p - 'A' + 10;
        else
            return (0);

        if (digit >= base)
            return (0);
        value *= base;
        value += digit;
    }
    *vp = value;
    return (1);
}
int llatob(DWORD_PTR* vp, char* p, int base)
{
    if (base == 0)
        p = _getbase(p, &base);
    return _atob(vp, p, base);
}
int atob(uint32_t* vp, char* p, int base)
{
    DWORD_PTR v;

    if (base == 0)
        p = _getbase(p, &base);
    if (_atob(&v, p, base))
    {
        *vp = static_cast<uint32_t>(v);
        return (1);
    }
    return (0);
}


#define XOR64( value ) ( std::uint64_t )( value )
#define XOR32( value ) ( std::uint32_t )( value )
#define XOR16( value ) ( std::uint16_t )( value )
#define XOR8( value )  ( std::uint8_t )( value )

#pragma warning( push )
#pragma warning( disable : 4267 4244 )

// 'ntoa' conversion buffer size, this must be big enough to hold one converted
// numeric number including padded zeros (dynamically created on stack)
// default: 32 byte
#ifndef PRINTF_NTOA_BUFFER_SIZE
#define PRINTF_NTOA_BUFFER_SIZE ( 32U )
#endif

// 'ftoa' conversion buffer size, this must be big enough to hold one converted
// float number including padded zeros (dynamically created on stack)
// default: 32 byte
#ifndef PRINTF_FTOA_BUFFER_SIZE
#define PRINTF_FTOA_BUFFER_SIZE ( 32U )
#endif

// support for the floating point type (%f)
// default: activated
#ifndef PRINTF_DISABLE_SUPPORT_FLOAT
#define PRINTF_SUPPORT_FLOAT
#endif

// support for exponential floating point notation (%e/%g)
// default: activated
#ifndef PRINTF_DISABLE_SUPPORT_EXPONENTIAL
#define PRINTF_SUPPORT_EXPONENTIAL
#endif

// define the default floating point precision
// default: 6 digits
#ifndef PRINTF_DEFAULT_FLOAT_PRECISION
#define PRINTF_DEFAULT_FLOAT_PRECISION XOR32( 6U )
#endif

// define the largest float suitable to print with %f
// default: 1e9
#ifndef PRINTF_MAX_FLOAT
#define PRINTF_MAX_FLOAT 1e9
#endif

// support for the long long types (%llu or %p)
// default: activated
#ifndef PRINTF_DISABLE_SUPPORT_LONG_LONG
#define PRINTF_SUPPORT_LONG_LONG
#endif

// support for the ptrdiff_t type (%t)
// ptrdiff_t is normally defined in <stddef.h> as long or long long type
// default: activated
#ifndef PRINTF_DISABLE_SUPPORT_PTRDIFF_T
#define PRINTF_SUPPORT_PTRDIFF_T
#endif

///////////////////////////////////////////////////////////////////////////////

// internal flag definitions
#define FLAGS_ZEROPAD   XOR32( 1U << 0U )
#define FLAGS_LEFT      XOR32( 1U << 1U )
#define FLAGS_PLUS      XOR32( 1U << 2U )
#define FLAGS_SPACE     XOR32( 1U << 3U )
#define FLAGS_HASH      XOR32( 1U << 4U )
#define FLAGS_UPPERCASE XOR32( 1U << 5U )
#define FLAGS_CHAR      XOR32( 1U << 6U )
#define FLAGS_SHORT     XOR32( 1U << 7U )
#define FLAGS_LONG      XOR32( 1U << 8U )
#define FLAGS_LONG_LONG XOR32( 1U << 9U )
#define FLAGS_PRECISION XOR32( 1U << 10U )
#define FLAGS_ADAPT_EXP XOR32( 1U << 11U )


// import float.h for DBL_MAX
#if defined( PRINTF_SUPPORT_FLOAT )
#include <float.h>
#endif


// output function type


// wrapper (used as buffer) for output function type
typedef struct
{
    void (*fct)(char character, void* arg);
    void* arg;
} out_fct_wrap_type;


// internal buffer output
static inline void _out_buffer(char character, void* buffer, size_t idx, size_t maxlen)
{
    if (idx < maxlen)
    {
        ((char*)buffer)[idx] = character;
    }
}

// internal test if char is a digit (0-9)
// \return true if char is a digit
template < class T >
static inline bool _is_digit(T ch)
{
    return (ch >= XOR8('0')) && (ch <= XOR8('9'));
}

// internal null output
static inline void _out_null(char character, void* buffer, size_t idx, size_t maxlen)
{
    (void)character;
    (void)buffer;
    (void)idx;
    (void)maxlen;
}

template < class T >
static unsigned int _atoi(const T** str)
{
    unsigned int i = 0U;
    while (_is_digit(**str))
    {
        i = i * XOR32(10U) + (unsigned int)(*((*str)++) - XOR8('0'));
    }
    return i;
}

// output the specified string in reverse, taking care of any zero-padding
template < class T >

static size_t _out_rev(void (*out)(T character, void* buffer, size_t idx, size_t maxlen), T* buffer, size_t idx,
    size_t maxlen, const char* buf, size_t len, unsigned int width, unsigned int flags)
{
    const size_t start_idx = idx;

    // pad spaces up to given width
    if (!(flags & FLAGS_LEFT) && !(flags & FLAGS_ZEROPAD))
    {
        for (size_t i = len; i < width; i++)
        {
            out(' ', buffer, idx++, maxlen);
        }
    }

    // reverse string
    while (len)
    {
        out(buf[--len], buffer, idx++, maxlen);
    }

    // append pad spaces up to given width
    if (flags & FLAGS_LEFT)
    {
        while (idx - start_idx < width)
        {
            out(' ', buffer, idx++, maxlen);
        }
    }

    return idx;
}


// internal itoa format
template < class T >

static size_t _ntoa_format(void (*out)(T character, void* buffer, size_t idx, size_t maxlen), T* buffer,
    size_t idx, size_t maxlen, char* buf, size_t len, bool negative, unsigned int base, unsigned int prec,
    unsigned int width, unsigned int flags)
{
    // pad leading zeros
    if (!(flags & FLAGS_LEFT))
    {
        if (width && (flags & FLAGS_ZEROPAD) && (negative || (flags & (FLAGS_PLUS | FLAGS_SPACE))))
        {
            width--;
        }
        while ((len < prec) && (len < PRINTF_NTOA_BUFFER_SIZE))
        {
            buf[len++] = '0';
        }
        while ((flags & FLAGS_ZEROPAD) && (len < width) && (len < PRINTF_NTOA_BUFFER_SIZE))
        {
            buf[len++] = '0';
        }
    }

    // handle hash
    if (flags & FLAGS_HASH)
    {
        if (!(flags & FLAGS_PRECISION) && len && ((len == prec) || (len == width)))
        {
            len--;
            if (len && (base == XOR32(16U)))
            {
                len--;
            }
        }
        if ((base == XOR32(16U)) && !(flags & FLAGS_UPPERCASE) && (len < PRINTF_NTOA_BUFFER_SIZE))
        {
            buf[len++] = XOR8('x');
        }
        else if ((base == XOR32(16U)) && (flags & FLAGS_UPPERCASE) && (len < PRINTF_NTOA_BUFFER_SIZE))
        {
            buf[len++] = XOR8('X');
        }
        else if ((base == XOR32(2U)) && (len < PRINTF_NTOA_BUFFER_SIZE))
        {
            buf[len++] = XOR8('b');
        }
        if (len < PRINTF_NTOA_BUFFER_SIZE)
        {
            buf[len++] = XOR8('0');
        }
    }

    if (len < PRINTF_NTOA_BUFFER_SIZE)
    {
        if (negative)
        {
            buf[len++] = XOR8('-');
        }
        else if (flags & FLAGS_PLUS)
        {
            buf[len++] = XOR8('+'); // ignore the space if the '+' exists
        }
        else if (flags & FLAGS_SPACE)
        {
            buf[len++] = XOR8(' ');
        }
    }

    return _out_rev(out, buffer, idx, maxlen, buf, len, width, flags);
}


#if defined( PRINTF_SUPPORT_LONG_LONG )
template < class T >

static size_t _ntoa_long_long(void (*out)(T character, void* buffer, size_t idx, size_t maxlen), T* buffer,
    size_t idx, size_t maxlen, unsigned long long value, bool negative, unsigned long long base, unsigned int prec,
    unsigned int width, unsigned int flags)
{
    char buf[PRINTF_NTOA_BUFFER_SIZE];
    size_t len = 0U;

    // no hash for 0 values
    if (!value)
    {
        flags &= ~FLAGS_HASH;
    }

    // write if precision != 0 and value is != 0
    if (!(flags & FLAGS_PRECISION) || value)
    {
        do
        {
            const char digit = (char)(value % base);
            buf[len++] = digit < 10 ? '0' + digit : (flags & FLAGS_UPPERCASE ? 'A' : 'a') + digit - 10;
            value /= base;
        } while (value && (len < PRINTF_NTOA_BUFFER_SIZE));
    }

    return _ntoa_format(out, buffer, idx, maxlen, buf, len, negative, (unsigned int)base, prec, width, flags);
}
#endif // PRINTF_SUPPORT_LONG_LONG

// internal itoa for 'long' type
template < class T >

static size_t _ntoa_long(void (*out)(T character, void* buffer, size_t idx, size_t maxlen), T* buffer, size_t idx,
    size_t maxlen, unsigned long value, bool negative, unsigned long base, unsigned int prec, unsigned int width,
    unsigned int flags)
{
    char buf[PRINTF_NTOA_BUFFER_SIZE];
    size_t len = 0U;

    // no hash for 0 values
    if (!value)
    {
        flags &= ~FLAGS_HASH;
    }

    // write if precision != 0 and value is != 0
    if (!(flags & FLAGS_PRECISION) || value)
    {
        do
        {
            const char digit = (char)(value % base);
            buf[len++] = digit < 10 ? '0' + digit : (flags & FLAGS_UPPERCASE ? 'A' : 'a') + digit - 10;
            value /= base;
        } while (value && (len < PRINTF_NTOA_BUFFER_SIZE));
    }

    return _ntoa_format(out, buffer, idx, maxlen, buf, len, negative, (unsigned int)base, prec, width, flags);
}

#if defined( PRINTF_SUPPORT_EXPONENTIAL )
// internal ftoa variant for exponential floating-point type, contributed by Martijn Jasperse <m.jasperse@gmail.com>
template < class T >
static size_t _etoa(void (*out)(T character, void* buffer, size_t idx, size_t maxlen), T* buffer, size_t idx,
    size_t maxlen, double value, unsigned int prec, unsigned int width, unsigned int flags)
{
    // check for NaN and special values
    if ((value != value) || (value > DBL_MAX) || (value < -DBL_MAX))
    {
        return _ftoa(out, buffer, idx, maxlen, value, prec, width, flags);
    }

    // determine the sign
    const bool negative = value < 0;
    if (negative)
    {
        value = -value;
    }

    // default precision
    if (!(flags & FLAGS_PRECISION))
    {
        prec = PRINTF_DEFAULT_FLOAT_PRECISION;
    }

    // determine the decimal exponent
    // based on the algorithm by David Gay (https://www.ampl.com/netlib/fp/dtoa.c)
    union
    {
        uint64_t U;
        double F;
    } conv;

    conv.F = value;
    int exp2 = (int)((conv.U >> 52U) & 0x07FFU) - 1023;              // effectively log2
    conv.U = (conv.U & ((1ULL << 52U) - 1U)) | (1023ULL << 52U); // drop the exponent so conv.F is now in [1,2)
    // now approximate log10 from the log2 integer part and an expansion of ln around 1.5
    int expval = (int)(0.1760912590558 + exp2 * 0.301029995663981 + (conv.F - 1.5) * 0.289529654602168);
    // now we want to compute 10^expval but we want to be sure it won't overflow
    exp2 = (int)(expval * 3.321928094887362 + 0.5);
    const double z = expval * 2.302585092994046 - exp2 * 0.6931471805599453;
    const double z2 = z * z;
    conv.U = (uint64_t)(exp2 + 1023) << 52U;
    // compute exp(z) using continued fractions, see
    // https://en.wikipedia.org/wiki/Exponential_function#Continued_fractions_for_ex
    conv.F *= 1 + 2 * z / (2 - z + (z2 / (6 + (z2 / (10 + z2 / 14)))));
    // correct for rounding errors
    if (value < conv.F)
    {
        expval--;
        conv.F /= 10;
    }

    // the exponent format is "%+03d" and largest value is "307", so set aside 4-5 characters
    unsigned int minwidth = ((expval < 100) && (expval > -100)) ? 4U : 5U;

    // in "%g" mode, "prec" is the number of *significant figures* not decimals
    if (flags & FLAGS_ADAPT_EXP)
    {
        // do we want to fall-back to "%f" mode?
        if ((value >= 1e-4) && (value < 1e6))
        {
            if ((int)prec > expval)
            {
                prec = (unsigned)((int)prec - expval - 1);
            }
            else
            {
                prec = 0;
            }
            flags |= FLAGS_PRECISION; // make sure _ftoa respects precision
            // no characters in exponent
            minwidth = 0U;
            expval = 0;
        }
        else
        {
            // we use one sigfig for the whole part
            if ((prec > 0) && (flags & FLAGS_PRECISION))
            {
                --prec;
            }
        }
    }

    // will everything fit?
    unsigned int fwidth = width;
    if (width > minwidth)
    {
        // we didn't fall-back so subtract the characters required for the exponent
        fwidth -= minwidth;
    }
    else
    {
        // not enough characters, so go back to default sizing
        fwidth = 0U;
    }
    if ((flags & FLAGS_LEFT) && minwidth)
    {
        // if we're padding on the right, DON'T pad the floating part
        fwidth = 0U;
    }

    // rescale the float value
    if (expval)
    {
        value /= conv.F;
    }

    // output the floating part
    const size_t start_idx = idx;
    idx = _ftoa(out, buffer, idx, maxlen, negative ? -value : value, prec, fwidth, flags & ~FLAGS_ADAPT_EXP);

    // output the exponent part
    if (minwidth)
    {
        // output the exponential symbol
        out((flags & FLAGS_UPPERCASE) ? 'E' : 'e', buffer, idx++, maxlen);
        // output the exponent value
        idx = _ntoa_long(out, buffer, idx, maxlen, (expval < 0) ? -expval : expval, expval < 0, 10, 0, minwidth - 1,
            FLAGS_ZEROPAD | FLAGS_PLUS);
        // might need to right-pad spaces
        if (flags & FLAGS_LEFT)
        {
            while (idx - start_idx < width)
                out(' ', buffer, idx++, maxlen);
        }
    }
    return idx;
}
#endif // PRINTF_SUPPORT_EXPONENTIAL

template < class T >
static inline unsigned int _strnlen_s(const T* str, size_t maxsize)
{
    const T* s;
    for (s = str; *s && maxsize--; ++s)
        ;
    return (unsigned int)(s - str);
}

template < class T >

// internal ftoa for fixed decimal floating point
static size_t _ftoa(void (*out)(T character, void* buffer, size_t idx, size_t maxlen), T* buffer, size_t idx,
    size_t maxlen, double value, unsigned int prec, unsigned int width, unsigned int flags)
{
    char buf[PRINTF_FTOA_BUFFER_SIZE];
    size_t len = 0U;
    double diff = 0.0;

    // powers of 10
    static const double pow10[] = { 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000 };

    // test for special values
    if (value != value)
        return _out_rev(out, buffer, idx, maxlen, _("nan"), 3, width, flags);
    if (value < -DBL_MAX)
        return _out_rev(out, buffer, idx, maxlen, _("fni-"), 4, width, flags);
    if (value > DBL_MAX)
        return _out_rev(out, buffer, idx, maxlen, (flags & FLAGS_PLUS) ? _("fni+") : _("fni"),
            (flags & FLAGS_PLUS) ? 4U : 3U, width, flags);

    // test for very large values
    // standard printf behavior is to print EVERY whole number digit -- which could be 100s of characters overflowing your
    // buffers == bad
    if ((value > PRINTF_MAX_FLOAT) || (value < -PRINTF_MAX_FLOAT))
    {
#if defined( PRINTF_SUPPORT_EXPONENTIAL )
        return _etoa(out, buffer, idx, maxlen, value, prec, width, flags);
#else
        return 0U;
#endif
    }

    // test for negative
    bool negative = false;
    if (value < 0)
    {
        negative = true;
        value = 0 - value;
    }

    // set default precision, if not set explicitly
    if (!(flags & FLAGS_PRECISION))
    {
        prec = PRINTF_DEFAULT_FLOAT_PRECISION;
    }
    // limit precision to 9, cause a prec >= 10 can lead to overflow errors
    while ((len < PRINTF_FTOA_BUFFER_SIZE) && (prec > 9U))
    {
        buf[len++] = '0';
        prec--;
    }

    int whole = (int)value;
    double tmp = (value - whole) * pow10[prec];
    unsigned long frac = (unsigned long)tmp;
    diff = tmp - frac;

    if (diff > 0.5)
    {
        ++frac;
        // handle rollover, e.g. case 0.99 with prec 1 is 1.0
        if (frac >= pow10[prec])
        {
            frac = 0;
            ++whole;
        }
    }
    else if (diff < 0.5)
    {
    }
    else if ((frac == 0U) || (frac & 1U))
    {
        // if halfway, round up if odd OR if last digit is 0
        ++frac;
    }

    if (prec == 0U)
    {
        diff = value - (double)whole;
        if ((!(diff < 0.5) || (diff > 0.5)) && (whole & 1))
        {
            // exactly 0.5 and ODD, then round up
            // 1.5 -> 2, but 2.5 -> 2
            ++whole;
        }
    }
    else
    {
        unsigned int count = prec;
        // now do fractional part, as an unsigned number
        while (len < PRINTF_FTOA_BUFFER_SIZE)
        {
            --count;
            buf[len++] = (char)(XOR32(48U) + (frac % XOR32(10U)));
            if (!(frac /= XOR32(10U)))
            {
                break;
            }
        }
        // add extra 0s
        while ((len < PRINTF_FTOA_BUFFER_SIZE) && (count-- > XOR32(0U)))
        {
            buf[len++] = XOR8('0');
        }
        if (len < PRINTF_FTOA_BUFFER_SIZE)
        {
            // add decimal
            buf[len++] = '.';
        }
    }

    // do whole part, number is reversed
    while (len < PRINTF_FTOA_BUFFER_SIZE)
    {
        buf[len++] = (char)(48 + (whole % 10));
        if (!(whole /= XOR32(10)))
        {
            break;
        }
    }

    // pad leading zeros
    if (!(flags & FLAGS_LEFT) && (flags & FLAGS_ZEROPAD))
    {
        if (width && (negative || (flags & (FLAGS_PLUS | FLAGS_SPACE))))
        {
            width--;
        }
        while ((len < width) && (len < PRINTF_FTOA_BUFFER_SIZE))
        {
            buf[len++] = XOR8('0');
        }
    }

    if (len < PRINTF_FTOA_BUFFER_SIZE)
    {
        if (negative)
        {
            buf[len++] = XOR8('-');
        }
        else if (flags & FLAGS_PLUS)
        {
            buf[len++] = XOR8('+'); // ignore the space if the '+' exists
        }
        else if (flags & FLAGS_SPACE)
        {
            buf[len++] = XOR8(' ');
        }
    }

    return _out_rev(out, buffer, idx, maxlen, buf, len, width, flags);
}


template < class T >
static int _vsnprintf(void (*out)(T character, void* buffer, size_t idx, size_t maxlen), T* buffer,
    const size_t maxlen, const T* format, va_list va)
{
    unsigned int flags, width, precision, n;
    size_t idx = 0U;

    if (!buffer)
    {
        // use null output function
        out = (decltype(out))_out_null;
    }

    constexpr bool bWide = std::is_same< wchar_t, T >::value;

    while (*format)
    {
        // format specifier?  %[flags][width][.precision][length]
        if (*format != '%')
        {
            // no
            out(*format, buffer, idx++, maxlen);
            format++;
            continue;
        }
        else
        {
            // yes, evaluate it
            format++;
        }

        // evaluate flags
        flags = 0U;
        do
        {
            switch (*format)
            {
            case '0':
                flags |= FLAGS_ZEROPAD;
                format++;
                n = 1U;
                break;
            case '-':
                flags |= FLAGS_LEFT;
                format++;
                n = 1U;
                break;
            case '+':
                flags |= FLAGS_PLUS;
                format++;
                n = 1U;
                break;
            case ' ':
                flags |= FLAGS_SPACE;
                format++;
                n = 1U;
                break;
            case '#':
                flags |= FLAGS_HASH;
                format++;
                n = 1U;
                break;
            default: n = 0U; break;
            }
        } while (n);

        // evaluate width field
        width = 0U;
        if (_is_digit(*format))
        {
            width = _atoi(&format);
        }
        else if (*format == '*')
        {
            const int w = va_arg(va, int);
            if (w < 0)
            {
                flags |= FLAGS_LEFT; // reverse padding
                width = (unsigned int)-w;
            }
            else
            {
                width = (unsigned int)w;
            }
            format++;
        }

        // evaluate precision field
        precision = 0U;
        if (*format == '.')
        {
            flags |= FLAGS_PRECISION;
            format++;
            if (_is_digit(*format))
            {
                precision = _atoi(&format);
            }
            else if (*format == '*')
            {
                const int prec = (int)va_arg(va, int);
                precision = prec > 0 ? (unsigned int)prec : 0U;
                format++;
            }
        }

        // evaluate length field
        switch (*format)
        {
        case ('l'):
            flags |= FLAGS_LONG;
            format++;
            if (*format == XOR8('l'))
            {
                flags |= FLAGS_LONG_LONG;
                format++;
            }
            break;
        case ('h'):
            flags |= FLAGS_SHORT;
            format++;
            if (*format == XOR8('h'))
            {
                flags |= FLAGS_CHAR;
                format++;
            }
            break;
#if defined( PRINTF_SUPPORT_PTRDIFF_T )
        case ('t'):
            flags |= (sizeof(ptrdiff_t) == sizeof(long) ? FLAGS_LONG : FLAGS_LONG_LONG);
            format++;
            break;
#endif
        case ('j'):
            flags |= (sizeof(intmax_t) == sizeof(long) ? FLAGS_LONG : FLAGS_LONG_LONG);
            format++;
            break;
        case ('z'):
            flags |= (sizeof(size_t) == sizeof(long) ? FLAGS_LONG : FLAGS_LONG_LONG);
            format++;
            break;
        default: break;
        }

        // evaluate specifier
        switch (*format)
        {
        case 'd':
        case 'i':
        case 'u':
        case 'x':
        case 'X':
        case 'o':
        case 'b':
        {
            // set the base
            unsigned int base;
            if (*format == 'x' || *format == 'X')
            {
                base = 16U;
            }
            else if (*format == 'o')
            {
                base = 8U;
            }
            else if (*format == 'b')
            {
                base = 2U;
            }
            else
            {
                base = 10U;
                flags &= ~FLAGS_HASH; // no hash for dec format
            }
            // uppercase
            if (*format == 'X')
            {
                flags |= FLAGS_UPPERCASE;
            }

            // no plus or space flag for u, x, X, o, b
            if ((*format != 'i') && (*format != 'd'))
            {
                flags &= ~(FLAGS_PLUS | FLAGS_SPACE);
            }

            // ignore '0' flag when precision is given
            if (flags & FLAGS_PRECISION)
            {
                flags &= ~FLAGS_ZEROPAD;
            }

            // convert the integer
            if ((*format == 'i') || (*format == 'd'))
            {
                // signed
                if (flags & FLAGS_LONG_LONG)
                {
#if defined( PRINTF_SUPPORT_LONG_LONG )
                    const long long value = va_arg(va, long long);
                    idx = _ntoa_long_long(out, buffer, idx, maxlen, (unsigned long long)(value > 0 ? value : 0 - value),
                        value < 0, base, precision, width, flags);
#endif
                }
                else if (flags & FLAGS_LONG)
                {
                    const long value = va_arg(va, long);
                    idx = _ntoa_long(out, buffer, idx, maxlen, (unsigned long)(value > 0 ? value : 0 - value), value < 0,
                        base, precision, width, flags);
                }
                else
                {
                    const int value = (flags & FLAGS_CHAR) ? (char)va_arg(va, int)
                        : (flags & FLAGS_SHORT) ? (short int)va_arg(va, int)
                        : va_arg(va, int);
                    idx = _ntoa_long(out, buffer, idx, maxlen, (unsigned int)(value > 0 ? value : 0 - value), value < 0,
                        base, precision, width, flags);
                }
            }
            else
            {
                // unsigned
                if (flags & FLAGS_LONG_LONG)
                {
#if defined( PRINTF_SUPPORT_LONG_LONG )
                    idx = _ntoa_long_long(
                        out, buffer, idx, maxlen, va_arg(va, unsigned long long), false, base, precision, width, flags);
#endif
                }
                else if (flags & FLAGS_LONG)
                {
                    idx = _ntoa_long(
                        out, buffer, idx, maxlen, va_arg(va, unsigned long), false, base, precision, width, flags);
                }
                else
                {
                    const unsigned int value = (flags & FLAGS_CHAR) ? (unsigned char)va_arg(va, unsigned int)
                        : (flags & FLAGS_SHORT) ? (unsigned short int)va_arg(va, unsigned int)
                        : va_arg(va, unsigned int);
                    idx = _ntoa_long(out, buffer, idx, maxlen, value, false, base, precision, width, flags);
                }
            }
            format++;
            break;
        }
#if defined( PRINTF_SUPPORT_FLOAT )
        case 'f':
        case 'F':
            if (*format == 'F')
                flags |= FLAGS_UPPERCASE;
            idx = _ftoa(out, buffer, idx, maxlen, va_arg(va, double), precision, width, flags);
            format++;
            break;
#if defined( PRINTF_SUPPORT_EXPONENTIAL )
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if ((*format == 'g') || (*format == 'G'))
                flags |= FLAGS_ADAPT_EXP;
            if ((*format == 'E') || (*format == 'G'))
                flags |= FLAGS_UPPERCASE;
            idx = _etoa(out, buffer, idx, maxlen, va_arg(va, double), precision, width, flags);
            format++;
            break;
#endif // PRINTF_SUPPORT_EXPONENTIAL
#endif // PRINTF_SUPPORT_FLOAT
        case 'c':
        {
            unsigned int l = 1U;
            // pre padding
            if (!(flags & FLAGS_LEFT))
            {
                while (l++ < width)
                {
                    out(' ', buffer, idx++, maxlen);
                }
            }
            // char output
            out((char)va_arg(va, int), buffer, idx++, maxlen);
            // post padding
            if (flags & FLAGS_LEFT)
            {
                while (l++ < width)
                {
                    out(' ', buffer, idx++, maxlen);
                }
            }
            format++;
            break;
        }

        case 's':
        case 'S':
        {
            const char* p = va_arg(va, char*);
            bool unicode = (*format == 'S' && !bWide) || (*format == 's' && bWide);

            unsigned int l = unicode ? wcslen((wchar_t*)p) : _strnlen_s(p, precision ? precision : (size_t)-1);
            // pre padding
            if (flags & FLAGS_PRECISION)
            {
                l = (l < precision ? l : precision);
            }
            if (!(flags & FLAGS_LEFT))
            {
                while (l++ < width)
                {
                    out(' ', buffer, idx++, maxlen);
                }
            }
            // string output
            while ((*p != 0) && (!(flags & FLAGS_PRECISION) || precision--))
            {
                out(unicode ? *(wchar_t*)p : *p, buffer, idx++, maxlen);
                p += unicode ? 2 : 1;
            }
            // post padding
            if (flags & FLAGS_LEFT)
            {
                while (l++ < width)
                {
                    out(' ', buffer, idx++, maxlen);
                }
            }
            format++;
            break;
        }

        case 'p':
        {
            width = sizeof(void*) * 2U;
            flags |= FLAGS_ZEROPAD | FLAGS_UPPERCASE;
#if defined( PRINTF_SUPPORT_LONG_LONG )
            const bool is_ll = sizeof(uintptr_t) == sizeof(long long);
            if (is_ll)
            {
                idx = _ntoa_long_long(
                    out, buffer, idx, maxlen, (uintptr_t)va_arg(va, void*), false, XOR64(16U), precision, width, flags);
            }
            else
            {
#endif
                idx = _ntoa_long(out, buffer, idx, maxlen, (unsigned long)((uintptr_t)va_arg(va, void*)), false,
                    XOR64(16U), precision, width, flags);
#if defined( PRINTF_SUPPORT_LONG_LONG )
            }
#endif
            format++;
            break;
        }

        case '%':
            out('%', buffer, idx++, maxlen);
            format++;
            break;

        default:
            out(*format, buffer, idx++, maxlen);
            format++;
            break;
        }
    }

    // termination
    out((char)0, buffer, idx < maxlen ? idx : maxlen - 1U, maxlen);

    // return written chars without terminating \0
    return (int)idx;
}

int vsnprintf_(char* buffer, size_t count, const char* format, va_list va)
{
    return _vsnprintf(_out_buffer, buffer, count, format, va);
}

int __cdecl __stdio_common_vsprintf_s(_In_ unsigned __int64 _Options, _Out_writes_z_(_BufferCount) char* _Buffer,
    _In_ size_t _BufferCount, _In_z_ _Printf_format_string_params_(2) char const* _Format, _In_opt_ _locale_t _Locale,
    va_list _ArgList)
{
    return vsnprintf_(_Buffer, _BufferCount, _Format, _ArgList);
}

int __cdecl __stdio_common_vsprintf(_In_ unsigned __int64 _Options, _Out_writes_opt_z_(_BufferCount) char* _Buffer,
    _In_ size_t _BufferCount, _In_z_ _Printf_format_string_params_(2) char const* _Format, _In_opt_ _locale_t _Locale,
    va_list _ArgList)
{
    return vsnprintf_(_Buffer, _BufferCount, _Format, _ArgList);
}

#pragma function( strcspn )
size_t __cdecl strcspn(const char* p, const char* s)
{
    int i, j;

    for (i = 0; p[i]; i++)
    {
        for (j = 0; s[j]; j++)
        {
            if (s[j] == p[i])
                break;
        }
        if (s[j])
            break;
    }
    return (i);
}

#define ISSPACE " \t\n\r\f\v"
#define MAXLN   0x300
static int vsscanf_(const char* buf, const char* s, va_list ap)
{
    int count, noassign, width, base, lflag;
    const char* tc;
    char* t, tmp[MAXLN];

    count = noassign = width = lflag = 0;
    while (*s && *buf)
    {
        while (isspace(*s))
            s++;
        if (*s == '%')
        {
            s++;
            for (; *s; s++)
            {
                if (strchr(_("dibouxcsefg%"), *s))
                    break;
                if (*s == '*')
                    noassign = 1;
                else if (*s == 'l' || *s == 'L')
                    lflag = 1;
                else if (*s >= '1' && *s <= '9')
                {
                    for (tc = s; isdigit(*s); s++)
                        ;
                    strncpy(tmp, tc, s - tc);
                    tmp[s - tc] = '\0';
                    atob((uint32_t*)&width, tmp, 10);
                    s--;
                }
            }
            if (*s == 's')
            {
                while (isspace(*buf))
                    buf++;
                if (!width)
                    width = strcspn(buf, ISSPACE);
                if (!noassign)
                {
                    strncpy(t = va_arg(ap, char*), buf, width);
                    t[width] = '\0';
                }
                buf += width;
            }
            else if (*s == 'c')
            {
                if (!width)
                    width = 1;
                if (!noassign)
                {
                    strncpy(t = va_arg(ap, char*), buf, width);
                    t[width] = '\0';
                }
                buf += width;
            }
            else if (strchr(_("dobxu"), *s))
            {
                while (isspace(*buf))
                    buf++;
                if (*s == 'd' || *s == 'u')
                    base = 10;
                else if (*s == 'x')
                    base = 16;
                else if (*s == 'o')
                    base = 8;
                else if (*s == 'b')
                    base = 2;
                if (!width)
                {
                    if (isspace(*(s + 1)) || *(s + 1) == 0)
                        width = strcspn(buf, ISSPACE);
                    else
                        width = strchr(buf, *(s + 1)) - buf;
                }
                strncpy(tmp, buf, width);
                tmp[width] = '\0';
                buf += width;
                if (!noassign)
                    atob(va_arg(ap, uint32_t*), tmp, base);
            }
            if (!noassign)
                count++;
            width = noassign = lflag = 0;
            s++;
        }
        else
        {
            while (isspace(*buf))
                buf++;
            if (*s != *buf)
                break;
            else
                s++, buf++;
        }
    }
    return (count);
}

int __cdecl __stdio_common_vsscanf(_In_ unsigned __int64 _Options,
    _In_reads_(_BufferCount) _Pre_z_ char const* _Buffer, _In_ size_t _BufferCount,
    _In_z_ _Scanf_format_string_params_(2) char const* _Format, _In_opt_ _locale_t _Locale, va_list _ArgList)
{
    return vsscanf_(_Buffer, _Format, _ArgList);
}


int __cdecl __stdio_common_vswscanf(_In_ unsigned __int64 _Options,
    _In_reads_(_BufferCount) _Pre_z_ wchar_t const* _Buffer, _In_ size_t _BufferCount,
    _In_z_ _Scanf_format_string_params_(2) wchar_t const* _Format, _In_opt_ _locale_t _Locale, va_list _ArgList)
{
    CHAR buf[300];
    sprintf(buf, _("%S"), _Buffer);
    CHAR format[300];
    sprintf(format, _("%S"), _Format);
    return vsscanf_(buf, format, _ArgList);
}



