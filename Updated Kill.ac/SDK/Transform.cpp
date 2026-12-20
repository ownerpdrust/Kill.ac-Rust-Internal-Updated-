#include "pch.h"

void Transform::SetPosition(Vector3 position)
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void(*)(void*, Vector3);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("set_position"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	return detail::g_uwd_caller->call<void>(&func_info, this, &position);
}

Vector3 Transform::InverseTransformPoint(Vector3 p0)
{
	if (!Memory::IsValidCheck(this))
		return {};
	using LocalP = Vector3(*)(Transform*, Vector3);
	static LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("InverseTransformPoint"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(addr))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(addr);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, &p0);
	return data;
}

VMatrix Transform::GetLocalToWorldMatrix()
{
	if (!Memory::IsValidCheck(this))
		return {};

	using LocalP = VMatrix(*)(Transform*, Vector3);
	static LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("get_localToWorldMatrix"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(addr))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(addr);
	VMatrix data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
	return data;
}

Vector3 Transform::get_forward()
{
	if (!Memory::IsValidCheck(this))
		return {};

	using LocalP = Vector3(*)(Transform*, Vector3);
	static LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("get_forward"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(addr))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(addr);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
	return data;
}
Vector3 Transform::GetLossyScale()
{
	if (!Memory::IsValidCheck(this))
		return {};

	using LocalP = Vector3(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("get_lossyScale"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};
	//ILCall(Vector3, "Transform", "get_position", "UnityEngine", "", this);
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
	return data;
}
Vector3 Transform::GetPosition()
{
	if (!Memory::IsValidCheck(this))
		return {};

	using LocalP = Vector3 (*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("get_position"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};
	//ILCall(Vector3, "Transform", "get_position", "UnityEngine", "", this);
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
	return data;
}			
Vector3 Transform::TransformPoint(Vector3 p0)
{
	using LocalP = Vector3(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("TransformPoint"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};
	//ILCall(Vector3, "Transform", "get_position", "UnityEngine", "", this);
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, &p0);
	return data;
}
Vector3 Transform::TransformDirection(Vector3 p0)
{
	using LocalP = Vector3(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("TransformDirection"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};
	//ILCall(Vector3, "Transform", "get_position", "UnityEngine", "", this);
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, &p0);
	return data;
}

Vector3 Transform::InverseTransformDirection(Vector3 p0)
{
	using LocalP = Vector3(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("InverseTransformDirection"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};
	//ILCall(Vector3, "Transform", "get_position", "UnityEngine", "", this);
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, &p0);
	return data;
}

void Transform::SetLocalPosition(Vector3 pos)
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void(*)(void*, Vector3);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("set_localPosition"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	return detail::g_uwd_caller->call<void>(&func_info, this, &pos);
}

Vector3 Transform::GetLocalPosition()
{
	if (!Memory::IsValidCheck(this))
		return {};

	using LocalP = Vector3(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("get_localPosition"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};
	//ILCall(Vector3, "Transform", "get_position", "UnityEngine", "", this);
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
	return data;
}

quat_t Transform::GetRotation()
{
	using LocalP = quat_t(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Transform"), _("get_rotation"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};
	//ILCall(Vector3, "Transform", "get_position", "UnityEngine", "", this);
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	quat_t data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
	return data;
}

Transform* Transform::GetParent()
{
	ILCall(Transform*, Transform*(*)(Transform*), "Transform", "get_parent", 0, "UnityEngine", this);
}

//void Transform::SetLocalPosition(Vector3 position)
//{
//	ILCall(void, void (*)(Transform*, Vector3), "Transform", "set_localPosition", "UnityEngine", 1, this, &position);
//}	
//
//void Transform::SetLocalScale(Vector3 scale)
//{
//	ILCall(void, void (*)(Transform*, Vector3), "Transform", "set_localScale", "UnityEngine", 1, this, &scale);
//}

//Vector3 Transform::GetLocalPosition()
//{
//	ILCall(Vector3, Vector3(*)(Transform*) "Transform", "get_localPosition", "UnityEngine", 0, this);
//}
//
//Vector3 Transform::GetLocalScale()
//{
//	ILCall(Vector3, Vector3(*)(Transform*) "Transform", "get_localScale", "UnityEngine", 0, this);
//}
//
//quat_t Transform::GetRotation()
//{
//	ILCall(quat_t, "Transform", "get_rotation", "UnityEngine", "", this);
//}

//void Transform::SetRotation(quat_t rot)
//{
//	ILCall(void, "Transform", "set_rotation", "UnityEngine", "UnityEngine.Quaternion", this, rot);
//}