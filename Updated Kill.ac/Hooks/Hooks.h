#pragma once

inline bool PauseFlyhack = false;
inline float flyhackDistanceVertical = 0.f;
inline float flyhackDistanceHorizontal = 0.f;
inline float flyhackDistanceVerticalMax = 0.f;
inline float flyhackDistanceHorizontalMax = 0.f;
enum class HookType
{
	None,
	PointerSwap,
	VirtualFunction,
	QWord_Swap
};

class PointerHooks {
private:
	uintptr_t m_original{ 0 };
	uintptr_t originalPointer = 0;
	uintptr_t pointerSwapEntry = 0;
	void* ourPointer = nullptr;
	HookType hookType = HookType::None;

	bool IsHooked()
	{
		return hookType != HookType::None;
	}
public:
	auto InitialiseHook(void* ourFunction, const char* nameSpace, const char* klass, const char* method, int argCount = -1) -> bool;
	auto Unhook() -> void;
	auto get_original() -> uintptr_t;

};

class VMTHooks
{
private:

	HookType hookType = HookType::None;

	bool IsHooked()
	{
		return hookType != HookType::None;
	}
	void* ourPointer = nullptr;

	uintptr_t virtualFunctionEntry = 0;
	uintptr_t m_original{ 0 };
public:

	template <typename FuncType>
	bool VirtualFunctionHookCustomAddrSpecialTEST(const char* className, FuncType ourFunction, const char* classNamespace = _(""), int args = -1)
	{
		if (IsHooked()) return true;

		if (auto table = il2cpp::FindClass(className, classNamespace))
		{
			for (int offset = 0x1A9; offset < 0x400; offset++)
			{
				uint64_t possibleAddr = Memory::read<uintptr_t>(table + offset);

				if (!possibleAddr)
					continue;

				if (auto method = il2cpp::il2cpp_method_1(table, possibleAddr))
				{
					int method_count = detail::method_get_param_count(method);

					if (method_count == 1)
					{
						if (auto methodPointer = Memory::read<uintptr_t>(method))
						{
							if (methodPointer != reinterpret_cast<uintptr_t>(ourFunction))
							{
								for (uintptr_t virtualFunctionEntry = table; virtualFunctionEntry <= table + 0x1500; virtualFunctionEntry += 0x1)
								{
									auto virtualFunction = Memory::read<uintptr_t>(virtualFunctionEntry);
									if (uintptr_t addr = virtualFunction)
									{
										if (addr == methodPointer)
										{/*
											il2cpp::search::Il2CppMethod* Nigger = (il2cpp::search::Il2CppMethod*)method;

											Debug::DebugLog(std::to_string(offset).c_str());
											std::string retType(Nigger->retType()->name());

											Debug::DebugLog(retType.c_str());
											Debug::DebugLog(std::to_string(method_count).c_str());*/
											Memory::write<uintptr_t>(virtualFunctionEntry, reinterpret_cast<uintptr_t>(ourFunction));

											//virtualFunction = reinterpret_cast<uintptr_t>(ourFunction);

											m_original = addr;
											ourPointer = reinterpret_cast<void*>(ourFunction);

											hookType = HookType::VirtualFunction;
											return true;
										}
									}
								}
							}
						}
					}
				}
			}
		}
		return false;
	}

	auto Unhook() -> void;
	auto InitialiseHookWriteToStream(void* ourFunction, const char* nameSpace, const char* klass, int argCount = -1) -> bool;
	auto InitialiseHookCustom(void* ourFunction, const char* nameSpace, const char* klass, const char* method, int argCount = -1) -> bool;
	auto InitialiseHook(void* ourFunction, const char* nameSpace, const char* klass, const char* method, int argCount = -1) -> bool;
	bool InitialiseHookRVA(void* ourFunction, const char* nameSpace, const char* klass, uintptr_t rva);
	bool InitialiseHookSlot(void* ourFunction, const char* nameSpace, const char* klass, uintptr_t slot, uintptr_t rva);
	auto InitialiseHookDelta2(void* ourFunction, const char* nameSpace, const char* klass, int argCount = -1) -> bool;
	auto InitialiseHookVTable(void* ourFunction, const char* nameSpace, const char* klass, uintptr_t index, int argCount = -1) -> bool;

	auto InitialiseHookDelta(void* ourFunction, const char* nameSpace, const char* klass,uintptr_t index,  int argCount = -1) -> bool;
	auto VirtualFunctionHookMultiple(const char* className, const std::vector<std::string>& functionsToHook, void* ourFunction, const char* classNamespace = "", int args = -1) -> bool;
	auto get_original() -> uintptr_t;

