#include "pch.h"

long long BaseNetworkable::prefabID()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = 0x58; // obfuscated field name on this build
	}

	// EncryptedValue<uint>: a raw read is scrambled. Lane from the live build (as Vlone decrypts it)
	uint32_t v = Memory::read<uint32_t>(reinterpret_cast<UINT_PTR>(this) + var);
	if (!v)
		return 0;
	v = (v << 7) | (v >> 25);
	v += 0xC3CD8EE9;
	return static_cast<uint32_t>((v << 11) | (v >> 21));
	//ILField(long long, ("BaseNetworkable"), ("prefabID"), (""));
}

PlayerItem* BaseNetworkable::worldItem()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	return MemcpyRef<PlayerItem*>{reinterpret_cast<UINT_PTR>(this) + Offsets::WorldItem::Item};
}