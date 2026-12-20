#pragma once

//typedef unsigned long hash_t;
//
//namespace constant
//{
//
//	static constexpr hash_t basis = 14695981039346656037ull;
//	static constexpr hash_t prime = 1099511628211ull;
//
//	// compile-time hash helper function
//	template < class T, typename _ty2 >
//	constexpr hash_t hash_one(const _ty2& c, const T& remain, hash_t value)
//	{
//		return !c ? value : hash_one(remain[0], remain + 1, (value ^ c) * prime);
//	}
//
//	// compile-time hash
//	template < class T >
//	constexpr hash_t hash(const T& str)
//	{
//		return hash_one(str[0], str + 1, basis);
//	}
//
//	template < class T >
//	inline const hash_t hash_rt(T str)
//	{
//		hash_t hash = basis;
//		while (*str)
//		{
//			hash ^= *str;
//			hash *= prime;
//			++str;
//		}
//		return hash;
//	}
//
//	// ensure that the constexpr value is really compile-time constant
//	template < hash_t val >
//	struct test_const
//	{
//		static const hash_t value = val;
//	};
//
//} // namespace constant
//
//#define HASH_VAL( val ) ~static_cast< hash_t >( 1ull * ( ~14695981039346656037ll ^ val ) )
//
//#ifdef _DEBUG
//#define HASH( s ) constant::hash_rt( s )
//#else
//#define HASH( s ) constant::test_const< constant::hash( s ) >::value
//#endif
//
//#define RHASH( s )              constant::hash_rt( s )
//#define HASH_EQUAL( hash, str ) ( hash == RHASH( str ) )
//

#pragma once

#if defined(_M_X64) || defined(__amd64__)
inline constexpr unsigned long long _FNV_offset_basis = 14695981039346656037ULL;
inline constexpr unsigned long long _FNV_prime = 1099511628211ULL;
#else // defined(_WIN64)
inline constexpr unsigned long _FNV_offset_basis = 2166136261U;
inline constexpr unsigned long _FNV_prime = 16777619U;
#endif // defined(_WIN64)

template <size_t in>
struct Ryb
{
	constexpr static size_t value = in;
};

constexpr size_t CompileTimeFnv1aHash(const char* m_szString, size_t m_nValue = ::_FNV_offset_basis)
{
	return (*m_szString ? CompileTimeFnv1aHash(m_szString + 1, (m_nValue ^= *m_szString) * ::_FNV_prime) : m_nValue);
}
constexpr size_t CompileTimeFnv1aHash(const wchar_t* m_szString, size_t m_nValue = ::_FNV_offset_basis)
{
	return (*m_szString ? CompileTimeFnv1aHash(m_szString + 1, (m_nValue ^= *m_szString) * ::_FNV_prime) : m_nValue);
}
static inline size_t RunTimeFnv1aHash(const char* m_szString, size_t m_nValue = ::_FNV_offset_basis)
{
	if ( !m_szString
		|| ( uint64_t )m_szString >= 0xFFFFFFFFFFFFFFFF )
		return 0;

	return (*m_szString ? RunTimeFnv1aHash(m_szString + 1, (m_nValue ^= *m_szString) * ::_FNV_prime) : m_nValue);
}
static inline size_t RunTimeFnv1aHash(const wchar_t* m_szString, size_t m_nValue = ::_FNV_offset_basis)
{
	if ( !m_szString
		|| ( uint64_t )m_szString >= 0xFFFFFFFFFFFFFFFF )
		return 0;

	return (*m_szString ? RunTimeFnv1aHash(m_szString + 1, (m_nValue ^= *m_szString) * ::_FNV_prime) : m_nValue);
}

#define HASH_CTIME(x) Ryb<CompileTimeFnv1aHash(x)>::value
#define HASH_RUNTIME(x) RunTimeFnv1aHash(x)
#define HASH_EQUAL2(xx, yy) (xx == yy)


constexpr uint32_t il2cpp_khash(const char* str) {
	uint32_t hash = 2166136261u; // 32-bit FNV offset basis
	const uint32_t prime = 16777619u; // 32-bit FNV prime

	while (*str) {
		hash ^= static_cast<uint8_t>(*str++);
		hash *= prime;
	}

	// shrink to desired range (for example 0–10,000,000)
	return hash % 10000000u;
}