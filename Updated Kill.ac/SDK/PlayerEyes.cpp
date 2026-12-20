#include "pch.h"
//
//quat_t& PlayerEyes::GetBodyRotation()
//{
//	if (!Memory::IsValidCheck(this))
//		return quat_t();
//
//	static uintptr_t var = 0x402402;
//
//	if (var == 0x402402)
//	{
//		var = il2cpp::offset(_("PlayerEyes"), _("%947e1b9c3e8f39885784a0d8046587170d846575"));
//	}
//
//	return MemcpyRef<quat_t>{reinterpret_cast<UINT_PTR>(this) + var};
//	//ILFieldOffset(quat_t, 0x50);
////	ILField(quat_t, ("PlayerEyes"), ("%472fb18392aa274d3f574b3e1ecadc8228ce2cab"), ("")); //0x50
//}

quat_t PlayerEyes::parentRotation()
{
	//if(!Memory::IsValidCheck(this))
	//	return quat_t();	

	//if(!Memory::IsValidCheck(Core::LocalPlayer))
	//	return quat_t();

	//if(Core::LocalPlayer->get_mounted() != nullptr)
	//	return quat_t();
	///*get
	//{
	//	if (base.baseEntity.isMounted || !(base.transform.parent != null))
	//	{
	//		return Quaternion.identity;
	//	}
	//	return Quaternion.Euler(0f, base.transform.parent.rotation.eulerAngles.y, 0f);
	//}*/
	return quat_t();
}

Vector3 PlayerEyes::GetPosition()
{
	if (!Memory::IsValidCheck(this))
		return Vector3();

	//"E8 ?? ?? ?? ?? 33 D2 48 8B CB F2 0F 10 30 8B 70 08 E8 ?? ?? ?? ?? 48 85 C0 0F 84 5F 01 00 00"

	using LocalP = Vector3(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::PlayerEyes::GetPosition);
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	Vector3 out;
	detail::g_uwd_caller->call<HeldEntity*>(&func_info, &out, this, nullptr);
	return out;
}

Vector3 PlayerEyes::BodyForward()
{
	if (!Memory::IsValidCheck(this))
		return {};

	using LocalP = Vector3(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::PlayerEyes::BodyForward);
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	Vector3 out;
	detail::g_uwd_caller->call<HeldEntity*>(&func_info, &out, this);
	return out;
}