	template <typename FuncType>
	bool VirtualFunctionHook2(const char* className, const char* functionNameToHook, int tableIndex, FuncType ourFunction, const char* classNamespace = "", int args = -1)
	{
		if (IsHooked()) return true;

		if (auto method = il2cpp::FindMethod_2(className, functionNameToHook, classNamespace, args))
		{
			if (auto methodPointer = Memory::read<uintptr_t>(method))
			{
				if (auto table = il2cpp::FindClass(className, classNamespace))
				{
					if (methodPointer != reinterpret_cast<uintptr_t>(ourFunction))
					{
						for (virtualFunctionEntry = table; virtualFunctionEntry <= table + tableIndex; virtualFunctionEntry += 0x1)
						{
							auto virtualFunction = Memory::read<uintptr_t>(virtualFunctionEntry);
							if (uintptr_t addr = virtualFunction)
							{
								if (addr == methodPointer)
								{
									//virtualFunction = reinterpret_cast<uintptr_t>(ourFunction);
									Memory::write<uintptr_t>(virtualFunctionEntry, reinterpret_cast<uintptr_t>(ourFunction));

									m_original = addr;
									ourPointer = reinterpret_cast<void*>(ourFunction);

									hookType = HookType::VirtualFunction;

									return true;
								}
							}
						}
					}
				}
			}
		}

		return false;
	}

};

class CustomHooks
{
private:

	HookType hookType = HookType::None;

	bool IsHooked()
	{
		return hookType != HookType::None;
	}
	void* ourPointer = nullptr;

	uintptr_t virtualFunctionEntry = 0;
	uintptr_t m_original{ 0 };
public:
	auto Unhook() -> void;
	template <typename FuncType>
	auto InitialiseHook(uintptr_t offset, FuncType ourFunction, const char* icall) -> bool;
	auto get_original() -> uintptr_t;
};

class HookGG
{
private:
	uintptr_t OriginalEntry = 0;
	uintptr_t OriginalPointer = 0;

public:
	enum class HookTypes
	{
		None,
		DelegateSwap
	};

	HookTypes HookType = HookTypes::None;

	template <typename FuncType>
	__forceinline bool DelegateSwapHook(uintptr_t function, FuncType ourFunction)
	{
		if (IsHooked()) return true;

		this->OriginalEntry = function;
		this->OriginalPointer = Memory::read<uintptr_t>(this->OriginalEntry + 0x18);

		Memory::write<uintptr_t>(this->OriginalEntry + 0x18, reinterpret_cast<uintptr_t>(ourFunction));
		this->HookType = HookTypes::DelegateSwap;

		return true;
	}

	template<typename returnType>
	__forceinline returnType Original()
	{
		return reinterpret_cast<returnType>(this->OriginalPointer);
	}

	__forceinline uintptr_t OriginalAddress()
	{
		return this->OriginalPointer;
	}

	__forceinline void Unhook()
	{
		if (!IsHooked()) return;

		switch (this->HookType)
		{
		case HookTypes::DelegateSwap:
			Memory::write<uintptr_t>(this->OriginalEntry + 0x18, this->OriginalPointer);
			break;
		}

		this->HookType = HookTypes::None;
	}

	__forceinline bool IsHooked()
	{
		return this->HookType != HookTypes::None;
	}
};

#define CMST_CREATE( type, name, args ) inline static HookGG name##hk; static type name args;

#define VMT_CREATE( type, name, args ) inline static VMTHooks name##hk; static type name args;
#define PTR_CREATE( type, name, args ) inline static PointerHooks name##hk; static type name args;

#define CUSTOM_CREATE( type, name, args ) inline static CustomHooks name##hk; static type name args;
inline std::unordered_map<int, Projectile*> g_projectiles;
namespace LogType
{
	enum class LogType
	{
		Error,
		Assert,
		Warning,
		Log,
		Exception
	};
}

class GameTrace {
public:

	static bool Trace(HitTest* hit, int mask) {
		//basemelee.doattack
		using LocalP = bool(*)(HitTest*, int);
		LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::GameTrace::Trace);
		if (!Memory::IsValidCheck(localPlayerFunc))
			return {};

		static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

		auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, hit, mask);
		unsigned char result = (unsigned char)(aaaaa & 0xFF);

		return result;
	}
};

inline bool DidHitWater(UnityString* str) {
	using LocalP = bool(*)(UnityString*);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::Projectile::IsWaterHit);
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, str);
	unsigned char result = (unsigned char)(aaaaa & 0xFF);

	return result;
}



