#pragma once
#undef LOBYTE
#undef HIBYTE
#undef LOWORD
#undef HIWORD
#undef LODWORD
#undef HIDWORD

#undef BYTE1
#undef BYTE2
#undef WORD1
#undef WORD2

//
// unsigned
//

#define BYTE_ELEMENT( Data, Index )  ( *( (std::uint8_t*)&( Data ) + Index ) )
#define WORD_ELEMENT( Data, Index )  ( *( (std::uint16_t*)&( Data ) + Index ) )
#define DWORD_ELEMENT( Data, Index ) ( *( (std::uint32_t*)&( Data ) + Index ) )

#define LOBYTE( Data ) BYTE_ELEMENT( Data, 0 )
#define HIBYTE( Data ) BYTE_ELEMENT( Data, 1 )

#define LOWORD( Data ) WORD_ELEMENT( Data, 0 )
#define HIWORD( Data ) WORD_ELEMENT( Data, 1 )

#define LODWORD( Data ) DWORD_ELEMENT( Data, 0 )
#define HIDWORD( Data ) DWORD_ELEMENT( Data, 1 )

#define BYTE1( Data ) BYTE_ELEMENT( Data, 1 )
#define BYTE2( Data ) BYTE_ELEMENT( Data, 2 )

#define WORD1( Data ) WORD_ELEMENT( Data, 1 )
#define WORD2( Data ) WORD_ELEMENT( Data, 2 )

#define DWORD1( Data ) DWORD_ELEMENT( Data, 1 )
#define DWORD2( Data ) DWORD_ELEMENT( Data, 2 )

//
// signed
//

#define SBYTE_ELEMENT( Data, Index )  ( *( (std::int8_t*)&( Data ) + Index ) )
#define SWORD_ELEMENT( Data, Index )  ( *( (std::int16_t*)&( Data ) + Index ) )
#define SDWORD_ELEMENT( Data, Index ) ( *( (std::int32_t*)&( Data ) + Index ) )

#define SLOBYTE( Data ) SBYTE_ELEMENT( Data, 0 )
#define SHIBYTE( Data ) SBYTE_ELEMENT( Data, 1 )

#define SLOWORD( Data ) SWORD_ELEMENT( Data, 0 )
#define SHIWORD( Data ) SWORD_ELEMENT( Data, 1 )

#define SLODWORD( Data ) SDWORD_ELEMENT( Data, 0 )
#define SHIDWORD( Data ) SDWORD_ELEMENT( Data, 1 )

#define SBYTE1( Data ) SBYTE_ELEMENT( Data, 1 )
#define SBYTE2( Data ) SBYTE_ELEMENT( Data, 2 )

#define SWORD1( Data ) SWORD_ELEMENT( Data, 1 )
#define SWORD2( Data ) SWORD_ELEMENT( Data, 2 )

#define SDWORD1( Data ) SDWORD_ELEMENT( Data, 1 )
#define SDWORD2( Data ) SDWORD_ELEMENT( Data, 2 )
template<typename T>
struct MemcpyRef {
    uintptr_t addr;

    operator T() const {
        T value;
        safe_memcpy(&value, reinterpret_cast<void*>(addr), sizeof(T));
        return value;
    }

    MemcpyRef& operator=(const T& val) {
        safe_memcpy(reinterpret_cast<void*>(addr), &val, sizeof(T));
        return *this;
    }
};
namespace Memory
{
    /*template<typename T = uintptr_t, typename A>
    T& read(A address) {
        auto addresss = (DWORD64)address;
        return reinterpret_cast<T&>(addresss);

    }*/
    template<typename T = uintptr_t, typename A>
    bool read2(A address, T& outValue) {
        auto addr = (DWORD64)address;
        if (addr > 0x40000 && (addr + sizeof(T)) < 0x7FFFFFFF0000) {
            safe_memcpy(&outValue, reinterpret_cast<void*>(addr), sizeof(T));
            return true;
        }
        return false;
    }
    template<typename T = uintptr_t, typename A>
    T read(A address) {
        T value{};
        auto addr = (DWORD64)address;
        if (addr > 0x40000 && (addr + sizeof(T)) < 0x7FFFFFFF0000)
            safe_memcpy(&value, reinterpret_cast<void*>(addr), sizeof(T));
        return value;
    }

    template <typename T>
    void write(uint64_t address, const T& data) {
        if (address > 0x40000 && (address + sizeof(T)) < 0x7FFFFFFF0000) {
            safe_memcpy(reinterpret_cast<void*>(address), &data, sizeof(T));
        }
    }
    std::uint8_t* IDAScan(void* module, const char* signature);

    bool IsValidCheck(uintptr_t m_pPointer);
    bool IsValidCheck(void* m_pPointer);

    ULONG64 GetExport(ULONG64 hDll, const char* Name);
    PBYTE ModuleBase(const char* ModuleName);

    uintptr_t SignatureScan(uintptr_t _module, const char* pattern);

}
