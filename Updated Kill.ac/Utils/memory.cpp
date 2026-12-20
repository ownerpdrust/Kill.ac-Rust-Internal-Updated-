#include "pch.h"

#define RVA(Instr, InstrSize) ((DWORD64)Instr + InstrSize + *(LONG*)((DWORD64)Instr + (InstrSize - sizeof(LONG))))
#define ToLower(Char) ((Char >= 'A' && Char <= 'Z') ? (Char + 32) : Char)
template <typename StrType, typename StrType2>
inline bool StrCmp(StrType Str, StrType2 InStr, bool Two)
{
	if (!Str || !InStr) return false;
	wchar_t c1, c2;
	do
	{
		c1 = *Str++; c2 = *InStr++;
		c1 = ToLower(c1); c2 = ToLower(c2);
		if (!c1 && (Two ? !c2 : 1))
			return true;
	} while (c1 == c2); return false;
}

std::uint8_t* Memory::IDAScan(void* module, const char* signature)
{
	auto dosHeader = (PIMAGE_DOS_HEADER)module;
	auto ntHeaders = (PIMAGE_NT_HEADERS)((std::uint8_t*)module + dosHeader->e_lfanew);

	auto sizeOfImage = ntHeaders->OptionalHeader.SizeOfImage;

	int patternBytes[64];
	// we can use memset, it may no be available
	// memset(patternBytes, 0, sizeof(int) * 64);
	int bytesCount = 0;

	auto start = const_cast<char*>(signature);
	auto end = const_cast<char*>(signature) + strlen(signature);

	for (auto current = start; current < end; ++current)
	{
		if (*current == ' ')
			continue;
		if (*current == '?')
		{
			++current;
			if (*current == '?')
				++current;

			patternBytes[bytesCount] = -1;
			++bytesCount;
		}
		else
		{
			patternBytes[bytesCount] = strtoul(current, &current, 16);
			++bytesCount;
		}
	}

	// static auto pattern_to_byte = [](const char* pattern) {
	//     // auto bytes = std::vector<int>{};
	//     auto start = const_cast<char*>(pattern);
	//     auto end   = const_cast<char*>(pattern) + strlen(pattern);

	//     for (auto current = start; current < end; ++current)
	//     {
	//         if (*current == '?')
	//         {
	//             ++current;
	//             if (*current == '?')
	//                 ++current;
	//             bytes.push_back(-1);
	//         }
	//         else
	//         {
	//             bytes.push_back(strtoul(current, &current, 16));
	//         }
	//     }
	//     return bytes;
	// };

	// auto patternBytes = pattern_to_byte(signature);
	auto scanBytes = reinterpret_cast<std::uint8_t*>(module);

	auto        s = bytesCount;   // patternBytes.size();
	const auto& d = patternBytes; // patternBytes.data();

	for (auto i = 0ul; i < sizeOfImage - s; ++i)
	{
		bool found = true;
		for (auto j = 0ul; j < s; ++j)
		{
			if (scanBytes[i + j] != d[j] && d[j] != -1)
			{
				found = false;
				break;
			}
		}
		if (found)
		{
			return &scanBytes[i];
		}
	}
	return nullptr;
}

bool Memory::IsValidCheck(void* m_pPointer)
{
	if (reinterpret_cast<DWORD64>(m_pPointer) <= 0x400000 || reinterpret_cast<DWORD64>(m_pPointer) >= 0x7fffffffffff)
		return false;

	return true;
}

bool Memory::IsValidCheck(uintptr_t m_pPointer)
{
	if (m_pPointer <= 0x400000 || m_pPointer >= 0x7fffffffffff)
		return false;

	return true;
}

PBYTE Memory::ModuleBase(const char* ModuleName)
{
	PPEB_LDR_DATA Ldr = ((PTEB)__readgsqword(FIELD_OFFSET(NT_TIB, Self)))->ProcessEnvironmentBlock->Ldr; void* ModBase = nullptr;
	for (PLIST_ENTRY CurEnt = Ldr->InMemoryOrderModuleList.Flink; CurEnt != &Ldr->InMemoryOrderModuleList; CurEnt = CurEnt->Flink) {
		LDR_DATA_TABLE_ENTRY* pEntry = CONTAINING_RECORD(CurEnt, LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);
		PUNICODE_STRING BaseDllName = (PUNICODE_STRING)&pEntry->Reserved4[0];
		if (!ModuleName || StrCmp(ModuleName, BaseDllName->Buffer, false))
			return (PBYTE)pEntry->DllBase;
	}

	return nullptr;
}

