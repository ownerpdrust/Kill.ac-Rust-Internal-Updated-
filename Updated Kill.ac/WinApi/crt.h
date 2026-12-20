#pragma once



struct _iobuff {
	char* _ptr;
	int   _cnt;
	char* _base;
	int   _flag;
	int   _file;
	int   _charbuf;
	int   _bufsiz;
	char* _tmpfname;
};
typedef struct _iobuff FILEEE;

typedef int(WINAPI* Proto_printf)(const char* format, ...);
typedef FILEEE* (WINAPI* Proto_freopen)(const char* path, const char* mode, FILEEE* stream);
typedef FILEEE* (WINAPI* Proto_iob_func)();

inline Proto_printf Log = NULL;
inline Proto_freopen freopen1 = NULL;
inline Proto_iob_func iob_func = NULL;

#define stdout1 (&iob_func()[1]);

inline unsigned int m_wcslen(const wchar_t* str)
{
	int cnt = 0;
	if (!str)
		return 0;
	for (; *str != '\0'; ++str)
		++cnt;
	return cnt;
}

inline bool m_strcmp(const char* a, const char* b) {

	if (!a || !b) return !a && !b;

	int ret = 0;
	unsigned char* p1 = (unsigned char*)a;
	unsigned char* p2 = (unsigned char*)b;
	while (!(ret = *p1 - *p2) && *p2)
		++p1, ++p2;

	return ret == 0;
}

namespace constant
{

    template < class T >
    constexpr bool is_terminator(const T character)
    {
        return (character == static_cast<const T>(0));
    }

    template < class T >
    constexpr bool is_space(const T character)
    {
        return (character == static_cast<const T>(32));
    }

    template < class T >
    constexpr bool is_question(const T character)
    {
        return (character == static_cast<const T>(63));
    }

    template < class T >
    constexpr bool is_decimal(const T character)
    {
        return (character >= static_cast<const T>(48) && character <= static_cast<const T>(57));
    }

    template < class T >
    constexpr bool is_lower(const T character)
    {
        return (character >= static_cast<const T>(97) && character <= static_cast<const T>(122));
    }

    template < class T >
    constexpr bool is_upper(const T character)
    {
        return (character >= static_cast<const T>(65) && character <= static_cast<const T>(90));
    }

    template < class T >
    constexpr T to_lower(const T character)
    {
        if (is_upper(character))
        {
            return (character + static_cast<const T>(32));
        }

        return character;
    }

    template < class T >
    constexpr bool is_alpha(const T character)
    {
        return ((character > 64 && character < 91) || (character > 96 && character <= 122));
    }

    template < class T >
    constexpr bool to_upper(const T character)
    {
        if (is_lower(character))
        {
            return (character - static_cast<const T>(32));
        }

        return character;
    }

} // namespace constant

