#include "pch.h"
namespace detail
{
 //   uintptr_t resolve_export(const char* name)
 //   {
 //       auto hGame = (ULONG64)Memory::ModuleBase(_("GameAssembly.dll"));
 //       if (!hGame) return 0;
 //       return static_cast<uintptr_t>(Memory::GetExport(hGame, name));
 //   }

 //   void init()
 //   {
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_domain_get"))] = resolve_export(_("il2cpp_domain_get"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_domain_get_assemblies"))] = resolve_export(_("il2cpp_domain_get_assemblies"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_assembly_get_image"))] = resolve_export(_("il2cpp_assembly_get_image"));

 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_from_name"))] = resolve_export(_("il2cpp_class_from_name"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_methods"))] = resolve_export(_("il2cpp_class_get_methods"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_fields"))] = resolve_export(_("il2cpp_class_get_fields"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_nested_types"))] = resolve_export(_("il2cpp_class_get_nested_types"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_parent"))] = resolve_export(_("il2cpp_class_get_parent"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_name"))] = resolve_export(_("il2cpp_class_get_name"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_namespace"))] = resolve_export(_("il2cpp_class_get_namespace"));

 //       cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_name"))] = resolve_export(_("il2cpp_method_get_name"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_param_count"))] = resolve_export(_("il2cpp_method_get_param_count"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_param"))] = resolve_export(_("il2cpp_method_get_param"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_return_type"))] = resolve_export(_("il2cpp_method_get_return_type"));

 //       cachedMethods[HASH_RUNTIME(_("il2cpp_field_get_name"))] = resolve_export(_("il2cpp_field_get_name"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_field_get_offset"))] = resolve_export(_("il2cpp_field_get_offset"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_field_get_type"))] = resolve_export(_("il2cpp_field_get_type"));

 //       cachedMethods[HASH_RUNTIME(_("il2cpp_type_get_name"))] = resolve_export(_("il2cpp_type_get_name"));

 //       // Optional runtime helpers
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_object_new"))] = resolve_export(_("il2cpp_object_new"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_string_new"))] = resolve_export(_("il2cpp_string_new"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_runtime_invoke"))] = resolve_export(_("il2cpp_runtime_invoke"));

 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_method_from_name"))] = resolve_export(_("il2cpp_class_get_method_from_name"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_image_get_class"))] = resolve_export(_("il2cpp_image_get_class"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_image_get_class_count"))] = resolve_export(_("il2cpp_image_get_class_count"));
 //   
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_type"))] = resolve_export(_("il2cpp_class_get_type"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_type_get_object"))] = resolve_export(_("il2cpp_type_get_object"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_resolve_icall"))] = resolve_export(_("il2cpp_resolve_icall"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_string_new"))] = resolve_export(_("il2cpp_string_new"));
	//	cachedMethods[HASH_RUNTIME(_("il2cpp_object_new"))] = resolve_export(_("il2cpp_object_new"));  
	//	cachedMethods[HASH_RUNTIME(_("il2cpp_array_new"))] = resolve_export(_("il2cpp_array_new"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_field_from_name"))] = resolve_export(_("il2cpp_class_get_field_from_name"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_field_static_get_value"))] = resolve_export(_("il2cpp_field_static_get_value"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_param_name"))] = resolve_export(_("il2cpp_method_get_param_name"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_image_get_name"))] = resolve_export(_("il2cpp_image_get_name"));
 //       cachedMethods[HASH_RUNTIME(_("il2cpp_class_from_type"))] = resolve_export(_("il2cpp_class_from_type"));

 //      // cachedMethods[HASH_RUNTIME(_("il2cpp_method_init"))] = (uintptr_t)Memory::IDAScan(Memory::ModuleBase(_("GameAssembly.dll")), _("40 57 48 83 EC 20 45 33 C0 48 8B F9 41 8B"));


 //   }

 //   il2cppArray<unsigned char>* __fastcall new_array(uintptr_t a1, size_t a2) {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto functionPointer = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_array_new"))]);
 //       if (!functionPointer)
 //           return 0;
 //       static auto info = detail::g_uwd_caller->generate(functionPointer);
 //       return detail::g_uwd_caller->call<il2cppArray<unsigned char>*>(&info, a1, a2);
 //   }

 //   uintptr_t object_new(uintptr_t klass)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto functionPointer = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_object_new"))]);
 //       if (!functionPointer)
 //           return 0;
 //       static auto info = detail::g_uwd_caller->generate(functionPointer);
 //       return detail::g_uwd_caller->call<uintptr_t>(&info, klass);
	//}

 //   uintptr_t new_string(const char* str)
 //   {
 //       using fn_t = uintptr_t(*)(const char*);
 //       static auto functionPointer = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_string_new"))]);

 //       if (!functionPointer)
 //           return 0;

 //       static auto info = detail::g_uwd_caller->generate(functionPointer);
 //       return detail::g_uwd_caller->call<uintptr_t>(&info, str);
 //   }

 //   uintptr_t resolve_icall(const char* name)
 //   {
 //       using fn_t = uintptr_t(*)(const char*);
 //       static auto functionPointer = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_resolve_icall"))]);

 //       if (!functionPointer)
 //           return 0;

 //       static auto info = detail::g_uwd_caller->generate(functionPointer);
 //       return detail::g_uwd_caller->call<uintptr_t>(&info, name);
 //   }
 //   uintptr_t class_get_type(uintptr_t klass)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_type"))]);
 //       if (!fn) return 0;

 //       static auto info = detail::g_uwd_caller->generate(fn);
 //       return detail::g_uwd_caller->call<uintptr_t>(&info, klass);
 //   }

 //   uintptr_t type_get_object(uintptr_t type)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_type_get_object"))]);
 //       if (!fn) return 0;

 //       static auto info = detail::g_uwd_caller->generate(fn);
 //       return detail::g_uwd_caller->call<uintptr_t>(&info, type);
 //   }

 //   uintptr_t image_get_class(uint64_t domain, uint64_t idx)
 //   {
 //       using fn_t = uintptr_t(*)(uint64_t, uint64_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_image_get_class"))]);
 //       if (!fn) return 0;

 //       static auto info = detail::g_uwd_caller->generate(fn);
 //       return detail::g_uwd_caller->call<uintptr_t>(&info, domain, idx);
 //   }
 //   const char* image_get_name(uintptr_t imagePtr) {
 //       using fn_t = const char* (*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_image_get_name"))]);
 //       if (!fn) return nullptr;

 //       static auto info = detail::g_uwd_caller->generate(fn);
 //       return detail::g_uwd_caller->call<const char*>(&info, imagePtr);
 //   }
 //   // image_get_class_count
 //   uint64_t image_get_class_count(uintptr_t domain)
 //   {
 //       using fn_t = uint64_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_image_get_class_count"))]);
 //       if (!fn) return 0;

 //       static auto info = detail::g_uwd_caller->generate(fn);
 //       return detail::g_uwd_caller->call<uint64_t>(&info, domain);
 //   }


 //   uintptr_t class_get_method_from_name(uintptr_t klass, const char* name, int argsCount)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t, const char*, int);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_method_from_name"))]);
 //       if (!fn) return 0;

 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, klass, name, argsCount);
 //   }
 //   // ==============================
 //   // Domain / Assemblies
 //   // ==============================
 //   uintptr_t domain_get()
 //   {
 //       using fn_t = uintptr_t(*)();
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_domain_get"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info);
 //   }

 //   uintptr_t* domain_get_assemblies(uintptr_t domain, uintptr_t* size)
 //   {
 //       using fn_t = uintptr_t * (*)(uintptr_t, uintptr_t*);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_domain_get_assemblies"))]);
 //       if (!fn) return nullptr;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t*>(&info, domain, size);
 //   }

 //   uintptr_t assembly_get_image(uintptr_t assembly)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_assembly_get_image"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, assembly);
 //   }

 //   uintptr_t class_from_type(uintptr_t method)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_from_type"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, method);
 //   }
 ////   uintptr_t il2cpp_method_init(uintptr_t method)
 ////   {
 ////       /*using fn_t = uintptr_t(*)(uintptr_t);
 ////       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_method_init"))]);
 ////       if (!fn) return 0;
 ////       static auto info = g_uwd_caller->generate(fn);
 ////       return g_uwd_caller->call<uintptr_t>(&info, method);*/
	////}

 //   // ==============================
 //   // Classes
 //   // ==============================
 //   uintptr_t class_from_name(uintptr_t image, const char* namespaze, const char* name)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t, const char*, const char*);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_from_name"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, image, namespaze, name);
 //   }

 //   uintptr_t class_get_methods(uintptr_t klass, uintptr_t* iter)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t, uintptr_t*);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_methods"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, klass, iter);
 //   }

 //   uintptr_t class_get_fields(uintptr_t klass, uintptr_t* iter)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t, uintptr_t*);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_fields"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, klass, iter);
 //   }

 //   uintptr_t class_get_nested_types(uintptr_t klass, uintptr_t* iter)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t, uintptr_t*);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_nested_types"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, klass, iter);
 //   }

 //   uintptr_t class_get_parent(uintptr_t klass)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_parent"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, klass);
 //   }

 //   const char* class_get_name(uintptr_t klass)
 //   {
 //       using fn_t = const char* (*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_name"))]);
 //       if (!fn) return nullptr;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<const char*>(&info, klass);
 //   }

 //   uintptr_t class_get_field_from_name(uintptr_t klass, const char* name)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t, const char*);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_field_from_name"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, klass, name);
 //   }

 //   const char* class_get_namespace(uintptr_t klass)
 //   {
 //       using fn_t = const char* (*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_class_get_namespace"))]);
 //       if (!fn) return nullptr;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<const char*>(&info, klass);
 //   }

 //   // ==============================
 //   // Methods
 //   // ==============================
 //   const char* method_get_name(uintptr_t method)
 //   {
 //       using fn_t = const char* (*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_name"))]);
 //       if (!fn) return nullptr;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<const char*>(&info, method);
 //   }
 //   const char* method_get_param_name(uintptr_t method, int a1) {
 //       using fn_t = const char* (*)(uintptr_t, int);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_param_name"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call< const char*>(&info, method, a1);
 //   }
 //   uintptr_t method_get_param_count(uintptr_t method)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_param_count"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, method);
 //   }

 //   uintptr_t method_get_param(uintptr_t method, int index)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t, int);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_param"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, method, index);
 //   }

 //   uintptr_t method_get_return_type(uintptr_t method)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_method_get_return_type"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, method);
 //   }

 //   // ==============================
 //   // Fields
 //   // ==============================
 //   const char* field_get_name(uintptr_t field)
 //   {
 //       using fn_t = const char* (*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_field_get_name"))]);
 //       if (!fn) return nullptr;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<const char*>(&info, field);
 //   }

 //   uintptr_t field_static_get_value(uintptr_t field, uintptr_t* value)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t, uintptr_t*);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_field_static_get_value"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, field, value);
 //   }

 //   uintptr_t field_get_offset(uintptr_t field)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_field_get_offset"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, field);
 //   }

 //   uintptr_t field_get_type(uintptr_t field)
 //   {
 //       using fn_t = uintptr_t(*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_field_get_type"))]);
 //       if (!fn) return 0;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<uintptr_t>(&info, field);
 //   }

 //   // ==============================
 //   // Types
 //   // ==============================
 //   const char* type_get_name(uintptr_t type)
 //   {
 //       using fn_t = const char* (*)(uintptr_t);
 //       static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_type_get_name"))]);
 //       if (!fn) return nullptr;
 //       static auto info = g_uwd_caller->generate(fn);
 //       return g_uwd_caller->call<const char*>(&info, type);
 //   }
}