ULONG64 Memory::GetExport(ULONG64 hDll, const char* Name)
{
	PIMAGE_NT_HEADERS NT_Head = (PIMAGE_NT_HEADERS)(hDll + ((PIMAGE_DOS_HEADER)hDll)->e_lfanew);
	PIMAGE_EXPORT_DIRECTORY ExportDir = (PIMAGE_EXPORT_DIRECTORY)(hDll + NT_Head->OptionalHeader.DataDirectory[0].VirtualAddress);

	for (DWORD i = 0; i < ExportDir->NumberOfNames; i++)
	{
		USHORT Ordinal = ((USHORT*)(hDll + ExportDir->AddressOfNameOrdinals))[i];
		const char* ExpName = (const char*)hDll + ((DWORD*)(hDll + ExportDir->AddressOfNames))[i];

		for (int i = 0; ExpName[i] == Name[i]; i++) if (!ExpName[i])
			return hDll + ((DWORD*)(hDll + ExportDir->AddressOfFunctions))[Ordinal];
	} return 0;
}

inline unsigned long CustomStrtoul(const char* str, char** endptr, int base)
{
	unsigned long result = 0;
	const char* current = str;

	// Skip leading whitespace
	while (*current == ' ' || *current == '\t' || *current == '\n' || *current == '\r')
		++current;

	// Process characters in the string
	while (*current)
	{
		char c = *current;
		int value = 0;

		if (c >= '0' && c <= '9')
			value = c - '0';
		else if (c >= 'a' && c <= 'f' && base == 16)
			value = c - 'a' + 10;
		else if (c >= 'A' && c <= 'F' && base == 16)
			value = c - 'A' + 10;
		else
			break; // Invalid character for the base

		if (value >= base)
			break; // Character out of range for the base

		result = result * base + value;
		++current;
	}

	if (endptr)
		*endptr = const_cast<char*>(current);

	return result;
}



uintptr_t Memory::SignatureScan(uintptr_t _module, const char* pattern)
{
	uintptr_t moduleAddress = _module;

	// Convert pattern to byte array manually, avoiding STL.
	auto patternToByte = [](const char* pattern, int* outBytes, int& outSize)
		{
			outSize = 0;
			const char* current = pattern;

			while (*current)
			{
				if (*current == '?')
				{
					outBytes[outSize++] = -1;
					++current;
					if (*current == '?')
						++current;
				}
				else
				{
					char byteStr[3] = { 0 };
					byteStr[0] = *current;
					byteStr[1] = *(current + 1);
					outBytes[outSize++] = CustomStrtoul(byteStr, nullptr, 16);
					current += 2;
				}

				while (*current == ' ') ++current; // Skip spaces.
			}
		};

	const auto dosHeader = (PIMAGE_DOS_HEADER)moduleAddress;
	const auto ntHeaders = (PIMAGE_NT_HEADERS)((uint8_t*)moduleAddress + dosHeader->e_lfanew);

	const auto sizeOfImage = ntHeaders->OptionalHeader.SizeOfImage;
	auto scanBytes = reinterpret_cast<uint8_t*>(moduleAddress);

	int patternBytes[256]; // Fixed-size array for pattern.
	int patternSize = 0;

	patternToByte(pattern, patternBytes, patternSize);

	for (uintptr_t i = 0; i < sizeOfImage - patternSize; ++i)
	{
		bool found = true;
		for (int j = 0; j < patternSize; ++j)
		{
			if (scanBytes[i + j] != patternBytes[j] && patternBytes[j] != -1)
			{
				found = false;
				break;
			}
		}
		if (found)
		{
			return reinterpret_cast<uintptr_t>(&scanBytes[i]);
		}
	}
	return NULL;
}