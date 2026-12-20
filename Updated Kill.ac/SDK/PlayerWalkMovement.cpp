#include "pch.h"

void PlayerWalkMovement::TeleportTo(Vector3 pos, BasePlayer* player)
{
	if (!Memory::IsValidCheck(this))
		return;

	using FunctionPointer = void(*)(void*, Vector3, BasePlayer*);
	static auto functionPointer = reinterpret_cast<FunctionPointer>((m_game_assembly + Offsets::Field::PlayerWalkMovement_TeleportTo));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	return detail::g_uwd_caller->call<void>(&func_info, this, &pos, player);
}
