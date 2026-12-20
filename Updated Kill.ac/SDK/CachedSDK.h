#pragma once

class CachedSDK
{
public:

	void SetupMethods();
	void Init();

    template <typename Ret, typename... Args>
    Ret Call(const char* name, Args... args)
    {
        uint64_t hash = HASH_RUNTIME(name);
        auto it = cachedFunctions.find(hash);
        if (it == cachedFunctions.end())
            return Ret();

        auto fn = Memory::read<void*>(it->second);

        // static cache per method hash
        static std::unordered_map<uint64_t, uwd_private::unwind_cfg> cache;

        auto it_info = cache.find(hash);
        uwd_private::unwind_cfg func_info;

        if (it_info == cache.end())
        {
            func_info = detail::g_uwd_caller->generate(fn);
            cache[hash] = func_info;
        }
        else
        {
            func_info = it_info->second;
        }

        if constexpr (std::is_same_v<Ret, Vector2>)
        {
            Vector2 data;
            detail::g_uwd_caller->call<void>(&func_info, &data, std::forward<Args>(args)...);
            return data;
        }
        else if constexpr (std::is_same_v<Ret, Vector3>)
        {
            Vector3 data;
            detail::g_uwd_caller->call<void>(&func_info, &data, std::forward<Args>(args)...);
            return data;
        }
        else if constexpr (std::is_same_v<Ret, Rect>)
        {
            Rect data;
            detail::g_uwd_caller->call<void>(&func_info, &data, std::forward<Args>(args)...);
            return data;
        }
        else if constexpr (std::is_same_v<Ret, Matrix4x4>)
        {
            Matrix4x4 data;
            detail::g_uwd_caller->call<void>(&func_info, &data, std::forward<Args>(args)...);
            return data;
        }
        else if constexpr (std::is_same_v<Ret, bool>)
        {
            auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, std::forward<Args>(args)...);
            unsigned char result = (unsigned char)(aaaaa & 0xFF);
            return result;
        }
        else
        {
            return detail::g_uwd_caller->call<Ret>(&func_info, std::forward<Args>(args)...);
        }
    }
private:
	std::unordered_map<uint64_t, uintptr_t> cachedFunctions;

};

extern CachedSDK* g_cached_sdk;