//uintptr_t detail::domain_get()
//{
//    using domain_get_fn = uintptr_t(*)();
//    auto functionPointer = reinterpret_cast<domain_get_fn>(cachedMethods[HASH_RUNTIME("il2cpp_domain_get")]);
//    if (!functionPointer)
//        return 0;
//
//    // generate call info once
//    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
//
//    // spoofed call
//    return detail::g_uwd_caller->call<uintptr_t>(&func_info);
//}
//
//uintptr_t* detail::domain_get_assemblies(uintptr_t domain, uintptr_t* size)
//{
//    using domain_get_fn = uintptr_t*(*)(uintptr_t, uintptr_t*);
//    auto functionPointer = reinterpret_cast<domain_get_fn>(cachedMethods[HASH_RUNTIME("il2cpp_domain_get_assemblies")]);
//    if (!functionPointer)
//        return 0;
//    // generate call info once
//    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
//
//    // spoofed call
//    return detail::g_uwd_caller->call<uintptr_t*>(&func_info, domain, size);
//}
//
//uintptr_t detail::assembly_get_image(uintptr_t assembly)
//{
//    using domain_get_fn = uintptr_t (*)(uintptr_t);
//    auto functionPointer = reinterpret_cast<domain_get_fn>(cachedMethods[HASH_RUNTIME("il2cpp_assembly_get_image")]);
//    if (!functionPointer)
//        return 0;
//    // generate call info once
//    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
//
//    // spoofed call
//    return detail::g_uwd_caller->call<uintptr_t>(&func_info, assembly);
//}
//
//uintptr_t detail::class_from_name(uintptr_t image, const char* namespaze, const char* name)
//{
//    using domain_get_fn = uintptr_t(*)(uintptr_t, const char*, const char*);
//    auto functionPointer = reinterpret_cast<domain_get_fn>(cachedMethods[HASH_RUNTIME("il2cpp_class_from_name")]);
//    if (!functionPointer)
//        return 0;
//    // generate call info once
//    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
//
//    // spoofed call
//    return detail::g_uwd_caller->call<uintptr_t>(&func_info, image, namespaze, name);
//}
//
//void detail::init()
//{
//    cachedMethods[HASH_RUNTIME("il2cpp_domain_get")] = Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")),_("il2cpp_domain_get"));
//	cachedMethods[HASH_RUNTIME("il2cpp_domain_get_assemblies")] = Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_domain_get_assemblies"));
//    cachedMethods[HASH_RUNTIME("il2cpp_assembly_get_image")] = Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_assembly_get_image"));
//    cachedMethods[HASH_RUNTIME("il2cpp_class_from_name")] = Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_from_name"));
//
//   // auto domain = detail::call_domain_get();
//   // Log("\n domain - 0x%X", domain);
//}
//
DWORD64 il2cpp::FindClass(const char* name, const char* name_space) {

	DWORD64 domain = detail::domain_get();
	DWORD64 nrofassemblies = 0;
	uintptr_t* assemblies;
	assemblies = detail::domain_get_assemblies(domain, &nrofassemblies);
	for (int i = 0; i < nrofassemblies; i++) {
		DWORD64 img = detail::assembly_get_image(assemblies[i]);
		if (!img)
			continue;

		uintptr_t kl = detail::class_from_name(img, name_space, name);
		if (!kl) continue;

		return kl;
	}
	return 0;
}

