#include "pch.h"
Array< Transform* >* Model::boneTransforms()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = Offsets::Field::Model_boneTransforms;
	}

	return MemcpyRef<Array< Transform* >*>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(Array< Transform* >*, ("Model"), ("boneTransforms"), (""));
}

Transform* Model::rootBone()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = Offsets::Field::Model_rootBone;
	}

	return MemcpyRef<Transform*>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(Transform*, ("Model"), ("rootBone"), (""));
}

void BaseEntity::SetNetworkPosition(Vector3 pos) {
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void (*)(void*, Vector3);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BaseEntity"), _("SetNetworkPosition"), _(""), 1)));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, &pos);
}


Bounds BaseEntity::GetBounds()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = Offsets::Field::BaseEntity_bounds;
	}

	return MemcpyRef<Bounds>{reinterpret_cast<UINT_PTR>(this) + var};
}


Model* BaseEntity::model()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = Offsets::Field::BaseEntity_model;
	}

	return MemcpyRef<Model*>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(Model*, ("BaseEntity"), ("model"), (""));
}

Vector3 BaseEntity::GetWorldVelocity() {

	if (!Memory::IsValidCheck(this))
		return Vector3();

	//"E8 ?? ?? ?? ?? 0F 57 C0 F2 0F 10 08"

	using LocalP = Vector3(*)(void*);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::BaseEntity::GetWorldVelocity);
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	Vector3 out;
	detail::g_uwd_caller->call<void>(&func_info, &out, this, nullptr);
	return out;
}

Vector3 BaseEntity::ClosestPoint(Vector3 point)
{
	if (!Memory::IsValidCheck(this))
		return Vector3();

	// the game's method has an obfuscated name: as Vlone does, clamp to the entity's own bounds box
	Transform* transform = GetTransform();
	if (!Memory::IsValidCheck(transform))
		return Vector3();

	const uintptr_t bounds = reinterpret_cast<uintptr_t>(this) + Offsets::Field::BaseEntity_bounds;
	const Vector3 offset = Memory::read<Vector3>(bounds);
	const Vector3 extents = Memory::read<Vector3>(bounds + 12);
	quat_t rotation = transform->GetRotation();
	const Vector3 center = transform->GetPosition() + rotation * offset;

	quat_t inverse = rotation.Inverse();
	Vector3 local = inverse * (point - center);
	local.x = local.x < -extents.x ? -extents.x : local.x > extents.x ? extents.x : local.x;
	local.y = local.y < -extents.y ? -extents.y : local.y > extents.y ? extents.y : local.y;
	local.z = local.z < -extents.z ? -extents.z : local.z > extents.z ? extents.z : local.z;
	return center + rotation * local;
}

float BaseEntity::Distance(Vector3 pos)
{
	if (!Memory::IsValidCheck(this))
		return 0.f;

	return (ClosestPoint(pos) - pos).UnityMagnitude();
	//"E8 ?? ?? ?? ?? 84 C0 75 2E 48 8B 4E 30"
	//ESPCanvas$$Update -> ShouldShow() : bool
}

void BaseEntity::ServerRPC(const char* name, Vector3 arg)
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void (*)(void*, UnityString* ,Vector3);
	LocalP ServerRPC_String_Bool = reinterpret_cast<LocalP>((m_game_assembly + Offsets::Field::ServerRPC_Vector3));
	if (!Memory::IsValidCheck(ServerRPC_String_Bool))
		return;

	static auto func_info = detail::g_uwd_caller->generate(ServerRPC_String_Bool);

	return detail::g_uwd_caller->call<void>(&func_info, this, UnityString::New(name), &arg);
}

void BaseEntity::ServerRPC(const char* str)
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void (*)(void*, UnityString*);
	LocalP ServerRPC_String_Bool = reinterpret_cast<LocalP>((m_game_assembly + Offsets::Field::ServerRPC_String));
	if (!Memory::IsValidCheck(ServerRPC_String_Bool))
		return;

	static auto func_info = detail::g_uwd_caller->generate(ServerRPC_String_Bool);

	return detail::g_uwd_caller->call<void>(&func_info, this, UnityString::New(str));
}

uintptr_t BaseEntity::FindTrigger(uint64_t TriggrClassHash)
{
	if (!Memory::IsValidCheck(this))
		return 0;

	uintptr_t triggers = this->get_triggers();
	if (!Memory::IsValidCheck(triggers))
		return 0;

	UnityList triggerList = UnityList(triggers);
	if (triggerList.GetAddress())
		return 0;

	for (int i = 0; i < triggerList.GetCount(); i++)
	{
		auto trigger = triggerList.Get(i);
		if (!Memory::IsValidCheck(trigger))
			continue;

		auto classname = reinterpret_cast<Component*>(trigger)->GetClassName_();
		auto hash = HASH_RUNTIME(classname);


		if (hash == TriggrClassHash)
			return (uintptr_t)trigger;
	}

	return 0;
}

void BaseEntity::SendSignalBroadcast(BaseEntitySignal signal, const char* str)
{
	if (!Memory::IsValidCheck(this))
		return;

	const auto send = reinterpret_cast<void(*)(void*, int, UnityString*, void*)>(m_game_assembly + Offsets::Field::BaseEntity_SendSignalBroadcast);
	send(this, static_cast<int>(signal), UnityString::New(str), nullptr);
}