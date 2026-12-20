#include "pch.h"

float AttackEntity::GetRepeatDelay()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = Offsets::Field::AttackEntity_repeatDelay;
	}

	return MemcpyRef<float>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(float, ("AttackEntity"), ("repeatDelay"), (""));
}

bool AttackEntity::IsFullyDeployed()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	// AttackEntity.IsFullyDeployed by address: its class table slot holds another function
	const auto deployed = reinterpret_cast<bool(*)(void*, void*)>(m_game_assembly + Offsets::Field::AttackEntity_IsFullyDeployed);
	return deployed(this, nullptr);
}

bool AttackEntity::HasAttackCooldown()
{
	//basemelee.oninput
	//"E8 ?? ?? ?? ?? 84 C0 0F 85 BB 00 00 00 F3 0F 10 0D"
	//"E8 ?? ?? ?? ?? 84 C0 0F 85 7B FF FF FF F3 0F 10 8B 24 02 00 00 45 33 C0 48 8B CB E8"
	if (!Memory::IsValidCheck(this))
		return 0;


	using function_t = bool* ( * )( void* );

	const auto& pointer = reinterpret_cast< function_t >( m_game_assembly + Offsets::AttackEntity::HasAttackCooldown );

	using FunctionPointer = bool* (*)(void*);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::AttackEntity::HasAttackCooldown);

	// Generate function information using the function pointer.
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, this);
	unsigned char result = (unsigned char)(aaaaa & 0xFF);

	return ( unsigned char )( aaaaa & 0xFF );
}

void AttackEntity::StartAttackCooldown(float cooldown)
{
	//"E8 ?? ?? ?? ?? 4C 8B 05 ?? ?? ?? ?? 45 33 C9 33 D2 48 8B CF E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 48 8B BB 08 02 00 00"
	// "E8 ?? ?? ?? ?? 4C 8B 05 ?? ?? ?? ?? 45 33 C9 33 D2 48 8B CF E8"
	if (!Memory::IsValidCheck(this))
		return;
	using FunctionPointer = void (*)(void*, float);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::AttackEntity::StartAttackCooldown);

	// Generate function information using the function pointer.
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	return detail::g_uwd_caller->call<void>(&func_info, this, cooldown);

	//static const auto ActiveSelf = *reinterpret_cast<uintptr_t(**)(BaseEntity*)>(il2cpp::method(_("AttackEntity"), _("%de72e19fb42d3de5dd4d2ff8c3f59548443def1f"), _("")));
	//return safe.call<void>(ActiveSelf, this);
}