uint64_t il2cpp::il2cpp_method_1(uint64_t kl, uint64_t fn)
{
    if (!kl)
        return 0;

    uint64_t iter = 0;
    uint64_t f;

    while (f = detail::class_get_methods(kl, &iter)) {

        uint64_t search = Memory::read<uint64_t>((uint64_t)f);

        if (search)
        {
            if (search == fn)
                return f;
        }
    }
}

uintptr_t il2cpp::FindTypeObject(const char* class_name, const char* namespace_name)
{
    uintptr_t assemblyClass = FindClass(class_name, namespace_name);

    return detail::type_get_object(detail::class_get_type(assemblyClass));
}

DWORD64 il2cpp::FindMethod(const char* kl, const char* name, int argument_number, const char* arg_name, const char* name_space, int selected_argument) {
    static std::unordered_map<std::string, DWORD64> method_cache;

    // Build a unique key for caching
    std::string key = std::string(name_space ? name_space : _("")) + _("::") +
        std::string(kl ? kl : _("")) + _("::") +
        std::string(name ? name : _("")) + _("::") +
        std::to_string(argument_number) + _("::") +
        (arg_name ? arg_name : _("-")) + _("::") +
        std::to_string(selected_argument);

    // Check cache first
    auto it = method_cache.find(key);
    if (it != method_cache.end()) {
        return it->second;
    }

    DWORD64 iter = 0;
    auto klass = FindClass(kl, name_space);
    if (klass == 0) {
        MethodNotFound(name_space, kl, name, "class not found");
        return 0;
    }

    if (Memory::IsValidCheck((void*)klass)) {
        while (DWORD64 f = detail::class_get_methods((uintptr_t)klass, &iter)) {
            if (!Memory::IsValidCheck((void*)f))
                continue;

            auto rawName = detail::method_get_name(f);
            if (!Memory::IsValidCheck((void*)rawName))
                continue;

            char methodName[128] = { 0 };
            safe_memcpy(methodName, rawName, std::min(strlen(rawName) + 1, sizeof(methodName)));

            if (m_strcmp(methodName, name)) {
                if (selected_argument >= 0 && arg_name) {
                    int method_count = detail::method_get_param_count(f);
                    if (selected_argument > method_count || (argument_number >= 0 && method_count != argument_number))
                        continue;

                    char argNameBuf[128] = { 0 };
                    if (method_count > 0) {
                        auto rawArgName = detail::method_get_param_name(f, selected_argument - 1);
                        if (Memory::IsValidCheck((void*)rawArgName))
                            safe_memcpy(argNameBuf, rawArgName, std::min(strlen(rawArgName) + 1, sizeof(argNameBuf)));
                        else
                            strcpy(argNameBuf,_("-"));
                    }
                    else {
                        strcpy(argNameBuf, _("-"));
                    }

                    if (!m_strcmp(argNameBuf, arg_name))
                        continue;
                }

                // Store in cache before returning
                method_cache[key] = f;
                return f;
            }
        }
    }
    MethodNotFound(name_space, kl, name, "no such method");
    return 0;
}
//
//void il2cpp::InitializeMethodInfo(void* ptr)
//{
//    using fn_t = uintptr_t(*)(uintptr_t, const char*, const char*);
//    static auto fn = reinterpret_cast<fn_t>(cachedMethods[HASH_RUNTIME(_("il2cpp_method_init"))]);
//    if (!fn) return 0;
//    static auto info = g_uwd_caller->generate(fn);
//    g_uwd_caller->call<void>(&info, ptr); 
//    
//    //static auto methodInfoInitAdr =
//    //    Forza::IDAScan((void*)G::baseGameAssemlby,
//    //        _("E8 ?? ?? ?? ?? 48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? C6 05 ?? ?? ?? ?? ?? 4C 8B 0D ?? ?? ?? ?? "
//    //            "4C 8B C3 48 8B 15 ?? ?? ?? ?? 48 8B CF 48 8B 5C 24 30 48 83 C4 20 5F E9"));
//
//    //static auto methodIniter = reinterpret_cast<decltype(&MethodInfoInitStub)>(mem::ResolveCall(methodInfoInitAdr));
//    //methodIniter(ptr);
//}

