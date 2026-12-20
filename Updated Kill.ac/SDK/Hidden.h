#pragma once
#include <cstdint>

// Game pointers stored as HiddenValue: flag at +0x10, two encrypted dwords at +0x18.
// Each field has its own cipher (from dumper_decrypts.h for this build). A decrypted
// value is a gchandle when bit 0 is set, otherwise the slot holding the object.
namespace Hidden
{
	inline uint32_t Rotl(uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }

	inline void ClientEntities(uint32_t& v) { v = Rotl(v, 7); v ^= 0xA3A47336; v += 0x7F7483D7; v = Rotl(v, 30); }
	inline void EntityList(uint32_t& v)     { v += 0xF4B1106A; v = Rotl(v, 17); v += 0x9DEDD031; v ^= 0xFA5519B3; }
	inline void Inventory(uint32_t& v)      { v = Rotl(v, 19); v += 0xE242AD20; v ^= 0x5BB0238C; }
	inline void Eyes(uint32_t& v)           { v = Rotl(v, 9); v += 0x10380645; v = Rotl(v, 28); }

	inline uint64_t Resolve(uint64_t hidden, void (*lane)(uint32_t&))
	{
		if (!hidden || !Memory::read<uint8_t>(hidden + Offsets::Field::HiddenValue_hasValue))
			return 0;
		uint32_t w[2] = { Memory::read<uint32_t>(hidden + Offsets::Field::HiddenValue_low), Memory::read<uint32_t>(hidden + Offsets::Field::HiddenValue_high) };
		lane(w[0]); lane(w[1]);
		const uint64_t v = (static_cast<uint64_t>(w[1]) << 32) | w[0];
		if (!v)
			return 0;
		if (v & 1)
		{
			using Target = uint64_t(__fastcall*)(uint64_t);
			static const auto target = reinterpret_cast<Target>(GetProcAddress(GetModuleHandleA("GameAssembly.dll"), "il2cpp_gchandle_get_target"));
			return target ? target(static_cast<uint32_t>(v)) : 0;
		}
		return Memory::read<uint64_t>(v);
	}
}
