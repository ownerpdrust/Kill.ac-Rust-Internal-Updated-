#pragma once

// debugging console. the DLL starts at DllMain so the C runtime is never set up, which rules out printf itself
inline HANDLE g_console = nullptr;

template <typename... Args>
inline void ConsolePrint(const char* format, Args... args)
{
	char line[1024];
	const int length = wsprintfA(line, format, args...);
	DWORD written = 0;
	WriteConsoleA(g_console, line, static_cast<DWORD>(length), &written, nullptr);
}

// each missing name is printed once: lookups that fail run again every frame
inline void MethodNotFound(const char* ns, const char* klass, const char* method, const char* why)
{
	static std::unordered_set<std::string> reported;
	ns = ns ? ns : "";
	klass = klass ? klass : "";
	method = method ? method : "";
	if (reported.insert(std::string(ns) + "." + klass + "::" + method).second)
		ConsolePrint("method not found: %s.%s::%s (%s)\n", ns, klass, method, why);
}

// what a call returns when its target could not be resolved
namespace il2cpp_detail {
	template <typename T> struct zero_default { static T get() { return T{}; } };
	template <>            struct zero_default<void> { static void get() {} };
}

namespace detail
{
	inline uwd_engine::uwd_builder* g_uwd_caller;
	inline uwd_engine::uwd_builder* g_uwd_caller_unity;

	inline std::unordered_map<uint64_t, uintptr_t> cachedMethods;

	void init();

