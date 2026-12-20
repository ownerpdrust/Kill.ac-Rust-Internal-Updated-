#include "pch.h"
#include "../../Drawing/RaidIcons.h"

class RenderSettings {
public:
//	ILCall(void, void(*)(void*, int), "Renderer", "set_reflectionProbeUsage", 1, "UnityEngine", this, type);


	static void set_defaultReflectionMode(int value)
	{
		ILCall(void, void(*)(int), "RenderSettings", "set_defaultReflectionMode", 1, "UnityEngine", value);
	}

	static void set_reflectionIntensity(float value)
	{
		ILCall(void, void(*)(float), "RenderSettings", "set_reflectionIntensity", 1, "UnityEngine", value);
	}

	static void set_skybox(Material* mat)
	{
		ILCall(void, void(*)(Material*), "RenderSettings", "set_skybox", 1, "UnityEngine", mat);

	}
};

bool IsEndPosVisible(const Vector3& start, const Vector3& end)
{
	RayCastHit hit;
	float distance = start.Distance(end);

	// Use same layers you used in SimulateProjectile
	int mask = (int)Layers::ProjectileLineOfSightCheck;

	// Raycast returns true if something is hit
	if (GamePhysics::Raycast(start, end - start, distance, mask, &hit))
	{
		// If the hit point is close to end, we can still treat it as visible
		return (hit.m_Point.Distance(end) < 0.05f);
	}

	return true; // No hit = visible
}

void DrawEndPosSphere()
{
	if (!Core::IsConnected || !Memory::IsValidCheck(Core::LocalPlayer))
		return;

	Vector3 worldPos = Core::EndPos;
	if (!worldPos.IsValid())
		return;
	auto eyePos = Core::LocalPlayer->GetEyes()->GetPosition();
	if (!IsEndPosVisible(eyePos, worldPos))
		return;

	Vector2 screenPos;
	if (!Core::MainCamera->WorldToScreen(worldPos, screenPos))
		return;

	const float radius = 0.3f; // world radius of the sphere
	const int segments = 36;   // smoothness

	ImDrawList* drawList = ImGui::GetBackgroundDrawList();

	for (int i = 0; i < segments; i++)
	{
		float theta1 = (float)i / (float)segments * 2.0f * IM_PI;
		float theta2 = (float)(i + 1) / (float)segments * 2.0f * IM_PI;

		Vector3 offset1 = Vector3(cosf(theta1) * radius, 0, sinf(theta1) * radius);
		Vector3 offset2 = Vector3(cosf(theta2) * radius, 0, sinf(theta2) * radius);

		Vector2 p1, p2;
		if (Core::MainCamera->WorldToScreen(worldPos + offset1, p1) && Core::MainCamera->WorldToScreen(worldPos + offset2, p2))
			drawList->AddLine(ImVec2(p1.x, p1.y), ImVec2(p2.x, p2.y), IM_COL32(0, 255, 0, 255));
	}

	// vertical circle (Y axis)
	for (int i = 0; i < segments; i++)
	{
		float theta1 = (float)i / (float)segments * 2.0f * IM_PI;
		float theta2 = (float)(i + 1) / (float)segments * 2.0f * IM_PI;

		Vector3 offset1 = Vector3(0, cosf(theta1) * radius, sinf(theta1) * radius);
		Vector3 offset2 = Vector3(0, cosf(theta2) * radius, sinf(theta2) * radius);

		Vector2 p1, p2;
		if (Core::MainCamera->WorldToScreen(worldPos + offset1, p1) && Core::MainCamera->WorldToScreen(worldPos + offset2, p2))
			drawList->AddLine(ImVec2(p1.x, p1.y), ImVec2(p2.x, p2.y), IM_COL32(0, 255, 0, 255));
	}
}
void Hooks::ClientLateUpdate(uintptr_t _This)
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake();
	TidMap_Enter(&GTidMap, CurrentThreadId);
