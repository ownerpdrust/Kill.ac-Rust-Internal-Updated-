#include "pch.h"

UnityString* ConsoleSystem::Run(CSOption* option, const char* cmd, uintptr_t* args)
{
    //0x79c0e30S
    //0xE8,0xFF,0xFF,0xFF,0xFF,0xE9,0x54,0x01,0x00,0x00,0x48,0x8B,0x0D
    // backup:
    //0xE8,0xFF,0xFF,0xFF,0xFF,0x48,0x8B,0x13,0x48,0x8B,0xCB,0x48,0x8B,0x82,0x08,0x3A,0x00,0x00,0x48,0x8B,0x92,0x10,0x3A,0x00,0x00,0xFF,0xD0,0x48,0x85,0xC0
    //static uintptr_t ConbsoleSystemRun = g_resolver.ResolveFunction(_("BasePlayer"), _("InviteToTeam"), _(""), 1, { 0xE8,0xFF,0xFF,0xFF,0xFF,0x48,0x8B,0x13,0x48,0x8B,0xCB,0x48,0x8B,0x82,0xC8,0x39,0x00,0x00 });
    //i//f (!Memory::IsValidCheck(ConbsoleSystemRun))
        //return {};

    ILCallOffset(UnityString*, UnityString * (*)(CSOption*, UnityString*, uintptr_t*), Offsets::ConsoleSystem::Run, option, UnityString::New(cmd), args);
}

CSOption* ConsoleSystem::Client()
{
    auto option = new CSOption();

    return new CSOption
    {
        option->IsClient = true,
        option->ForwardtoServerOnMissing = true,
        option->PrintOutput = true
    };
}

Transform* Component::GetTransform()
{
	if (!Memory::IsValidCheck(this))
		return nullptr;


    using LocalP = uintptr_t(*)(UnityString*);

    static uintptr_t gettransform = 0x14566;
    if (gettransform == 0x14566)
        gettransform = il2cpp::FindMethod_2(_("Component"), _("get_transform"), _("UnityEngine"), 0);

    if (gettransform == 0)
        return nullptr;

    static LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(gettransform));
    if (!Memory::IsValidCheck(addr))
        return 0;

    static auto func_info = detail::g_uwd_caller->generate(addr);

    return detail::g_uwd_caller->call<Transform*>(&func_info, this);
	/*ILCall(Transform*, Transform * (*)(Component*), "Component", "get_transform", 0, "UnityEngine", this);*/
}

uintptr_t GetType__(UnityString* Type)
{
	using LocalP = uintptr_t(*)(UnityString*);
    static LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Type"), _("GetType"), _("System"), 1)));
	if (!Memory::IsValidCheck(addr))
		return 0;

	static auto func_info = detail::g_uwd_caller->generate(addr);

	return detail::g_uwd_caller->call<uintptr_t>(&func_info, Type);
	//ILCall(uintptr_t, "Type", "GetType", "System", "string", Type);
}

int Component::GetComponentCount()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	ILCall(int, int (*)(Object*), "Component", "GetComponentCount", 0, "UnityEngine", this);
}

Component* Component::GetComponent(uintptr_t object, const char* typeName)
{
	UnityString* TypeObjectString = (UnityString*)detail::new_string(typeName);

	if (!TypeObjectString)
	{
		return 0;
	}

	auto TypeObject = GetType__(TypeObjectString);

	if (!TypeObject)
	{
		return 0;
	}

	using LocalP = Component*(*)(uintptr_t, uintptr_t);
    static LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Component"), _("GetComponent"), _("UnityEngine"), 1)));
	if (!Memory::IsValidCheck(addr))
		return {};

	if (!Memory::IsValidCheck(addr))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(addr);

	return detail::g_uwd_caller->call<Component*>(&func_info, object, TypeObject);
	//ILCall(Component*, "Component", "GetComponent", "UnityEngine", "Type", object, TypeObject);
}

Array<uintptr_t>* Component::GetComponentsInChildren(uintptr_t type)
{
    // Unity 6 stripped the (Type) overload — surviving signature is
    // Component.GetComponentsInChildren(Type, bool includeInactive).
    using LocalP = Array<uintptr_t>* (*)(void*, uintptr_t, bool);
    static LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(
        il2cpp::FindMethod_2(_("Component"), _("GetComponentsInChildren"), _("UnityEngine"), 2)));
    if (!Memory::IsValidCheck(addr))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(addr);
    return detail::g_uwd_caller->call<Array<uintptr_t>*>(&func_info, this, type, true);
}

