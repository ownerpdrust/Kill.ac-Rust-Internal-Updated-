#pragma once

#define EX_FUNC2(func, modee, pattern)                                                                                 \
    []() -> decltype(&func) {                                                                                          \
        auto mod   = LI_MODULE(modee).get();                                              \
        auto result = Memory::IDAScan((void*)mod, _(pattern));                                                                 \
        return reinterpret_cast<decltype(&func)>(result);                                                              \
    }()


#define OFFSET( func, type, offset ) type func { return Memory::read< type >( reinterpret_cast< std::uintptr_t >( this ) + offset ); }

namespace Il2CppNew
{
	static uintptr_t GameAssembly{};

	namespace offsets
	{
		//48 03 15 ? ? ? ? 49 63 C0 48 6B C8 ? 48 03 CA E9
		constexpr auto class_table_1 = 0xD5591A8;
		//48 63 90 ? ? ? ? 48 03 15 ? ? ? ? 49 63 C0 48 6B C8 ? 48 03 CA E9
		constexpr auto class_table_2 = 0xD5591B8;
		//48 8D 34 F8
		constexpr auto class_table_3 = 0xD559328;
		//48 2B 05 ? ? ? ? 48 C1 F8
		constexpr auto assemblies_begin = 0xD5580A8;
		constexpr auto assemblies_end = assemblies_begin + sizeof(void*);
	}
	struct method_info_t
	{
		OFFSET(method_ptr(), std::uintptr_t, 0x0);
		OFFSET(virtual_method_ptr(), std::uintptr_t, 0x8);

		//OFFSET(name_ptr(), std::uintptr_t, 0x18);

	};


	struct il2cpp_klass_t {
		OFFSET(name_ptr(), std::uintptr_t, 0x10);
		OFFSET(namespace_ptr(), std::uintptr_t, 0x18);
		OFFSET(fields_table(), std::uintptr_t, 0x80);
		OFFSET(static_fields_table(), std::uintptr_t, 0xB8);
		OFFSET(fields_size(), std::uint16_t, 0x120);
		/*OFFSET(name_ptr(), std::uintptr_t, 0x10);
		OFFSET(namespace_ptr(), std::uintptr_t, 0x18);
		OFFSET(fields_table(), std::uintptr_t, 0x80);
		OFFSET(static_fields_table(), std::uintptr_t, 0xB8);
		OFFSET(method_count(), std::uint16_t, 0x120);
		OFFSET(fields_size(), std::uint16_t, 0x124);
		OFFSET(methods(), std::uint16_t, 0x98);*/

		method_info_t* find_method(const char* namegg)
		{
			auto methods = Memory::read<method_info_t**>(this + 0x98);
			int method_count = Memory::read<int>(this + 0x120);
			for (int i = 0; i < method_count; i++)
			{
				auto method = methods[i];
				if (!method)
					continue;

				auto name = Memory::read<const char*>(method + 0x18);
				if (!Memory::IsValidCheck((void*)name))
					continue;

				char methodName[128] = { 0 };
				safe_memcpy(methodName, name, std::min(strlen(name) + 1, sizeof(methodName)));

				if (!Memory::IsValidCheck((void*)methodName))
					continue;

				if (strcmp(methodName, namegg) == 0)
				{
					Log("\n methodName - %s", methodName);

					return method;
				}
			}
			return {};
		}

		std::string name() {
			char field_name[128]{};
			// copy from the 'name' pointer into our local buffer
			safe_memcpy(field_name, reinterpret_cast<const void*>(this->name_ptr()), sizeof(field_name) - 1);

			return std::string(field_name);
		}

		std::string ns() {
			char field_name[128]{};
			// copy from the 'name' pointer into our local buffer
			safe_memcpy(field_name, reinterpret_cast<const void*>(this->namespace_ptr()), sizeof(field_name) - 1);

			return std::string(field_name);
		}
	};

	struct il2cpp_image_t {
		il2cpp_klass_t* get_klass(const char* name, const char* ns = 0) {
			unsigned __int64 table_1 = Memory::read< unsigned __int64 >(GameAssembly + offsets::class_table_1);
			unsigned __int64 table_2 = Memory::read< unsigned __int64 >(GameAssembly + offsets::class_table_2);
			unsigned __int64 table_3 = Memory::read< unsigned __int64 >(GameAssembly + offsets::class_table_3);

			const auto class_idx = Memory::read< std::uint32_t >(this + 0x18);
			for (int i = 0; i < class_idx; i++) { // broken, will not find all classes outside of Assembly-CSharp, try to fix this yourself if I don't fix it before (you can bruteforce them but not ideal)
				int v2 = i + Memory::read< int >(Memory::read< int >(this + 0x28));
				if (v2 == -1) {
					continue;
				}

				unsigned __int64 u1 = table_1 + Memory::read< int >(table_2 + 0xA0) + 0x58 * v2;
				unsigned __int64 index_handle = (u1 - Memory::read< int >(table_2 + 0xA0) - table_1) / 0x58;
				unsigned __int64 u2 = (unsigned __int64)0x8 * (int)index_handle;

				auto klass = Memory::read< il2cpp_klass_t* >(u2 + table_3);
				if (!klass) {
					continue;
				}

				auto klass_name = klass->name();
				auto klass_ns = klass->ns();

				if (ns != 0) {
					if (!strcmp(klass_ns.c_str(), ns) && !strcmp(klass_name.c_str(), name)) {
						return reinterpret_cast<il2cpp_klass_t*>(klass);
					}
				}
				else {
					if (!strcmp(klass_name.c_str(), name)) {
						return reinterpret_cast<il2cpp_klass_t*>(klass);
					}
				}
			}
			return nullptr;
		}
	};


	static std::vector< std::pair< std::string, il2cpp_image_t* > > images{ };

	static void initialize() {
		GameAssembly = (uintptr_t)Memory::ModuleBase("GameAssembly.dll");
		if (!GameAssembly) {
			return;
		}

		const auto assemblies_end = Memory::read< std::uintptr_t >(GameAssembly + offsets::assemblies_end);
		for (auto current_assembly = Memory::read< std::uintptr_t >(GameAssembly + offsets::assemblies_begin); current_assembly < assemblies_end; current_assembly += sizeof(std::uintptr_t)) {
			char buffer[64]{};

			// read the pointer to the name string
			auto name_ptr = Memory::read<std::uintptr_t>(
				Memory::read<std::uintptr_t>(current_assembly) + 0x18
			);

			// copy from target memory into local buffer
			memcpy(buffer, reinterpret_cast<const void*>(name_ptr), sizeof(buffer) - 1);

			// make sure it's null-terminated
			buffer[sizeof(buffer) - 1] = '\0';

			// push into images
			images.emplace_back(
				std::string(buffer),
				Memory::read<il2cpp_image_t*>(
					Memory::read<std::uintptr_t>(current_assembly)
				)
			);
		}
	}

	template< typename t = il2cpp_klass_t* >
	static t find_klass(const char* assembly_name, const char* klass_name, const char* ns = 0) {
		for (int i = 0; i < images.size(); i++) {
			const auto image = &images[i];
			if (!Memory::IsValidCheck(image))
				continue;

			//Log("\n name : %s", image->first.c_str());
			if (!strcmp(image->first.c_str(), assembly_name)) {
				const auto klass = image->second->get_klass(klass_name, ns);
				if (!klass) {
					continue;
				}
				return (t)klass;
			}
		}
		return nullptr;
	}
}