#include "pch.h"

bool Object::IsNativeObjectAlive(Object* _object)
{
    if (!Memory::IsValidCheck(_object))
        return false;

    using FunctionPointer = int (*)(uintptr_t);

    static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("Object"), _("IsNativeObjectAlive"), 1, _(""), _("UnityEngine"), -1)));

    static auto func_info = detail::g_uwd_caller->generate(functionPointer);

    auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, _object);

    unsigned char result = (unsigned char)(aaaaa & 0xFF);

    return result;
}

Object* Object::FindObjectOfType(uintptr_t type)
{
    ILCall(Object*, Object * (*)(uintptr_t*), "Object", "FindObjectOfType", 1, "UnityEngine", type);
}

uint64_t Object::GetObjectNameHash()
{
    if (!Memory::IsValidCheck(this))
        return 0;

    UnityString* Name = this->get_name();
    if (!Memory::IsValidCheck(Name))
        return 0;

    wchar_t buffer[256] = { 0 };
    safe_memcpy(buffer, Name->m_buffer, std::min(static_cast<size_t>(wcslen(Name->m_buffer) + 1) * sizeof(wchar_t), sizeof(buffer)));

    auto str = to_ansi(buffer);
    
    uint64_t hash = HASH_RUNTIME(str);
    return hash;
}


void Object::DontDestroyOnLoad()
{
    if (!Memory::IsValidCheck(this))
        return;
    ILCall(void, void(*)(Object*), "Object", "DontDestroyOnLoad", 1, "UnityEngine", this);
}

// a level load unloads whatever nothing is wearing, and the pointers we hold do not count
void Object::Keep()
{
    if (!Memory::IsValidCheck(this))
        return;

    using NewHandle = void*(__fastcall*)(Object*, bool);
    static const auto hold = reinterpret_cast<NewHandle>(GetProcAddress(GetModuleHandleA("GameAssembly.dll"), "il2cpp_gchandle_new"));
    hold(this, false);
    ILCall(void, void(*)(Object*, int), "Object", "set_hideFlags", 1, "UnityEngine", this, 32); // DontUnloadUnusedAsset
}

UnityString* Object::get_name()
{
    if (!Memory::IsValidCheck(this))
        return nullptr;

    ILCall(UnityString*, UnityString * (*)(Object*), "Object", "get_name", 0, "UnityEngine", this);
}

Object* Object::Instantiate(Object* obj)
{
    // by parameter type: a match on the name alone lands on another overload of Instantiate
    using FunctionPointer = Object * (*)(Object*);
    static const auto instantiate = Unity6::ResolveNamed<FunctionPointer>(_("Object"), _("UnityEngine"), _("Instantiate"), { _("Object") });
    if (!instantiate)
        return nullptr;
    static auto func_info = detail::g_uwd_caller->generate(instantiate);
    return detail::g_uwd_caller->call<Object*>(&func_info, obj);
}

void Object::DestroyImmediate(Object* obj)
{
    //ILCallOffset(void, void(*)(Object*), 0xA1CB170, obj);
}

GameObject* GameObject::Find(UnityString* str) 
{
    using FunctionPointer = GameObject * (*)(UnityString*);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("GameObject"), _("Find"), 1, _("name"), _("UnityEngine"))));

    // Generate function information using the function pointer.
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);

    // Call the function through the generated function information.
    return detail::g_uwd_caller->call<GameObject*>(&func_info, str);
}

Component* GameObject::AddComponentWithType(const char* name, const char* name_space)
{
    using FunctionPointer = Component * (*)(uintptr_t);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("GameObject"), _("Internal_AddComponentWithType"), 1, _("componentType"), _("UnityEngine"))));

    // Generate function information using the function pointer.
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);

    // Call the function through the generated function information.
    return detail::g_uwd_caller->call<Component*>(&func_info, this, il2cpp::FindTypeObject(name, name_space));
}

Transform* GameObject::GetGameObjectTransform()
{
    using FunctionPointer = Transform * (*)(void*);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("GameObject"), _("get_transform"), 0, _(""), _("UnityEngine"))));

    // Generate function information using the function pointer.
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);

    // Call the function through the generated function information.
    return detail::g_uwd_caller->call<Transform*>(&func_info, this);
}

Component* GameObject::GetGameObjectComponent2(uintptr_t object, const char* typeName, const char* namespacez)
{
    if (!Memory::IsValidCheck(object))
        return nullptr;

    auto TypeObject = FromClass(typeName, namespacez);

    if (!TypeObject)
    {
        return 0;
    }

    using FunctionPointer = Component * (*)(uintptr_t, uintptr_t);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod_2(_("GameObject"), _("GetComponent"), _("UnityEngine"), 1)));

    static auto func_info = detail::g_uwd_caller->generate(functionPointer);

    return detail::g_uwd_caller->call<Component*>(&func_info, object, TypeObject);
   // ILCall(Component*, Component * (*)(uintptr_t, uintptr_t), "GameObject", "GetComponent", "UnityEngine", 1, object, TypeObject);

    //using FunctionPointer = Component * (*)(uintptr_t, uintptr_t);
    //static auto functionPointer = reinterpret_cast<FunctionPointer>(*reinterpret_cast<DWORD64*>(Il2Cpp::FindMethod_2(_("GameObject"), _("GetComponent"), _("UnityEngine"), 1)));

    //static auto func_info = detail::g_uwd_caller->generate(functionPointer);

    //return detail::g_uwd_caller->call<Component*>(&func_info, object, TypeObject);
}