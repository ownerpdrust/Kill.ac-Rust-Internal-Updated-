#include "pch.h"
#include <unordered_set>

CachedSDK* g_cached_sdk = nullptr;

void CachedSDK::SetupMethods()
{
    auto domain = detail::domain_get();
    uintptr_t size = 0;
    auto assemblies = detail::domain_get_assemblies(domain, &size);

    // Type mapping for quick lookup
    static const std::unordered_map<std::string, std::string> typeMap = {
        {_("Int32"), _("int")}, {_("Int64"), _("long")}, {_("Int16"), _("short")},
        {_("UInt32"), _("uint")}, {_("UInt64"), _("ulong")}, {_("UInt16"), _("ushort")},
        {_("Single"), _("float")}, {_("Double"), _("double")}, {_("Boolean"), _("bool")},
        {_("Char"), _("char")}, {_("String"), _("string")}, {_("Object"), _("object")},
        {_("Void"), _("void")}, {_("Type"), _("Type")}
    };

    const std::string systemPrefix = _("System.");

    static const std::unordered_set<std::string> allowedAssemblies = {
        _("Assembly-CSharp.dll"),
        _("System.Data.dll"),
        _("System.dll"),
        _("UnityEngine.CoreModule.dll"),
        _("Facepunch.UnityEngine.dll"),
        _("UnityEngine.UI.dll"),
        _("UnityEngine.IMGUIModule.dll"),
        _("UnityEngine.PhysicsModule.dll"),
        _("UnityEngine.UIModule.dll"),
        _("Facepunch.Input.dll"),
        _("Unity.Mathematics.dll"),
        _("Rust.UI.dll"),
        _("UnityEngine.InputModule.dll"),
        _("UnityEngine.dll"),
        _("Facepunch.System.dll"),
        _("UnityEngine.AssetBundleModule.dll")
    };

    for (uintptr_t i = 0; i < size; i++) {
        auto assemblyPtr = Memory::read<uint64_t>(reinterpret_cast<uint64_t>(assemblies) + (0x8 * i));
        auto image = Memory::read<detail::Il2CppImage*>(assemblyPtr);
        if (!image) continue;

        // Safely read image name
        auto rawName = detail::image_get_name((uintptr_t)image);
        char imagename_[256] = { 0 };
        safe_memcpy(imagename_, rawName, std::min(strlen(rawName) + 1, sizeof(imagename_)));

        if (allowedAssemblies.find(imagename_) == allowedAssemblies.end())
            continue;

        for (int c = 0; c < image->classcount(); c++) {
            detail::Il2CppClass* klass = image->get_class(c);
            if (!klass) continue;

            // Safely read class name
            auto rawNameClass = detail::class_get_name(reinterpret_cast<uintptr_t>(klass));
            char name_[128] = { 0 };
            safe_memcpy(name_, rawNameClass, std::min(strlen(rawNameClass) + 1, sizeof(name_)));

            // Safely read namespace
            auto rawNS = detail::class_get_namespace(reinterpret_cast<uintptr_t>(klass));
            char ns_[128] = { 0 };
            safe_memcpy(ns_, rawNS, std::min(strlen(rawNS) + 1, sizeof(ns_)));

            void* iter = nullptr;
            detail::Il2CppMethod* mthd;

            while (mthd = klass->methods(&iter)) {
                if (!mthd) continue;

                // Safely read method name
                auto rawMethodName = mthd->name();
                char methodName_[128] = { 0 };
                safe_memcpy(methodName_, rawMethodName, std::min(strlen(rawMethodName) + 1, sizeof(methodName_)));

                std::string Formation;
                Formation.reserve(128);
                if (ns_ && *ns_) Formation += ns_, Formation += '.';
                Formation += name_;
                Formation += _("::");
                Formation += methodName_;
                Formation += _("(");

                int paramCount = mthd->paramCount();
                for (int p = 0; p < paramCount; ++p) {
                    auto param = mthd->getParam(p);
                    if (!param) continue;

                    // Safely read parameter name
                    auto rawParamName = param->name();
                    char paramName_[128] = { 0 };
                    safe_memcpy(paramName_, rawParamName, std::min(strlen(rawParamName) + 1, sizeof(paramName_)));

                    std::string paramNameStr = paramName_;
                    if (paramNameStr.find(systemPrefix) == 0)
                        paramNameStr = paramNameStr.substr(systemPrefix.size());

                    auto it = typeMap.find(paramNameStr);
                    if (it != typeMap.end()) paramNameStr = it->second;

                    Formation += paramNameStr;
                    if (p < paramCount - 1) Formation += _(",");

                }
                Formation += _(")");

                uint64_t hash = HASH_RUNTIME(Formation.c_str());
                cachedFunctions.emplace(hash, reinterpret_cast<uintptr_t>(mthd));
            }
        }
    }
}

void CachedSDK::Init()
{
	if (!m_game_assembly)
		return;

	SetupMethods();
}