enum EnvironmentType // TypeDefIndex: 5548
{
	// Fields
	Underground = 1,
	Building = 2,
	Outdoor = 4,
	Elevator = 8,
	PlayerConstruction = 16,
	TrainTunnels = 32,
	UnderwaterLab = 64,
	Submarine = 128,
	BuildingDark = 256,
	BuildingVeryDark = 512,
	NoSunlight = 1024,
	SpatiallyAware = 2048,
	Entrance = 4096,
};

class CEnvironmentManager {
public:
	//799e3d06bddb344051ce63fb81f8c75c14c273df
	EnvironmentType Get(Vector3 pos)
	{
		//"E8 ?? ?? ?? ?? 4C 8B 43 48 33 C9"
		using LocalP = void (*)(uintptr_t, UnityString*);
		LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::EnvironmentManager::Get);

		static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

		return detail::g_uwd_caller->call<EnvironmentType>(&func_info, &pos, 0.001f);
	}
};


inline bool Manual;
inline bool ChangeSky = false;

class Hooks
{
private:
	PTR_CREATE(void, ClientLateUpdate, (uintptr_t _This));
	VMT_CREATE(void, ClientInput, (PlayerWalkMovement* _This, void* Input, ModelState* modelState));
	PTR_CREATE(void, LateUpdate, (uintptr_t _This));

	VMT_CREATE(void, ProjectileShootStream, (void* _This, void* Stream));
	CUSTOM_CREATE(void, SetPositionAndRotation, (uintptr_t _This, const void* position, const void* rotation));
	CUSTOM_CREATE(float, GetTimeScale, ());
	CUSTOM_CREATE(void, MoveObjectToScene, (uintptr_t _This, uintptr_t scene));
	CUSTOM_CREATE(void, Transform_GetPositionInjected, (Transform* _This, Vector3& out));
	CUSTOM_CREATE(int, Internal_RaycastNonAlloc_Injected, (void* physics_scene, Ray* ray, void* raycastHits, float maxDistance, int mask, int ineratcion));
	CUSTOM_CREATE(float, Range, (float min, float max));
	CUSTOM_CREATE(AssetBundle*, AssetBundle_LoadFromFile, (UnityString*, unsigned int, unsigned int));

	PTR_CREATE(void, ProjectileUpdate, (Projectile* _This));
	VMT_CREATE(void, PlayerTickWriteToStreamDelta, (uintptr_t _This, uintptr_t Stream, uintptr_t Previous));
	PTR_CREATE(void, TodSkyLateUpdate, (uintptr_t _This));
	PTR_CREATE(void, CursorManagerUpdate, (uintptr_t _This));
	VMT_CREATE(bool, IsConnected, (uintptr_t _This));
	VMT_CREATE(void, OnViewmodelEvent, (BaseMelee* _This, UnityString* str));
	VMT_CREATE(void, TryToMove, (uintptr_t _This, bool fromMouse));
	VMT_CREATE(void, BaseMelee__ProcessAttack, (BaseMelee* _This, HitTest* hitTest));
	VMT_CREATE(void, PlayerProjectileAttack__WriteToStream, (PlayerProjectileAttack* _This, void* stream));
	VMT_CREATE(void, BaseProjectile__LaunchProjectile, (BaseProjectile* _This));

	CMST_CREATE(void, Application__LogMessageReceived, (uintptr_t, UnityString*, UnityString*, LogType::LogType));
	CMST_CREATE(void, Application__Quitting, (uintptr_t));

public:
	static auto Start() -> void;
	template<typename RET, typename... Args>
	static RET CallOriginalSafeCached(uintptr_t originalPtr, Args&&... args) {
		using FunctionPointer = RET(*)(Args...);

		static FunctionPointer funcPtr = reinterpret_cast<FunctionPointer>(originalPtr);
		static auto func_info = detail::g_uwd_caller->generate(funcPtr);

		return detail::g_uwd_caller->call<RET>(&func_info, std::forward<Args>(args)...);
	}
};

#define CallOriginalSafe(rettype, HOOK_NAME, ...)                                           \
    using FunctionPointer = decltype(&HOOK_NAME);                                           \
    static auto functionPointer =                                                           \
        reinterpret_cast<FunctionPointer>(HOOK_NAME##hk.get_original());  \
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);        \
    detail::g_uwd_caller->call<rettype>(&func_info, ##__VA_ARGS__);

#define CallOriginalSafe2(rettype, HOOK_NAME, ...)                                           \
    using FunctionPointer = decltype(&HOOK_NAME);                                           \
    static auto functionPointer =                                                           \
        reinterpret_cast<FunctionPointer>(HOOK_NAME##hk.get_original());  \
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);        \
    return detail::g_uwd_caller->call<rettype>(&func_info, ##__VA_ARGS__);
