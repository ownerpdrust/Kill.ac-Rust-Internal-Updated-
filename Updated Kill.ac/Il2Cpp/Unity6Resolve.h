#pragma once

namespace Unity6
{
	inline const char* BareTypeName(const char* name)
	{
		if (!name)
			return nullptr;
		const char* bare = name;
		for (const char* cursor = name; *cursor; ++cursor)
		{
			if (*cursor == '.' || *cursor == '/' || *cursor == '+')
				bare = cursor + 1;
		}
		return bare;
	}

	inline bool TypeNameEquals(const char* actual, const char* expected)
	{
		if (!actual || !expected)
			return false;

		auto baseLength = [](const char* value)
		{
			size_t length = 0;
			while (value[length] && value[length] != '<' && value[length] != '['
				&& value[length] != '`' && value[length] != '&' && value[length] != '*')
				++length;
			return length;
		};
		auto baseStart = [](const char* value, size_t length)
		{
			size_t start = 0;
			for (size_t i = 0; i < length; ++i)
				if (value[i] == '.' || value[i] == '/' || value[i] == '+')
					start = i + 1;
			return start;
		};

		const size_t actualLength = baseLength(actual);
		const size_t expectedLength = baseLength(expected);
		const size_t actualStart = baseStart(actual, actualLength);
		const size_t expectedStart = baseStart(expected, expectedLength);
		if (actualLength - actualStart != expectedLength - expectedStart)
			return false;
		for (size_t i = 0; i < actualLength - actualStart; ++i)
		{
			if (actual[actualStart + i] != expected[expectedStart + i])
				return false;
		}
		return true;
	}

	inline DWORD64 FindMethodBySignatureClass(uintptr_t klass,
		const char* returnType, std::initializer_list<const char*> parameterTypes)
	{
		if (!klass || !Memory::IsValidCheck((void*)klass))
			return 0;

		uintptr_t iter = 0;
		while (DWORD64 method = detail::class_get_methods((uintptr_t)klass, &iter))
		{
			if (!Memory::IsValidCheck((void*)method)
				|| detail::method_get_param_count(method) != parameterTypes.size())
				continue;

			auto returnInfo = detail::method_get_return_type(method);
			if (returnType && (!returnInfo || !TypeNameEquals(detail::type_get_name(returnInfo), returnType)))
				continue;

			bool matches = true;
			int index = 0;
			for (const char* expected : parameterTypes)
			{
				auto parameter = detail::method_get_param(method, index++);
				if (!parameter || !TypeNameEquals(detail::type_get_name(parameter), expected))
				{
					matches = false;
					break;
				}
			}
			if (matches)
				return method;
		}
		return 0;
	}

	inline DWORD64 FindMethodBySignature(const char* cls, const char* ns,
		const char* returnType, std::initializer_list<const char*> parameterTypes)
	{
		return FindMethodBySignatureClass(
			il2cpp::FindClass(cls, ns), returnType, parameterTypes);
	}

	inline DWORD64 FindMethodByAddressClass(uintptr_t klass, uintptr_t address)
	{
		if (!klass || !address || !Memory::IsValidCheck((void*)klass)
			|| !Memory::IsValidCheck((void*)address))
			return 0;

		uintptr_t iter = 0;
		while (DWORD64 method = detail::class_get_methods(klass, &iter))
		{
			if (!Memory::IsValidCheck((void*)method))
				continue;

			const uintptr_t methodPointer = Memory::read<uintptr_t>(method);
			const uintptr_t virtualMethodPointer = Memory::read<uintptr_t>(method + sizeof(uintptr_t));
			if (methodPointer == address || virtualMethodPointer == address)
				return method;
		}
		return 0;
	}

	inline DWORD64 FindMethodByAddress(const char* cls, const char* ns, uintptr_t address)
	{
		return FindMethodByAddressClass(il2cpp::FindClass(cls, ns), address);
	}

	template <typename T>
	T ResolveSignature(const char* cls, const char* ns, const char* returnType,
		std::initializer_list<const char*> parameterTypes)
	{
		const DWORD64 info = FindMethodBySignature(cls, ns, returnType, parameterTypes);
		if (!info)
		{
			MethodNotFound(ns, cls, "?", "no method with these parameter types");
			return nullptr;
		}
		T fn = reinterpret_cast<T>(Memory::read<uintptr_t>(info));
		return fn;
	}

	// name AND parameter types: the signature search above matches any name
	template <typename T>
	T ResolveNamed(const char* cls, const char* ns, const char* method,
		std::initializer_list<const char*> parameterTypes)
	{
		const uintptr_t klass = il2cpp::FindClass(cls, ns);
		uintptr_t iter = 0;
		while (DWORD64 f = klass ? detail::class_get_methods(klass, &iter) : 0)
		{
			auto name = detail::method_get_name(f);
			if (!Memory::IsValidCheck((void*)name) || strcmp(name, method) != 0
				|| detail::method_get_param_count(f) != parameterTypes.size())
				continue;

			bool matches = true;
			int index = 0;
			for (const char* expected : parameterTypes)
			{
				auto parameter = detail::method_get_param(f, index++);
				if (!parameter || !TypeNameEquals(detail::type_get_name(parameter), expected))
				{
					matches = false;
					break;
				}
			}
			if (matches)
				return reinterpret_cast<T>(Memory::read<uintptr_t>(f));
		}
		MethodNotFound(ns, cls, method, "no method with these parameter types");
		return nullptr;
	}

	inline DWORD64 FindMethodDirect(const char* cls, const char* method, int argCount, const char* ns,
	                                int checkArgIdx = -1, const char* checkArgName = nullptr)
	{
		auto klass = il2cpp::FindClass(cls, ns);
		if (!klass || !Memory::IsValidCheck((void*)klass))
			return 0;

		uintptr_t iter = 0;
		while (DWORD64 f = detail::class_get_methods((uintptr_t)klass, &iter))
		{
			if (!Memory::IsValidCheck((void*)f))
				continue;

			auto rawName = detail::method_get_name(f);
			if (!Memory::IsValidCheck((void*)rawName))
				continue;

			bool match = true;
			for (int i = 0; ; ++i)
			{
				if (rawName[i] != method[i]) { match = false; break; }
				if (rawName[i] == 0) break;
			}
			if (!match)
				continue;

			if (argCount >= 0 && detail::method_get_param_count(f) != argCount)
				continue;

			if (checkArgIdx >= 0 && checkArgName)
			{
				auto pname = detail::method_get_param_name(f, checkArgIdx);
				if (!Memory::IsValidCheck((void*)pname))
					continue;
				bool pmatch = true;
				for (int i = 0; ; ++i)
				{
					if (pname[i] != checkArgName[i]) { pmatch = false; break; }
					if (pname[i] == 0) break;
				}
				if (!pmatch)
					continue;
			}

			return f;
		}
		return 0;
	}

	template <typename T>
	T ResolveOverload(const char* cls, const char* method, int argCount,
	                  int checkArgIdx, const char* checkArgName,
	                  const char* ns)
	{
		DWORD64 info = FindMethodDirect(cls, method, argCount, ns, checkArgIdx, checkArgName);
		if (!info)
		{
			MethodNotFound(ns, cls, method, "no such overload");
			return nullptr;
		}
		T fn = reinterpret_cast<T>(Memory::read<uintptr_t>(info));
		return fn;
	}

	template <typename T>
	T Resolve(const char* cls, const char* method, int argCount, const char* ns)
	{
		return ResolveOverload<T>(cls, method, argCount, -1, nullptr, ns);
	}
}