	static uintptr_t domain_get()
	{
		using FunctionPointer = uintptr_t(*)();
		auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_domain_get")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t (*)();
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_domain_get)));

		//// Generate function information using the function pointer.
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		// Call the function through the generated function information.
		return detail::g_uwd_caller->call<uintptr_t>(&func_info);
		/*return safe.call32< uintptr_t>(LI_IL2CPP(il2cpp_domain_get));*/
	}

	static const char* image_get_name(uintptr_t imagePtr) {
		using FunctionPointer = const char* (*)(uintptr_t);
		auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_image_get_name")));
		if (!functionPointer) return nullptr;

		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		return detail::g_uwd_caller->call<const char*>(&func_info, imagePtr);
	}

	using il2cpp_class_get_methods = uintptr_t(*)(uintptr_t, uintptr_t*);

	static uintptr_t class_get_methods(uintptr_t klass, uintptr_t* methods)
	{
		using FunctionPointer = uintptr_t(*)(uintptr_t, uintptr_t*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_get_methods")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);


		//using FunctionPointer = uintptr_t(*)(uintptr_t, uintptr_t*);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_get_methods)));

		//// Generate function information using the function pointer.
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		// Call the function through the generated function information.
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, klass, methods);

		/*return safe.call32< uintptr_t>(LI_IL2CPP(il2cpp_class_get_methods), klass, methods);*/
	}

	using il2cpp_method_get_param_name = const char* (*)(uintptr_t, int);

	static const char* method_get_param_name(uintptr_t method, int a1)
	{
		using FunctionPointer = const char* (*)(uintptr_t, int);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_method_get_param_name")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);


		//using FunctionPointer = const char* (*)(uintptr_t, int);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_method_get_param_name)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<const char*>(&func_info, method, a1);
	}

	using il2cpp_method_get_param_count = int (*)(uintptr_t);

	static int method_get_param_count(uintptr_t method)
	{
		using FunctionPointer = int (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_method_get_param_count")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*	using FunctionPointer = int (*)(uintptr_t);
			static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_method_get_param_count)));
			static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<int>(&func_info, method);
	}

	using il2cpp_method_get_return_type = uintptr_t(*)(uintptr_t);

	static uintptr_t method_get_return_type(uintptr_t method)
	{
		using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_method_get_return_type")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_method_get_return_type)));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, method);
	}


	using il2cpp_class_from_type = uintptr_t(*)(uintptr_t);

	static uintptr_t class_from_type(uintptr_t method)
	{
		using FunctionPointer = uintptr_t(*)(uintptr_t, int);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_from_type")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*using FunctionPointer = uintptr_t(*)(uintptr_t, int);
		static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_method_get_param)));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, method);
	}

	using il2cpp_method_get_param = uintptr_t(*)(uintptr_t, int);

	static uintptr_t method_get_param(uintptr_t method, int a1)
	{
		using FunctionPointer = uintptr_t(*)(uintptr_t, int);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_method_get_param")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*using FunctionPointer = uintptr_t(*)(uintptr_t, int);
		static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_method_get_param)));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, method, a1);
	}

	using il2cpp_assembly_get_image = uintptr_t(*)(uintptr_t);

	static uintptr_t assembly_get_image(uintptr_t assembly)
	{
		using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_assembly_get_image")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_assembly_get_image)));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, assembly);
	}

	using il2cpp_domain_get_assemblies = uintptr_t * (*)(uintptr_t, uintptr_t*);

	static uintptr_t* domain_get_assemblies(uintptr_t domain, uintptr_t* size)
	{
		using FunctionPointer = uintptr_t * (*)(uintptr_t, uintptr_t*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_domain_get_assemblies")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*using FunctionPointer = uintptr_t * (*)(uintptr_t, uintptr_t*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_domain_get_assemblies)));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<uintptr_t*>(&func_info, domain, size);
	}

	using il2cpp_image_get_class_count = uint64_t(*)(uintptr_t);

	static uint64_t image_get_class_count(uintptr_t domain)
	{
		using FunctionPointer = uint64_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_image_get_class_count")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*	using FunctionPointer = uint64_t(*)(uintptr_t);
			static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_image_get_class_count)));
			static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<uint64_t>(&func_info, domain);
	}

	using il2cpp_class_get_name = char* (*)(uintptr_t);

	static char* class_get_name(uintptr_t domain)
	{
		using FunctionPointer = char* (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_get_name")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*using FunctionPointer = char* (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_get_name)));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<char*>(&func_info, domain);
	}

	using il2cpp_class_get_namespace = char* (*)(uintptr_t);

	static char* class_get_namespace(uintptr_t domain)
	{
		using FunctionPointer = char* (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_get_namespace")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		/*using FunctionPointer = char* (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_get_namespace)));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);*/
		return detail::g_uwd_caller->call<char*>(&func_info, domain);
	}

	using il2cpp_class_get_assemblyname = char* (*)(uintptr_t);

	static char* class_get_assemblyname(uintptr_t domain)
	{
		using FunctionPointer = char* (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_get_assemblyname")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = char* (*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_get_assemblyname)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<char*>(&func_info, domain);
	}



	//il2cpp_class_get_name
	using il2cpp_image_get_class = uintptr_t(*)(uint64_t domain, uint64_t idx);

	static uintptr_t image_get_class(uint64_t domain, uint64_t idx) {
		using FunctionPointer = uintptr_t * (*)(uint64_t, uint64_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_image_get_class")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t * (*)(uint64_t, uint64_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_image_get_class)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, domain, idx);

		//return safe.call32< uintptr_t>(LI_IL2CPP(il2cpp_image_get_class), domain, idx);
	}



	//il2cpp_image_get_class
	//il2cpp_image_get_class_count

	using il2cpp_field_get_type = uintptr_t(*)(uintptr_t domain);
	static uintptr_t field_get_type(uintptr_t domain) {
		using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_field_get_type")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_field_get_type)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, domain);
	}

	using il2cpp_field_get_name = char* (*)(uintptr_t domain);
	static char* field_get_name(uintptr_t domain) {
		using FunctionPointer = char* (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_field_get_name")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = char* (*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_field_get_name)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<char*>(&func_info, domain);
	}

	using il2cpp_field_get_flags = uint32_t(*)(uintptr_t domain);
	static uint32_t field_get_flags(uintptr_t domain) {
		using FunctionPointer = uint32_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_field_get_flags")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uint32_t(*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_field_get_flags)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uint32_t>(&func_info, domain);
	}

	using il2cpp_type_get_name = char* (*)(uintptr_t domain);
	static char* type_get_name(uintptr_t domain) {
		using FunctionPointer = char* (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_type_get_name")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = char* (*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_type_get_name)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<char*>(&func_info, domain);
	}

	using il2cpp_object_new = uintptr_t(*)(uintptr_t klass);
	static uintptr_t object_new(uintptr_t klass) {
		using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_object_new")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_object_new)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, klass);
	}

	using il2cpp_class_from_name = uintptr_t(*)(uintptr_t image, const char* namespaze, const char* name);
	static uintptr_t class_from_name(uintptr_t image, const char* namespaze, const char* name) {
		using FunctionPointer = uintptr_t(*)(uintptr_t, const char*, const char*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_from_name")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t, const char*, const char*);
		///static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_from_name)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, image, namespaze, name);
	}

	using il2cpp_class_get_method_from_name = uintptr_t(*)(uintptr_t klass, const char* name, int argsCount);
	static uintptr_t class_get_method_from_name(uintptr_t klass, const char* name, int argsCount) {
		using FunctionPointer = uintptr_t(*)(uintptr_t, const char*, int);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_get_method_from_name")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t, const char*, int);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_get_method_from_name)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, klass, name, argsCount);
	}

	using il2cpp_class_get_field_from_name = uintptr_t(*)(uintptr_t klass, const char* name);
	static uintptr_t class_get_field_from_name(uintptr_t klass, const char* name) {
		using FunctionPointer = uintptr_t(*)(uintptr_t, const char*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_get_field_from_name")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t, const char*);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_get_field_from_name)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, klass, name);
	}

	using il2cpp_method_get_name = const char* (*)(uintptr_t method);
	static const char* method_get_name(uintptr_t method) {
		using FunctionPointer = const char* (*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_method_get_name")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = const char* (*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_method_get_name)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<const char*>(&func_info, method);
	}

	//typedef void (*MethodPointer)();

	//typedef std::map<std::string, MethodPointer> ICallMap;

	//template <typename def = uintptr_t>
	//static def resolve_icall(const char* name) {
	//	auto module_base = reinterpret_cast<std::uintptr_t>(GetModuleHandleA("GameAssembly.dll"));
	//	auto map = *reinterpret_cast<ICallMap*>(module_base + 0xE1A9A70);  // s_InternalCalls

	//	// Try to find the whole name first, then search using just type::method if parameters were passed
	//	// ex: First, System.Foo::Bar(System.Int32)
	//	// Then, System.Foo::Bar

	//	ICallMap::iterator res = map.find(name);

	//	if (res != map.end())
	//		return reinterpret_cast<def>(res->second);

	//	std::string short_name(name);
	//	size_t index = short_name.find('(');

	//	if (index != std::string::npos) {
	//		short_name = short_name.substr(0, index);
	//		res = map.find(short_name);

	//		if (res != map.end())
	//			return reinterpret_cast<def>(res->second);
	//	}

	//	return def{};
	//}


	using il2cpp_resolve_icall = uintptr_t(*)(const char*);
	static uintptr_t resolve_icall(const char* name) {

		using FunctionPointer = uintptr_t(*)(const char*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_resolve_icall")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);


		//using FunctionPointer = uintptr_t(*)(uintptr_t, uintptr_t*);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_field_static_get_value)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, name);

		/*uintptr_t sig = 0;
		if (sig == 0)
			sig = Memory::SignatureScan(m_game_assembly, _("48 89 5C 24 18 48 89 4C 24 08 55 56 57 41 54 41 55 41 56 41 57 48 8B EC 48 83 EC 60 4C"));

		using FunctionPointer = uintptr_t(*)(const char*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(sig);
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, name);*/
	}


	using il2cpp_field_static_get_value = uintptr_t(*)(uintptr_t, uintptr_t*);
	static uintptr_t field_static_get_value(uintptr_t field, uintptr_t* value) {
		using FunctionPointer = uintptr_t(*)(uintptr_t, uintptr_t*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_field_static_get_value")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);


		//using FunctionPointer = uintptr_t(*)(uintptr_t, uintptr_t*);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_field_static_get_value)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, field, value);
	}

	using il2cpp_class_get_fields = uintptr_t(*)(uintptr_t, uintptr_t*);
	static uintptr_t class_get_fields(uintptr_t klass, uintptr_t* iter) {
		using FunctionPointer = uintptr_t(*)(uintptr_t, uintptr_t*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_get_fields")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t, uintptr_t*);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_get_fields)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, klass, iter);
	}

	using il2cpp_field_get_offset = uintptr_t(*)(uintptr_t);
	static uintptr_t field_get_offset(uintptr_t field) {
		using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_field_get_offset")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_field_get_offset)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, field);
	}

	using il2cpp_runtime_class_init = uintptr_t(*)(uintptr_t);
	static uintptr_t runtime_class_init(uintptr_t klass) {
		using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_runtime_class_init")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_runtime_class_init)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, klass);
	}

	using il2cpp_string_new_wrapper = uintptr_t(*)(const char*);
	static uintptr_t new_string(const char* str) {
		using FunctionPointer = uintptr_t(*)(const char*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_string_new_wrapper")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(const char*);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_string_new_wrapper)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, str);
	}

	// il2cpp_array_new
	// Uncomment and define il2cppArray<unsigned char> as needed

	static il2cppArray<unsigned char>* __fastcall new_array(uintptr_t a1, size_t a2)
	{
	//	uintptr_t v3; // rax
	//	__int64 v4; // r8

	//	static uintptr_t
	//		//if (sig == 0)
	//		sig = Memory::SignatureScan(m_game_assembly, _("48 8B C4 48 89 58 08 48 89 70 10 48 89 78 18 55 41 54 41 55 41 56 41 57 48 8D 68 A1 48 81 EC D0"));

	//	using FunctionPointer = uintptr_t(*)(uintptr_t, int);
	//	static auto functionPointer = reinterpret_cast<FunctionPointer>(sig);
	//	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	//	v3 = detail::g_uwd_caller->call<uintptr_t>(&func_info, a1, 1);

	//	uintptr_t sig2
	//		= Memory::SignatureScan(m_game_assembly, _("40 55 56 48 83 EC 28 48 8B EA 48 8B F1 E8"));

		using FunctionPointer = il2cppArray<unsigned char>* (*)(uintptr_t, size_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_array_new")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		////using FunctionPointer = uintptr_t(*)(const char*);
		////static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_string_new_wrapper)));
		////static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<il2cppArray<unsigned char>*>(&func_info, a1, a2);

		/*using FunctionPointer2 = uintptr_t(*)(uintptr_t, size_t);
		static auto functionPointer2 = reinterpret_cast<FunctionPointer2>(sig2);
		static auto func_info2 = detail::g_uwd_caller->generate(functionPointer2);
		return detail::g_uwd_caller->call<il2cppArray<unsigned char>*>(&func_info2, v3, a2);*/
	}

	//using il2cpp_array_new_specific = void* (*)(uintptr_t, int);
	//static void* new_array(uintptr_t elementTypeInfo, int length) {
	//	using FunctionPointer = il2cppArray<unsigned char>* (*)(uintptr_t, int);
	//	static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_array_new_specific)));

	///*	static auto func_info = detail::g_uwd_caller->generate(functionPointer);

	//	void* data;
	//	detail::g_uwd_caller->call<void*>(&func_info, &data, elementTypeInfo, length);
	//	return data;*/

	//	return functionPointer(elementTypeInfo, length);
	//}

	using il2cpp_type_get_object = uintptr_t(*)(uintptr_t);
	static uintptr_t type_get_object(uintptr_t type) {
		using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_type_get_object")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_type_get_object)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, type);
	}

	using il2cpp_class_get_type = uintptr_t(*)(uintptr_t);
	static uintptr_t class_get_type(uintptr_t klass) {
		using FunctionPointer = uintptr_t(*)(uintptr_t);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_class_get_type")));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		//using FunctionPointer = uintptr_t(*)(uintptr_t);
		//static auto functionPointer = reinterpret_cast<FunctionPointer>((LI_IL2CPP(il2cpp_class_get_type)));
		//static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		return detail::g_uwd_caller->call<uintptr_t>(&func_info, klass);
	}
	class Il2CppType
	{
	public:
		const char* name() {
			return detail::type_get_name((uintptr_t)this);
			//return call<char*, Il2CppType*>(xorstr_("il2cpp_type_get_name"), this);
		}
	};

	class Il2CppMethod {
	public:
		uint32_t paramCount() {
			return detail::method_get_param_count((uintptr_t)this);
		}

		Il2CppType* retType() {
			return (Il2CppType*)detail::method_get_return_type((uintptr_t)this);
			//return call<Il2CppType*, Il2CppMethod*>(xorstr_("il2cpp_method_get_return_type"), this);
		}

		Il2CppType* getParam(uint32_t idx) {
			return (Il2CppType*)detail::method_get_param((uintptr_t)this, idx);
			//return call<Il2CppType*, Il2CppMethod*, uint32_t>(xorstr_("il2cpp_method_get_param"), this, idx);
		}

		char* name() {
			if (!Memory::IsValidCheck(this))
				return nullptr;

			return (char*)detail::method_get_name((uintptr_t)this);
		}
	};

	class Il2CppField {
	public:
		const char* name() {
			return detail::field_get_name((uintptr_t)this);
		}

		uint32_t offset() {
			return detail::field_get_offset((uintptr_t)this);
		}
	};

	class Il2CppClass
	{
	public:
		const char* GetClassName_()
		{
			if (!Memory::IsValidCheck(this))
				return _("");

			const auto& oc = Memory::read<uintptr_t>(this);
			if (!Memory::IsValidCheck(oc))
				return { };

			return Memory::read<const char*>(oc + 0x10);
		}

		Il2CppMethod* methods(void* iter) {
			if (!Memory::IsValidCheck(this))
				return nullptr;

			return (Il2CppMethod*)detail::class_get_methods((uintptr_t)this, (uintptr_t*)iter);
		}

		Il2CppField* fields(void* iter) {
			return (Il2CppField*)detail::class_get_fields((uintptr_t)this, (uintptr_t*)iter);
		}
	}; //Size: 0x00C0

	class Il2CppImage
	{
	public:
	
		uint64_t classcount() {
			return image_get_class_count((uintptr_t)this);
		}

		Il2CppClass* get_class(uint64_t idx) {
			return (Il2CppClass*)image_get_class((uintptr_t)this, idx);
		}
	}; //Size: 0x0010


	class Il2CppAssembly {
	public:
		uint64_t buffer;
	};

	class Il2CppDomain {
	public:
		size_t assemblyCount() {
			size_t size = 0;
			auto assemblies = (Il2CppAssembly*)detail::domain_get_assemblies((uintptr_t)this, &size);
			return size;

		}

		Il2CppAssembly** assemblies() {
			size_t size = 0;
			return (Il2CppAssembly**)detail::domain_get_assemblies((uintptr_t)this, &size);
		}
	};

}

namespace il2cpp
{
	DWORD64 FindMethod2(const char* kl, const char* name, int argument_number = -1, const char* arg_name = _(""), const char* arg2_name = _(""), const char* arg3_name = _(""), const char* name_space = _(""), int selected_argument = -1);
	DWORD64 FindClass(const char* name, const char* name_space = _(""));
	uintptr_t offset(const char* kl, const char* name, const char* name_space = _(""), bool get_offset = true, bool backingfield = false);
	DWORD64 FindMethod(const char* kl, const char* name, int argument_number = -1, const char* arg_name = _(""), const char* name_space = _(""), int selected_argument = -1);

    uint64_t il2cpp_method_1(uint64_t kl, uint64_t fn);
    uintptr_t FindMethod_2(const char* class_name, const char* method_name, const char* namespace_name = _(""), int argument_number = -1, int skip_number = 0);
	uintptr_t FindTypeObject(const char* class_name, const char* namespace_name);
	void InitializeMethodInfo(void* ptr);
}

struct UnityString {
	std::uint8_t m_pad[0x10];
	std::uint32_t m_size{ };
	wchar_t m_buffer[128 + 1];

	static UnityString* New(const char* const buffer)
	{
		return (UnityString*)detail::new_string(buffer);
	}
	int get_size() const {
		return Memory::read<std::uint32_t>((uintptr_t)this + 0x10); // offset of m_size
	}

	void set_size(int size) {
		Memory::write<std::uint32_t>((uintptr_t)this + 0x10, size);
	}
	std::wstring read_wstring() const {
		int size = get_size();
		if (size <= 0 || size > 128)
			return L"";

		std::wstring buffer;
		buffer.resize(size);

		// Read each wchar_t individually
		for (int i = 0; i < size; i++) {
			buffer[i] = Memory::read<wchar_t>((uintptr_t)this + 0x14 + i * sizeof(wchar_t));
		}
		return buffer;
	}

	std::string read_string() const {
		std::wstring ws = read_wstring();
		return std::string(ws.begin(), ws.end());
	}

	void replace2(const char* replacestr) {
		if (!replacestr) return;

		// Clear buffer first
		for (int i = 0; i < 128; i++)
			Memory::write<wchar_t>((uintptr_t)this + 0x14 + i * sizeof(wchar_t), 0);

		int len = std::min((int)strlen(replacestr), 128);
		set_size(len);

		// Write new string: convert each char to wchar_t
		for (int i = 0; i < len; i++) {
			wchar_t w = static_cast<wchar_t>(replacestr[i]);
			Memory::write<wchar_t>((uintptr_t)this + 0x14 + i * sizeof(wchar_t), w);
		}

		// Null terminator
		Memory::write<wchar_t>((uintptr_t)this + 0x14 + len * sizeof(wchar_t), 0);
	}

	void replace(const char* replacestr) {
		if (!replacestr) return;

		int len = std::min((int)strlen(replacestr), 128); // max buffer size
		set_size(len);

		// Clear buffer first
		for (int i = 0; i < 128; i++)
			Memory::write<wchar_t>((uintptr_t)this + 0x14 + i * sizeof(wchar_t), 0);

		// Write new string into buffer
		for (int i = 0; i < len; i++) {
			Memory::write<wchar_t>((uintptr_t)this + 0x14 + i * sizeof(wchar_t), (wchar_t)replacestr[i]);
		}

		// Null terminator
		Memory::write<wchar_t>((uintptr_t)this + 0x14 + len * sizeof(wchar_t), 0);
	}

	/*__forceinline UnityString* replace(const char* replacestr)
	{
		for (int i = 0; i < m_size; i++)
			m_buffer[i] = 0;

		m_size = std::min((int)strlen(replacestr), 512);

		for (int i = 0; i < m_size; i++)
			m_buffer[i] = replacestr[i];

		m_buffer[m_size] = 0;
		return this;
	}*/
	bool Contains2(const wchar_t* otherstr)
	{
		return wcsstr(m_buffer, otherstr) != nullptr;
	}

	bool Contains(const char* value)
	{
		if (!Memory::IsValidCheck(this)) return false;

		uintptr_t ptr2 = 0;
		if (ptr2 == 0)
			ptr2 = Memory::SignatureScan(m_game_assembly, _("48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 40 80 3D ? ? ? ? ? 48 8B F2 8B"));

		static auto ptr = reinterpret_cast<bool(*)(UnityString*, UnityString*)>(ptr2);
		if (!Memory::IsValidCheck(ptr))
			return {};

		static auto func_info = detail::g_uwd_caller->generate(ptr);
		int aaaaa = detail::g_uwd_caller->call<int>(&func_info, this, UnityString::New(value));

		unsigned char result = (unsigned char)(aaaaa & 0xFF);

		return result;
	}


	bool equals(const wchar_t* otherstr)
	{
		return wcscmp(m_buffer, otherstr) == 0;
	}

	bool Contains(const wchar_t* otherstr)
	{
		return wcsstr(m_buffer, otherstr) != 0;
	}

	auto to_wstring() -> std::wstring
	{
		return m_buffer;
	}
	auto to_string() -> std::string
	{
		if (!Memory::IsValidCheck(m_buffer))
			return _("");

		//return m_buffer;
		std::wstring ws = m_buffer;
		return std::string(ws.begin(), ws.end());
	}
	auto c_str() -> std::string
	{
		if (!Memory::IsValidCheck(m_buffer))
			return _("");

		//return m_buffer;
		std::wstring ws = m_buffer;
		return std::string(ws.begin(), ws.end());
	}
};


#define ILCallOffset(RETURN, CALL_CONVENTION, OFFSET_PTR, ...) \
    static uintptr_t Method = 0; \
    if (!Method && m_game_assembly) Method = (m_game_assembly + OFFSET_PTR); \
    if (!Method) return il2cpp_detail::zero_default<RETURN>::get(); \
    auto _iloff_fn = reinterpret_cast<CALL_CONVENTION>(Method); \
    static auto func_info = detail::g_uwd_caller->generate(_iloff_fn); \
    return detail::g_uwd_caller->call<RETURN>(&func_info, ##__VA_ARGS__);


#define OFFSET_FIELD3(CLASS_NAME,FIELD_NAME,NAMESPACE_NAME, name, type) \
    type get_##name() const { \
        type value; \
        static uintptr_t Offset = 0x402402; if (Offset == 0x402402) Offset =  il2cpp::offset(_(CLASS_NAME), (FIELD_NAME), _(NAMESPACE_NAME)); \
        safe_memcpy(&value, reinterpret_cast<const char*>(this) + Offset, sizeof(type)); \
        return value; \
    } \
    void set_##name(const type& value) { \
        static uintptr_t Offset = 0x402402; if (Offset == 0x402402) Offset =  il2cpp::offset(_(CLASS_NAME), (FIELD_NAME), _(NAMESPACE_NAME)); \
        safe_memcpy(reinterpret_cast<char*>(this) + Offset, &value, sizeof(type)); \
    }

#define OFFSET_FIELD2(CLASS_NAME,FIELD_NAME,NAMESPACE_NAME, name, type) \
    type get_##name() const { \
        type value; \
        static uintptr_t Offset = 0x402402; if (Offset == 0x402402) Offset =  il2cpp::offset(_(CLASS_NAME), _(FIELD_NAME), _(NAMESPACE_NAME)); \
        if (!Offset) return {}; \
        safe_memcpy(&value, reinterpret_cast<const char*>(this) + Offset, sizeof(type)); \
        return value; \
    } \
    void set_##name(const type& value) { \
        static uintptr_t Offset = 0x402402; if (Offset == 0x402402) Offset =  il2cpp::offset(_(CLASS_NAME), _(FIELD_NAME), _(NAMESPACE_NAME)); \
        if (!Offset) return; \
        safe_memcpy(reinterpret_cast<char*>(this) + Offset, &value, sizeof(type)); \
    }

#define OFFSET_FIELD(offset, name, type) \
    type get_##name() const { \
        type value; \
        safe_memcpy(&value, reinterpret_cast<const char*>(this) + offset, sizeof(type)); \
        return value; \
    } \
    void set_##name(type value) { \
        safe_memcpy(reinterpret_cast<char*>(this) + offset, &value, sizeof(type)); \
    }


#define ILField(RETURN, CLASS_NAME, FIELD_NAME, NAMESPACE_NAME) \
    \
	static uintptr_t Offset = 0x402402; if (Offset == 0x402402) Offset = il2cpp::offset((CLASS_NAME), (FIELD_NAME), (NAMESPACE_NAME)); \
	return *(RETURN*)((UINT_PTR)reinterpret_cast<UINT_PTR>(this) + Offset);

#define MY_MIN(a, b) ((a) < (b) ? (a) : (b))

class ustring {
public:
	char zpad[0x10];

	int size;
	wchar_t str[128 + 1];
	ustring(const wchar_t* st) {
		size = MY_MIN(m_wcslen((wchar_t*)st), 128);
		for (int i = 0; i < size; i++) {
			str[i] = st[i];
		}
		str[size] = 0;
	}

	ustring(const char* st) {
		size = MY_MIN(static_cast<int>(strlen(st)), 128);
		for (int i = 0; i < size; i++) {
			str[i] = static_cast<wchar_t>(st[i]);
		}
		str[size] = 0;
	}

	// Return const char* version
	const char* c_str() const {
		// static buffer (caller must not modify or store long-term)
		static char buffer[129]; // +1 for null terminator
		for (int i = 0; i < size; i++) {
			buffer[i] = static_cast<char>(str[i]); // simple conversion
		}
		buffer[size] = 0;
		return buffer;
	}
};

class UnityList
{
	UINT_PTR m_addr; // base address of the UnityList object

public:
	UnityList(UINT_PTR addr) : m_addr(addr) {}

	UINT_PTR GetAddress() const { return m_addr; }

	DWORD GetCount() const
	{
		return Memory::read<DWORD>(m_addr + 0x18);
	}

	DWORD GetCapacity() const
	{
		return Memory::read<DWORD>(m_addr + 0x1C);
	}

	template<typename T = void*>
	T Get(size_t index) const
	{
		DWORD count = GetCount();
		if (index >= count)
			return nullptr;

		// read pointer to items array
		UINT_PTR listBase = Memory::read<UINT_PTR>(m_addr + 0x10);
		if (!listBase)
			return nullptr;

		// array elements start after 0x20 (4 * sizeof(UINT_PTR))
		UINT_PTR elementAddr = Memory::read<UINT_PTR>(listBase + (index + 4) * sizeof(UINT_PTR));
		return reinterpret_cast<T>(elementAddr);
	}

	template<typename T = void*>
	bool Contains(T item) const
	{
		DWORD count = GetCount();
		for (size_t i = 0; i < count; i++)
		{
			if (Get<T>(i) == item)
				return true;
		}
		return false;
	}
};