GameObject* Component::GetGameObject()
{
	ILCall(GameObject*, GameObject * (*)(Component*), "Component", "get_gameObject", 0, "UnityEngine", this);
}

uint64_t BaseEntity::GetClassNameHash() {
    if (!cachedHash) {
        cachedHash = HASH_RUNTIME(this->GetClassName_());
    }
    return cachedHash;
}

UnityString* UInt64::ToString()
{
    ILCall(UnityString*, UnityString * (*)(UInt64*), "UInt64", "ToString", 0, "System", this);
}

const char* Component::GetClassName_() 
{
	if (!Memory::IsValidCheck(this))
		return _("");

	const auto& oc = Memory::read<uintptr_t>(this);
	if (!Memory::IsValidCheck(oc))
		return { };

	//UnityString* ptr = Memory::read<UnityString*>(oc + 0x10);
	//if(!ptr)
	//	return _("");	

	//char buffer[256];
	//safe_memcpy(buffer, ptr->m_buffer, std::min((size_t)ptr->m_buffer, sizeof(buffer) - 1));

	////wchar_t buffer[256] = { 0 };
	////safe_memcpy(buffer, ptr->m_buffer, std::min(static_cast<size_t>(wcslen(ptr->m_buffer) + 1) * sizeof(wchar_t), sizeof(buffer)));

	////auto str = to_ansi(buffer);
	//return buffer;
	return Memory::read<const char*>(oc + 0x10);
}

Vector3 BoxCollider::get_center()
{
    using Fn = Vector3(*)(BoxCollider*);
    static Fn addr = reinterpret_cast<Fn>(
        Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BoxCollider"), _("get_center"), _("UnityEngine")))
        );
    if (!Memory::IsValidCheck(addr))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(addr);
    Vector3 data{};
    detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
    return data;
}

void BoxCollider::set_enabled(bool value)
{
    using Fn = void(*)(BoxCollider*, bool);
    static Fn addr = reinterpret_cast<Fn>(
        Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BoxCollider"), _("set_enabled"), _("UnityEngine")))
        );
    if (!Memory::IsValidCheck(addr))
        return;

    static auto func_info = detail::g_uwd_caller->generate(addr);
    detail::g_uwd_caller->call<void>(&func_info, this, value);
}

Vector3 BoxCollider::get_extents()
{
    using Fn = Vector3(*)(BoxCollider*);
    static Fn addr = reinterpret_cast<Fn>(
        Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BoxCollider"), _("get_extents"), _("UnityEngine")))
        );
    if (!Memory::IsValidCheck(addr))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(addr);
    Vector3 data{};
    detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
    return data;
}

Vector3 BoxCollider::get_size()
{
    using Fn = Vector3(*)(BoxCollider*);
    static Fn addr = reinterpret_cast<Fn>(
        Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BoxCollider"), _("get_size"), _("UnityEngine")))
        );
    if (!Memory::IsValidCheck(addr))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(addr);
    Vector3 data{};
    detail::g_uwd_caller->call<void>(&func_info, &data, this, nullptr);
    return data;
}

void BoxCollider::SetSize(Vector3 size)
{
    using Fn = void(*)(BoxCollider*, Vector3);
    static Fn addr = reinterpret_cast<Fn>(
        Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BoxCollider"), _("set_size"), _("UnityEngine")))
        );
    if (!Memory::IsValidCheck(addr))
        return;

    static auto func_info = detail::g_uwd_caller->generate(addr);
    detail::g_uwd_caller->call<void>(&func_info, this, &size);
}

void BoxCollider::SetCenter(Vector3 center)
{
    using Fn = void(*)(BoxCollider*, Vector3);
    static Fn addr = reinterpret_cast<Fn>(
        Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BoxCollider"), _("set_center"), _("UnityEngine")))
        );
    if (!Memory::IsValidCheck(addr))
        return;

    static auto func_info = detail::g_uwd_caller->generate(addr);
    detail::g_uwd_caller->call<void>(&func_info, this, &center);
}

void IgnoreLayerCollision(int LayerOne, int LayerTwo, bool bIgnore)
{
    static auto addr = (reinterpret_cast<void(*)(int, int, bool)>(detail::resolve_icall(_("UnityEngine.Physics::IgnoreLayerCollision"))));
    if (!Memory::IsValidCheck(addr))
        return;

    static auto func_info = detail::g_uwd_caller->generate(addr);
    return detail::g_uwd_caller->call<void>(&func_info, LayerOne, LayerTwo, bIgnore);
}