#endif
	CallOriginalSafe(void, ClientLateUpdate, _This);

	//ConnectToPHP();
	static bool bundles_setup = false;

	if (!bundles_setup)
	{
		// as Novacaine: hold the bundle with a GC handle, and only count it done when it loaded
		if (!Memory::IsValidCheck(Core::MenuBundle) || !Object().IsNativeObjectAlive((Object*)Core::MenuBundle))
		{
			Core::MenuBundle = AssetBundle().LoadFromMemory(killac_bundle, sizeof(killac_bundle));
			if (Memory::IsValidCheck(Core::MenuBundle))
			{
				((Object*)Core::MenuBundle)->Keep();
				((Object*)Core::MenuBundle)->DontDestroyOnLoad();
			}
			else
				MenuFail("SetupAllBundles", __LINE__, "menu bundle did not load from memory");
		}
		// one bundle carries the menu and the chams
		Core::AetherChamsBundle = Core::MenuBundle;

		bundles_setup = Memory::IsValidCheck(Core::MenuBundle);
	}

	if (bundles_setup)
	{
		if (Memory::IsValidCheck(LocalPlayer::GetLocalPlayer()) && !Object().IsNativeObjectAlive((Object*)LocalPlayer::GetLocalPlayer()))
		{
			ChangeSky = false;
			Core::Clear();
		}

		static bool SetupImGui = false;

		if (!SetupImGui && Memory::IsValidCheck(Core::MenuBundle) && Memory::IsValidCheck(Core::AetherChamsBundle))
		{
			ImGui::CreateContext();
			Settings::manager::init();
			UnityImGui::SetupFonts();
			UnityImGui::InitImGuiUnity(Camera::GetMain());
			RaidIcons::InitializeIcons();
			Core::Assets->ClearAllCachedMemory();
			SetupImGui = true;
		}
	
		if (SetupImGui && Memory::IsValidCheck(Core::MenuBundle) && Memory::IsValidCheck(Core::AetherChamsBundle))
		{
			UnityImGui::ImGui_NewFrame(ImGui::GetIO());

			ImGui::NewFrame();
			ImGui::PushFont(fonts::esp);
			Drawing::DrawPlayers();

			if ( Settings::Combat::BulletTracers && Settings::Combat::TracerStyle != 1 && Memory::IsValidCheck( Core::MainCamera ) )
			{
				const float oldest = Time::GetRealtimeSinceStartup( ) - Settings::Combat::TracerTime;
				float* rgba = Settings::Combat::TracerColor.value.to_array( );
				const ImU32 color = ImColor( rgba[ 0 ], rgba[ 1 ], rgba[ 2 ], rgba[ 3 ] );
				for ( const ShotTracer& shot : Core::Tracers )
				{
					if ( shot.updated < oldest )
						continue;
					for ( size_t i = 1; i < shot.points.size( ); ++i )
					{
						Vector2 from, to;
						if ( Core::MainCamera->WorldToScreen( shot.points[ i - 1 ], from ) && Core::MainCamera->WorldToScreen( shot.points[ i ], to ) )
							ImGui::GetBackgroundDrawList( )->AddLine( { from.x, from.y }, { to.x, to.y }, color, 1.5f );
					}
				}
			}

			if ( Settings::Combat::FOVCircle )
			{
				ImGui::GetBackgroundDrawList( )->AddCircle( ImVec2( Screen::GetWidth( ) / 2.f, Screen::GetHeight( ) / 2.f ), Settings::Combat::AimbotFOV, *Settings::Combat::FOVCircleColor.value.ToImColor( ), 300, 1.7f );
			}

			ImGui::PopFont( );

			// ImGui::PushFont( fonts::defaultFont );

			GUI::Render();

			ImGui::EndFrame();
			ImGui::Render();

			UnityImGui::RenderCustomDrawData(ImGui::GetDrawData(), Camera::GetMain());
		}
	}

#ifndef DEBUG
	TidMap_Leave(&GTidMap, CurrentThreadId);
#endif
}

// the game counts who wants the cursor each frame and switches itself over in this Update.
// Ask for it the way its own menus do and let the game do the rest
void Hooks::CursorManagerUpdate( uintptr_t _This )
{
	if ( menu_open )
	{
		static const uintptr_t klass = il2cpp::FindClass( _( "CursorManager" ), _( "" ) );
		if ( const uintptr_t statics = klass ? Memory::read<uintptr_t>( klass + Offsets::Field::Class_statics ) : 0 )
			Memory::write<int>( statics, 1 ); // held open this frame; Update clears it again
	}

	reinterpret_cast< void( * )( uintptr_t ) >( Hooks::CursorManagerUpdatehk.get_original( ) )( _This );
}