uintptr_t il2cpp::offset(const char* kl, const char* name, const char* name_space, bool get_offset, bool backingfield) {

    uintptr_t assemblyClass = FindClass(kl, name_space);


    if (get_offset)
    {
        const auto field = assemblyClass ? detail::class_get_field_from_name(assemblyClass, name) : 0;
        if (!field)
        {
            MethodNotFound(name_space, kl, name, "no such field");
            return 0;
        }
        return detail::field_get_offset(field);
    }
    else
    {
        uintptr_t fieldValue = 0;

        detail::field_static_get_value(detail::class_get_field_from_name(assemblyClass, name), &fieldValue);

        return fieldValue;
    }
}

DWORD64 il2cpp::FindMethod2(
    const char* kl,
    const char* name,
    int argument_number,
    const char* arg_name,
    const char* arg2_name,
    const char* arg3_name,
    const char* name_space,
    int selected_argument
) {
    static std::unordered_map<std::string, DWORD64> cache;

    std::string key = std::string(name_space ? name_space : _("-")) + _("::") +
        std::string(kl ? kl : _("-")) + _("::") +
        std::string(name ? name : _("-")) + _("::") +
        std::to_string(argument_number) + _("::") +
        (arg_name ? arg_name : _("-")) + _("::") +
        (arg2_name ? arg2_name : _("-")) + _("::") +
        (arg3_name ? arg3_name : _("-")) + _("::") +
        std::to_string(selected_argument);

    auto it = cache.find(key);
    if (it != cache.end())
        return it->second;

    DWORD64 iter = 0;
    auto klass = FindClass(kl, name_space);
    if (!Memory::IsValidCheck((void*)klass)) {
        MethodNotFound(name_space, kl, name, "class not found");
        return 0;
    }

    while (DWORD64 f = detail::class_get_methods(klass, &iter)) {
        if (!Memory::IsValidCheck((void*)f))
            continue;

        auto rawName = detail::method_get_name(f);
        if (!Memory::IsValidCheck((void*)rawName))
            continue;

        char st[128] = { 0 };
        safe_memcpy(st, rawName, std::min(strlen(rawName) + 1, sizeof(st)));

        if (!m_strcmp(st, (char*)name))
            continue;

        int method_count = detail::method_get_param_count(f);
        if (argument_number >= 0 && method_count != argument_number)
            continue;

        if (selected_argument >= 0 && arg_name) {
            if (selected_argument > method_count)
                continue;

            const char* argname = detail::method_get_param_name(f, selected_argument - 1);
            auto argtype = detail::method_get_param(f, selected_argument - 1);
            auto argklass = detail::class_from_type(argtype);
            auto classname = detail::class_get_name(argklass);

            char st2[128] = { 0 };
            if (classname)
                safe_memcpy(st2, classname, std::min(strlen(classname) + 1, sizeof(st2)));

            const char* argtypename = argklass ? st2 : nullptr;

            if (!argname || (!m_strcmp(argname, arg_name) && (!argtypename || !m_strcmp(argtypename, arg_name))))
                continue;
        }

        if (arg2_name) {
            if (method_count < 2)
                continue;

            auto arg2type = detail::method_get_param(f, 1);
            auto arg2klass = detail::class_from_type(arg2type);
            auto classname = detail::class_get_name(arg2klass);

            char st2[128] = { 0 };
            if (classname)
                safe_memcpy(st2, classname, std::min(strlen(classname) + 1, sizeof(st2)));

            const char* arg2typename = arg2klass ? st2 : nullptr;

            if (!arg2typename || !m_strcmp(arg2typename, arg2_name))
                continue;
        }

        if (arg3_name) {
            if (method_count < 3)
                continue;

            auto arg3type = detail::method_get_param(f, 2);
            auto arg3klass = detail::class_from_type(arg3type);
            auto classname = detail::class_get_name(arg3klass);

            char st2[128] = { 0 };
            if (classname)
                safe_memcpy(st2, classname, std::min(strlen(classname) + 1, sizeof(st2)));

            const char* arg3typename = arg3klass ? st2 : nullptr;

            if (!arg3typename || !m_strcmp(arg3typename, arg3_name))
                continue;
        }

        cache[key] = f;
        return f;
    }

    MethodNotFound(name_space, kl, name, "no such method");
    return 0;
}

