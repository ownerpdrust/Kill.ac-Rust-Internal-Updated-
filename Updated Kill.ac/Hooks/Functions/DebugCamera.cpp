#include "pch.h"
namespace DebugCamera
{
	bool isDebugCameraEnabled = false;
	static Object* debugCamera = nullptr;
}

void DebugCamera::Reset()
{
	debugCamera = nullptr;
	isDebugCameraEnabled = false;
}

// spawns the game's debug camera prefab and keeps it, so the same key can destroy it again
void DebugCamera::DebugCam()
{
	if (!Core::IsConnected || !Settings::Local::DebugCamera)
		return;

	if (!Input::GetKeyDown(Settings::Local::DebugCameraKey.value.key.buttonData.key) || Cursor::get_visible())
		return;

	// GameManager statics -> client
	const uint64_t klass = Memory::read<uint64_t>(m_game_assembly + Offsets::GameManager::GameManager_C);
	const uint64_t statics = Memory::IsValidCheck((void*)klass) ? Memory::read<uint64_t>(klass + Offsets::Field::Class_statics) : 0;
	const uint64_t client = Memory::IsValidCheck((void*)statics) ? Memory::read<uint64_t>(statics + Offsets::GameManager::GameManagerInstance) : 0;
	if (!Memory::IsValidCheck((void*)client))
		return;

	static const uintptr_t destroy = il2cpp::FindMethod_2(_("Object"), _("Destroy"), _("UnityEngine"), 1);
	if (!destroy)
		return;

	if (debugCamera && Object().IsNativeObjectAlive(debugCamera))
	{
		reinterpret_cast<void(*)(Object*, void*)>(Memory::read<uintptr_t>(destroy))(debugCamera, nullptr);
		debugCamera = nullptr;
		isDebugCameraEnabled = false;
	}
	else
	{
		// GameManager.CreatePrefab(string path, bool active)
		using CreatePrefab = Object*(*)(uint64_t, UnityString*, bool, void*);
		static auto create = reinterpret_cast<CreatePrefab>(m_game_assembly + Offsets::GameManager::CreatePrefab);
		static auto createInfo = detail::g_uwd_caller->generate(create);
		debugCamera = detail::g_uwd_caller->call<Object*>(&createInfo, client,
			UnityString::New(_("assets/bundled/prefabs/system/debug/debug_camera.prefab")), true, nullptr);
		isDebugCameraEnabled = debugCamera != nullptr;
	}

	static auto viewModeChanged = reinterpret_cast<void(*)(BasePlayer*)>(m_game_assembly + Offsets::Field::BasePlayer_OnViewModeChanged);
	static auto viewInfo = detail::g_uwd_caller->generate(viewModeChanged);
	detail::g_uwd_caller->call<void>(&viewInfo, Core::LocalPlayer);
}

void DebugCamera::DoDebugCameraFix(uintptr_t old, uintptr_t current)
{
	if (!Memory::IsValidCheck(Core::LocalPlayer))
		return;

	Memory::write<Vector3>(current + Offsets::PlayerTick::eyePos, Core::LocalPlayer->GetEyes()->GetPosition());
	if (Memory::IsValidCheck(old))
	{
		Memory::write<Vector3>((uintptr_t)old + Offsets::PlayerTick::eyePos, Core::LocalPlayer->GetEyes()->GetPosition());
	}
}