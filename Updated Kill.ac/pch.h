#pragma once

// Disable secure CRT warnings for MSVC
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#ifndef _CRT_NON_CONFORMING_SWPRINTFS
#define _CRT_NON_CONFORMING_SWPRINTFS
#endif

// Leaner Windows headers
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

// Compiler warning management
#pragma warning(push)
#pragma warning(disable : 4530) // C++ exception handling used, but unwind semantics not enabled
#pragma warning(disable : 4005) // Macro redefinition
#pragma warning(disable : 26812) // Prefer enum class over enum

// Standard Library includes
#include <memory>
#include <chrono>
#include <thread>
#include <limits>
#include <string>
#include <vector>
#include <algorithm>
#include <ranges>
#include <cstdint>
#include <cstring>
#include <unordered_set>

// Windows & DirectX includes
#include <windows.h>
#include <winternl.h>
#include <winioctl.h>
#include <heapapi.h>
#include <intrin.h>
#include <ntstatus.h>
#include <d3d.h>
#include <d3d11.h>

#pragma warning(pop)

// Macros
#define INLINE      inline
#define FORCEINLINE __forceinline

#define JOIN_IMPL(A, B) A##B
#define JOIN(A, B)      JOIN_IMPL(A, B)

#define FIELD_PAD(Size) uint8_t JOIN(__pad, __COUNTER__)[Size] = {}

#define FUNCTION _( __FUNCTION__ )

#define PAGE_SIZE 0x1000

// Use constexpr template instead of macro for safer max
template <typename T>
constexpr T MY_MAX(const T& a, const T& b) {
    return (a > b) ? a : b;
}
#include <unordered_map>
#include <string>

// Project includes
#include <assert.h>
#include <limits.h>
#include "Utils/o1heap.h"

static __forceinline unsigned long GetCurrentThreadIdRemake()
{
    const auto teb = reinterpret_cast<const uint8_t*>(__readgsqword(0x30));
    return *reinterpret_cast<const unsigned long*>(teb + 0x48);
}
inline HMODULE hModule = nullptr;

inline O1HeapInstance* gHeap = nullptr;
inline PVOID SafeMemcpy;
using SafeMemcpyFunc = void* (*)(void*, const void*, size_t);
inline SafeMemcpyFunc safe_memcpy;
#include "Utils/TidMap.h"

inline TidMap GTidMap;

#include "winapi/singleton.h"
#include "utils/xorstr.h"
#include "utils/lazy_importer.h"
#include "utils/memory.h"
#include "utils/stack.h"
#include "utils/hash.h"
#include "winapi/crt.h"
#include "StackSpoof/utils.h"
#include "stackspoof/builder.h"
#include "utils/detail.h"
#include "utils/cbuffer.h"
#include "utils/json.h"
#include "utils/debugconsole.h"
#include "Net/mutex/smutex.hpp"
#include "Net/config.h"
#include "Net/net.h"
#include "Net/data.h"
#include "Net/miniz.h"
#include "Net/offsets.h"
#include "Net/reader.h"
#include "Net/ConfigManager.h"
#include "Net/steam_session.h"
#include "Net/writer.h"
#include "Utils/aes.hpp"


#include "Il2Cpp/il2cpp_defs.h"
#include "Il2Cpp/Il2CppNew.h"
#include "Il2Cpp/Il2Cpp.h"
#include "Il2Cpp/Offsets.h"
#include "SDK/Hidden.h"
#include "utils/math.h"
#include "SDK/SDKIncludes.h"
#include "SDK/AssetBytes.h"
#include "Renderer/ImGui/imgui.h"
#include "Renderer/ImGui/imgui_internal.h"
#include "Renderer/ImGui/Color.h"

//#define ILCall(RETURN, CLASS_NAME, METHOD_NAME, NAMESPACE_NAME,ARGS_NAME, ...) \
 //  return g_cached_sdk->Call<RETURN>(_(NAMESPACE_NAME), _(CLASS_NAME), _(METHOD_NAME), ARGS_NAME, ##__VA_ARGS__)
#define ILCall(RETURN, CALL_CONVENTION, CLASS_NAME, METHOD_NAME, ARG_NUMBER, NAMESPACE_NAME, ...) \
	static uintptr_t Method = 0; \
	if (!Method) Method = il2cpp::FindMethod(_(CLASS_NAME), _(METHOD_NAME), ARG_NUMBER, _(""), _(NAMESPACE_NAME)); \
	if (!Method) return il2cpp_detail::zero_default<RETURN>::get(); \
	uintptr_t _ilcall_active = Memory::read<uintptr_t>(Method); \
	if (!_ilcall_active) return il2cpp_detail::zero_default<RETURN>::get(); \
	auto _ilcall_fn = reinterpret_cast<CALL_CONVENTION>(_ilcall_active); \
	static auto func_info = detail::g_uwd_caller->generate(_ilcall_fn); \
	return detail::g_uwd_caller->call<RETURN>(&func_info, ##__VA_ARGS__);
inline uint64 caller_addr;

#include "SDK/CachedSDK.h"

#include "Core/Config.h"
#include "Core/Settings.h"

#include "Renderer/ImGui/UnityImGuiEnums.h"
#include "Renderer/ImGui/UnityImGui.h"
#include "Renderer/Menu/key_inputs.h"
#include "Renderer/Menu/Menu.h"

#include "Core/Core.h"
#include "Cache/Entities.h"
#include "Core/Combat/Combat.h"
#include "Cache/Cache.h"
#include "Drawing/DrawInventory.h"
#include "Drawing/MapRadar.h"
#include "Drawing/DrawVehicle.h"
#include "Drawing/DrawOres.h"
#include "Drawing/DrawCollectable.h"
#include "Drawing/DrawCorpses.h"
#include "Drawing/DrawPlayers.h"
#include "Drawing/Drawing.h"
#include "Hooks/Functions/AntiHack.h"
#include "Hooks/Functions/ProjectileHandler.h"
#include "Hooks/Functions/DebugCamera.h"
#include "hooks/Hooks.h"

inline bool IsIgnored( const std::string& steamID ) {
	if ( Core::AimbotIgnoreList.empty( ) )
		return false;

	return Core::AimbotIgnoreList.find( steamID ) != Core::AimbotIgnoreList.end( );
}