uintptr_t il2cpp::FindMethod_2(const char* class_name, const char* method_name, const char* namespace_name, int argument_number, int skip_number)
{
    static std::unordered_map<std::string, uintptr_t> cache;

    std::string key = std::string(namespace_name ? namespace_name : _("-")) + _("::") +
        std::string(class_name ? class_name : _("-")) + _("::") +
        std::string(method_name ? method_name : _("-")) + _("::") +
        std::to_string(argument_number) + _("::") +
        std::to_string(skip_number);

    auto it = cache.find(key);
    if (it != cache.end())
        return it->second;

    uintptr_t assemblyClass = FindClass(class_name, namespace_name);
    if (!assemblyClass) {
        MethodNotFound(namespace_name, class_name, method_name, "class not found");
        return 0;
    }

    if (skip_number == 0) {
        auto result = detail::class_get_method_from_name(assemblyClass, method_name, argument_number);
        if (!result)
            MethodNotFound(namespace_name, class_name, method_name, "no such method");
        cache[key] = result;
        return result;
    }
    else {
        int skipped = 0;
        uintptr_t methodIterator = 0;

        while (auto currentMethod = detail::class_get_methods(assemblyClass, &methodIterator)) {
            if (!Memory::IsValidCheck((void*)currentMethod))
                continue;

            auto rawNamePtr = Memory::read<const char*>((uint64_t)currentMethod + 0x18);
            if (!rawNamePtr || !Memory::IsValidCheck((void*)rawNamePtr))
                continue;

            char methodNameBuf[128] = { 0 };
            safe_memcpy(methodNameBuf, rawNamePtr, std::min(strlen(rawNamePtr) + 1, sizeof(methodNameBuf)));

            if (strcmp(methodNameBuf, method_name) == 0) {
                if (argument_number > -1) {
                    int method_count = detail::method_get_param_count(currentMethod);
                    if (method_count >= 0 && method_count != argument_number)
                        continue;
                }

                if (skipped < skip_number) {
                    skipped++;
                    continue;
                }

                cache[key] = currentMethod;
                return currentMethod;
            }
        }
    }

    MethodNotFound(namespace_name, class_name, method_name, "no such method");
    return 0;
}