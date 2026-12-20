#pragma once

struct il2cppObject
{
	void* m_pClass = nullptr;
	void* m_pMonitor = nullptr;
};

struct il2cppArrayBounds
{
	uintptr_t m_uLength;
	int m_iLowerBound;
};

template<typename T>
struct il2cppArray : il2cppObject
{
    il2cppArrayBounds* m_pBounds = nullptr;
    uintptr_t m_uMaxLength = 0;

    // Calculate start of array elements
    uintptr_t GetData()
    {
        return (uintptr_t)this + sizeof(il2cppArray<T>);
    }

    T& operator[](unsigned int m_uIndex)
    {
        if (m_uIndex >= m_uMaxLength)
            throw std::out_of_range("Index out of bounds");

        return *Memory::read<T*>(GetData() + sizeof(T) * m_uIndex);
    }
    T ReadAt(unsigned int index)
    {
        return Memory::read<T>(GetData() + sizeof(T) * index);
    }
    void WriteAt(unsigned int index, T value)
    {
        Memory::write<T>(GetData() + sizeof(T) * index, value);
    }
    T& At(unsigned int m_uIndex)
    {
        return operator[](m_uIndex);
    }

    void Insert(T* m_pArray, uintptr_t m_uSize, uintptr_t m_uIndex = 0)
    {
        if ((m_uSize + m_uIndex) >= m_uMaxLength)
        {
            if (m_uIndex >= m_uMaxLength)
                return;

            m_uSize = m_uMaxLength - m_uIndex;
        }

        for (uintptr_t u = 0; u < m_uSize; ++u)
            operator[](u + m_uIndex) = m_pArray[u];
    }

    void Fill(T m_tValue)
    {
        for (uintptr_t u = 0; u < m_uMaxLength; ++u)
            operator[](u) = m_tValue;
    }

    void Clear()
    {
        Fill(T{});
        m_uMaxLength = 0;
    }
};

template<typename T>
class Array {
public:
	inline T Get(uint32_t idx)
	{
		const auto internal_list = reinterpret_cast<uintptr_t>(this + 0x20);
		return Memory::read<T>(internal_list + idx * sizeof(T));
	}
	inline T GetValue(uint32_t idx) {
		const auto list = Memory::read<uintptr_t>((uintptr_t)this + 0x10);
		const auto internal_list = list + 0x20;
		return Memory::read<T>(internal_list + idx * sizeof(T));
	}
	inline T operator[](uint32_t idx) { return Get(idx); }
	inline const uint32_t GetSize() { return Memory::read<uint32_t>((uintptr_t)this + 0x18); }

};
inline uintptr_t m_game_assembly;
//class KClass
//{
//	char pad_0000[16]; //0x0000
//public:
//	char* ClassName; //0x0010
//	char* NameSpace; //0x0018
//	char pad_0020[56]; //0x0020
//	KClass* Parent; //0x0058
//}; //Size: 0x0060
//static_assert(sizeof(KClass) == 0x60);
//
//class __declspec(align(8)) UnitySystem
//{
//public:
//	KClass* klass;
//private:
//	void* monitor;
//};

class BufferList 
{
public:
	UINT_PTR Count; //0x0010
	UINT_PTR* List; //0x0018

	// Double check on this
	//
	template<typename T = void*>
	T* Get(size_t Index)
	{
		return (T*)List[Index + 4];
	}
}; //Size: 0x0020
class ListDictionary {
public:
	char pad_0000[0x20];
	class BufferList* keys;
	class BufferList* vals;
};
//
//namespace detail
//{
//	inline uwd_engine::uwd_builder* g_uwd_caller;
//	inline uwd_engine::uwd_builder* g_uwd_caller_unity;
//
//
//
//}