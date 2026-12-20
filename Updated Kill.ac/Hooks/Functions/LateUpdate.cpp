#include "pch.h"
inline TimeAverageValueData RPC_Counter3 = { 0, 0, 0 };

void ctor(uintptr_t instance)
{
	ILCall(void, void (*)(uintptr_t), "%15e7341b487faf542fb79d90074d36e5eefbf255", ".ctor", 0, "", instance);
}

void update(uintptr_t instance)
{
	ILCall(void, void (*)(uintptr_t), "%15e7341b487faf542fb79d90074d36e5eefbf255", "Update", 0, "", instance);
}

float MaxMeleeDist(BasePlayer* local, BaseMelee* melee, bool hren) {

	if (!local || !melee)
		return 0.f;

	float desyncTime = std::max(Time::GetTime() - Core::LastSentTickTime - 0.03125f, 0.f);
	float res = 0.1f + desyncTime * 5.5f;
	if (hren) {
		res += 1.5f * melee->get_maxDistance();
	}
	return std::max(res, 0.05f);
}

inline Vector2 CalcAngle(const Vector3& src, const Vector3& dst)
{
	Vector3 dir = src - dst;

	float hyp = std::sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
	float nigga = std::roundf(dir.y);

	if (hyp != hyp)
		hyp = std::sqrtf(dir.x * dir.x + nigga * nigga);

	double x = RAD2DEG(std::asinf(dir.y / hyp));
	double y = RAD2DEG(-std::atan2f(dir.x, -dir.z));

	return Vector2{ static_cast<float>(x), static_cast<float>(y) };
}
float clamp011(float f, float min, float max) {

	return f < min ? min : f > max ? max : f;
}
// the game's own debug sphere, as Novacaine draws it
static void DrawSphere(Vector3 a, float radius, CColor c, float duration, bool depthTest, bool flag)
{
	using Fn = void(*)(Vector3, float, CColor, float, bool, bool);
	ILCallOffset(void, Fn, Offsets::DDraw::Sphere, &a, radius, &c, duration, depthTest, flag, nullptr, nullptr);
}

static void DrawLine(Vector3 a, Vector3 b, CColor c, float duration, bool depthTest, bool flag)
{
	using Fn = void(*)(Vector3, Vector3, CColor, float, bool, bool);
	ILCallOffset(void, Fn, Offsets::DDraw::Line, &a, &b, &c, duration, depthTest, flag, nullptr, nullptr);
}

void Hooks::LateUpdate(uintptr_t _This)
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake();
	TidMap_Enter(&GTidMap, CurrentThreadId);
#endif
	using FunctionPointer = void(*)(uintptr_t);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Hooks::LateUpdatehk.get_original());
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);

	if (!Core::IsConnected)
	{
		return detail::g_uwd_caller->call<void>(&func_info, _This);;
	}

	if (!Memory::IsValidCheck(Core::LocalPlayer))
	{
//#ifndef DEBUG
//		TidMap_Leave(&GTidMap, CurrentThreadId);
//#endif
		return detail::g_uwd_caller->call<void>(&func_info, _This);;
	}


	if (Settings::Combat::BulletTeleport && Settings::Combat::ShowBulletTeleportRadius &&
		Core::Target.IsValid() && Memory::IsValidCheck(Core::Target.TargetPlayer))
	{
		const Vector3 chest = Core::Target.TargetPlayer->GetTransform()->GetPosition() + Vector3(0.f, 0.9f, 0.f);
		// the game only draws these for an admin, so the flag is borrowed for the one call
		const int flags = Core::LocalPlayer->get_playerFlags();
		Core::LocalPlayer->set_playerFlags(flags | PlayerFlags::IsAdmin);
		DrawSphere(chest, btp_reach, Settings::Combat::BulletTPColor.value, 0.01f, false, true);
		Core::LocalPlayer->set_playerFlags(flags);
	}

	// the game's own lines for the bullet tracers (style 1 is DDraw, 2 is both)
	if (Settings::Combat::BulletTracers && Settings::Combat::TracerStyle != 0)
	{
		const float oldest = Time::GetRealtimeSinceStartup() - Settings::Combat::TracerTime;
		const int flags = Core::LocalPlayer->get_playerFlags();
		Core::LocalPlayer->set_playerFlags(flags | PlayerFlags::IsAdmin); // as for the sphere
		for (const ShotTracer& shot : Core::Tracers)
			if (shot.updated >= oldest)
				for (size_t i = 1; i < shot.points.size(); ++i)
					DrawLine(shot.points[i - 1], shot.points[i], Settings::Combat::TracerColor.value, 0.01f, false, true);
		Core::LocalPlayer->set_playerFlags(flags);
	}

	static auto mapInterfaceKlass = il2cpp::FindClass(_("MapInterface"), _(""));

	auto mapInterfaceKlass_s = Memory::read<uintptr_t>(mapInterfaceKlass + 0xb8);
	isMapOpen = Memory::read<bool>(mapInterfaceKlass_s + 0x0);

	//if (Input::GetKey(KeyCode::f) && Core::Target.IsValid())
	//{
	//	Core::Target.TargetPlayer->ServerRPC("RPC_WantsDismount");
	//}
	if (Settings::Combat::CopyTargetSteamID && Settings::Combat::CopyTargetSteamIDKey.value.Active() && Core::Target.IsValid())
	{
		using FunctionPointer = void(*)(UnityString*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("GUIUtility"), _("set_systemCopyBuffer"), 1, _(""), _("UnityEngine"))));
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);

		detail::g_uwd_caller->call<void>(&func_info, Core::Target.TargetPlayer->get_userIDString());
	}

	static float DefaultAspect = 0;
	if (!DefaultAspect)
		DefaultAspect = abs(Core::MainCamera->get_aspect());

	if (Settings::Local::AspectRatioChanger)
	{
		Core::MainCamera->set_aspect(Settings::Local::AspectRatio);
	}
	else if (DefaultAspect && !Settings::Local::AspectRatioChanger)
	{
		Core::MainCamera->set_aspect(DefaultAspect);
	}

	if (Settings::Local::LootThruWall && Settings::Local::LootThruWallKey.value.Active())
	{
		static float send_time = Time::GetRealtimeSinceStartup();
		float current_time = Time::GetRealtimeSinceStartup();

		bool HasDownloaded = false;

		if (current_time - send_time > 0.5f)
		{
			for (const auto& playerCache : Cache::corpses) {
				const auto& playerEntity = playerCache.entity;
				if (!Memory::IsValidCheck(playerEntity))
					continue;

				if (playerCache.distance > 4.f)
					continue;

				playerCache.entity->ServerRPC(_("RPC_LootCorpse"));
			}

			send_time = current_time;
		}
	}

	BaseProjectile* Weapon = reinterpret_cast<BaseProjectile*>(Core::LocalPlayer->GetHeldEntity());
	if (Memory::IsValidCheck(Weapon))
	{
	
		auto hash = HASH_RUNTIME(Weapon->GetClassName_());
		if (hash == HASH_RUNTIME(_("BaseProjectile")) || hash == HASH_RUNTIME(_("FlintStrikeWeapon")) || hash == HASH_RUNTIME(_("BowWeapon")) || hash == HASH_RUNTIME(_("CompoundBowWeapon")) || hash == HASH_RUNTIME(_("CrossbowWeapon")))
		{

			if (Settings::Combat::MemoryAimbot &&
				Settings::Combat::MemoryAimbotKey.value.Active() &&
				Core::Target.IsValid() &&
				Core::Target.IsVisible(Core::LocalPlayer->GetEyes()->GetPosition())
				&& !Core::Target.TargetPlayer->IsFriend())
			{
				auto lp = Core::LocalPlayer;
				auto eyes = lp->GetEyes();
				auto localPos = eyes->GetPosition();

				// Predict target position using your prediction system
				PredictionData res = Combat::PredictionNew(localPos, Core::Target.WorldPosition, PredictionDatas::avgVel, 0.125f, 0.f);

				// Use predicted position if valid, otherwise fallback to raw position
				Vector3 targetPos = res.possible ? res.outVelocity + Core::Target.WorldPosition : Core::Target.WorldPosition;

				// Calculate the desired aim angle using world-space positions
				Vector2 aimAngle = CalcAngle(localPos, targetPos);

				// Validate angle
				if (!aimAngle.IsValid())
					return;

				// Clamp pitch to avoid over-aiming up/down
				aimAngle.x = clamp011(aimAngle.x, -89.f, 89.f);

				// Apply smoothing if enabled
				Vector2 currentAngles = lp->get_input()->get_bodyAngles();
				if (Settings::Combat::AimSmooth.value)
				{
					float smooth = std::max(1.f, Settings::Combat::AimSmooth.value); // avoid divide by 0

					Vector2 delta = aimAngle - currentAngles;

					// Normalize yaw difference
					if (delta.y > 180.f) delta.y -= 360.f;
					if (delta.y < -180.f) delta.y += 360.f;

					// divide delta by smoothing factor
					delta /= smooth;

					aimAngle = currentAngles + delta;
				}

				// Clamp pitch again just in case
				aimAngle.x = clamp011(aimAngle.x, -89.f, 89.f);

				// Final safety checks before setting angle
				if (!aimAngle.empty() && aimAngle.IsValid())
				{
					lp->get_input()->set_bodyAngles(aimAngle);
				}
			}
		

			Weapon->SilentReload();
		}

		if (hash == HASH_RUNTIME(_("BaseProjectile")))
		{
			if (const auto recoilProperties = Weapon->get_recoil())
			{
				auto override = recoilProperties->newRecoilOverride();

				if (override)
				{
					auto& cachedRecoilProperties = RecoilMap[(uintptr_t)override];

					if (!cachedRecoilProperties.Filled)
					{
						cachedRecoilProperties.recoilPitchMin = override->get_recoilPitchMin();
						cachedRecoilProperties.recoilPitchMax = override->get_recoilPitchMax();
						cachedRecoilProperties.recoilYawMin = override->get_recoilYawMin();
						cachedRecoilProperties.recoilYawMax = override->get_recoilYawMax();
						//cachedRecoilProperties.automatic = HeldWeapon->automatic();
						//cachedRecoilProperties.fireRate = HeldWeapon->GetRepeatDelay();
						cachedRecoilProperties.Filled = true;
					}

					override->set_recoilPitchMin(cachedRecoilProperties.recoilPitchMin * Settings::Weapon::RecoilAmount / 100.f);
					override->set_recoilPitchMax(cachedRecoilProperties.recoilPitchMax * Settings::Weapon::RecoilAmount / 100.f);
					override->set_recoilYawMin(cachedRecoilProperties.recoilYawMin * Settings::Weapon::RecoilAmount / 100.f);
					override->set_recoilYawMax(cachedRecoilProperties.recoilYawMin * Settings::Weapon::RecoilAmount / 100.f);
				}
				else
				{
					auto& cachedRecoilProperties = RecoilMap[(uintptr_t)recoilProperties];

					if (!cachedRecoilProperties.Filled)
					{
						cachedRecoilProperties.recoilPitchMin = recoilProperties->get_recoilPitchMin();
						cachedRecoilProperties.recoilPitchMax = recoilProperties->get_recoilPitchMax();
						cachedRecoilProperties.recoilYawMin = recoilProperties->get_recoilYawMin();
						cachedRecoilProperties.recoilYawMax = recoilProperties->get_recoilYawMax();
						//cachedRecoilProperties.automatic = HeldWeapon->automatic();
						//cachedRecoilProperties.fireRate = HeldWeapon->GetRepeatDelay();
						cachedRecoilProperties.Filled = true;
					}

					recoilProperties->set_recoilPitchMin(cachedRecoilProperties.recoilPitchMin * Settings::Weapon::RecoilAmount / 100.f);
					recoilProperties->set_recoilPitchMax(cachedRecoilProperties.recoilPitchMax * Settings::Weapon::RecoilAmount / 100.f);
					recoilProperties->set_recoilYawMin(cachedRecoilProperties.recoilYawMin * Settings::Weapon::RecoilAmount / 100.f);
					recoilProperties->set_recoilYawMax(cachedRecoilProperties.recoilYawMin * Settings::Weapon::RecoilAmount / 100.f);
					/**reinterpret_cast<float*>(recoilProperties + 0x20) = cachedRecoilProperties.recoilPitchMin * Settings::Weapon::RecoilAmount / 100.f;
					*reinterpret_cast<float*>(recoilProperties + 0x24) = cachedRecoilProperties.recoilPitchMax * Settings::Weapon::RecoilAmount / 100.f;

					*reinterpret_cast<float*>(recoilProperties + 0x18) = cachedRecoilProperties.recoilYawMin * Settings::Weapon::RecoilAmount / 100.f;
					*reinterpret_cast<float*>(recoilProperties + 0x1C) = cachedRecoilProperties.recoilYawMax * Settings::Weapon::RecoilAmount / 100.f;*/
				}

				//recoilProperties->set_recoilPitchMin(cachedRecoilProperties.recoilPitchMin * Settings::Weapon::RecoilAmount / 100.f);
				//recoilProperties->set_recoilPitchMax(cachedRecoilProperties.recoilPitchMax * Settings::Weapon::RecoilAmount / 100.f);
				//recoilProperties->set_recoilYawMin(cachedRecoilProperties.recoilYawMin * Settings::Weapon::RecoilAmount / 100.f);
				//recoilProperties->set_recoilYawMax(cachedRecoilProperties.recoilYawMin * Settings::Weapon::RecoilAmount / 100.f);
			}

		}
		
		//CheckWaterShit();
		//if (hash == HASH_RUNTIME("ThrownWeapon"))
		//{
		//	//bool canthrow = Memory::read<bool>((uintptr_t)Weapon + 0x32A);

		//	//Log("\n canThrowAsEntity : %d", canthrow);

		//	if (Input::GetKey(KeyCode::z))
		//	{
		//		//Vector3 arg = Core::LocalPlayer->GetEyes()->GetPosition() + Core::LocalPlayer->GetEyes()->BodyForward() * 0.25f;
		//		//0x279E9D0
		//		using LocalP = void(*)(void*, int, uintptr_t, UnityString*, Vector3, Vector3, float);
		//		static LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + 0x27F4DA0);
		//		//	if (!Memory::IsValidCheck(localPlayerFunc))
		//			//	return;

		//		static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

		//		detail::g_uwd_caller->call<void>(&func_info, Weapon, 0, 0, UnityString::New(_("DoThrow")), &Core::LocalPlayer->GetEyes()->GetPosition(), &Core::LocalPlayer->GetEyes()->BodyForward(), 1.0);//bodyforward);

		//	}
		//}

		if (Settings::Combat::SilentMelee && Settings::Combat::SilentMeleeKey.value.Active())
		{
			if (hash == HASH_RUNTIME(_("BaseMelee")))
			{
				static float send_time = Time::GetRealtimeSinceStartup();
				float current_time = Time::GetRealtimeSinceStartup();

				if (current_time - send_time > 0.2f)
				{
					for (const auto& playerCache : Cache::players)
					{
						const auto& player = playerCache.entity;
						if (!Memory::IsValidCheck(player))
							continue;

						if (player->IsSleeping() || player->IsFriend()/* || player->CheckFriend()*/)
							continue;


						auto pos = player->GetBoneTransform(BoneList::head)->GetPosition();
						Vector3 closest_entity = Core::LocalPlayer->ClosestPoint(pos);
						Vector3 closest_local = player->ClosestPoint(closest_entity);
						if (!closest_entity.IsValid() || !closest_local.IsValid())
							continue;

						float disttoentity = MaxMeleeDist(Core::LocalPlayer, (BaseMelee*)Weapon, false);
						float distfromlocal = MaxMeleeDist(Core::LocalPlayer, (BaseMelee*)Weapon, true);

						float maxdist = distfromlocal + disttoentity;
						float realdist = (closest_local - closest_entity).length();

						if (realdist > maxdist)
							continue;

						if (closest_entity.Distance(pos) > maxdist)
							continue;

						reinterpret_cast<BaseMelee*>(Weapon)->MeleeAttack(Core::LocalPlayer, player, Core::LocalPlayer->GetEyes()->GetPosition(), player->GetBoneTransform(BoneList::head), player->GetBoneTransform(BoneList::head)->GetPosition(), true);

					}
					send_time = current_time;
				}
			}
		}
		

		if (Settings::Weapon::InstantEoka)
		{
			if (hash == HASH_RUNTIME(_("FlintStrikeWeapon")))
			{
				reinterpret_cast<FlintStrikeWeapon*>(Weapon)->set_successFraction(1.f);
			}
		}

		if(Settings::Combat::DoubleTap && Settings::Combat::DoubleTapKey.value.Active() && Settings::Combat::Aimbot && Settings::Combat::AimbotKey.value.Active())
		{
			if (Core::Target.IsValid() && Core::Target.IsVisible(Core::LocalPlayer->GetEyes()->GetPosition()))
			{
				if (hash == HASH_RUNTIME(_("BaseProjectile")))
				{
					Manual = true;
					const auto primaryMagazine = Weapon->primaryMagazine();
					if (Memory::IsValidCheck(primaryMagazine) && !Weapon->HasAttackCooldown() && !Weapon->HasReloadCooldown())
					{
						if (primaryMagazine->get_contents() > 0)
						{
							float maxpacketsperSECOND = 4;
							if (RPC_Counter3.Calculate() <= maxpacketsperSECOND)
							{
								Weapon->ShootMultiple();
								RPC_Counter3.Increment();
							}
						}
						else
							RPC_Counter3.Reset();
					}
					else
						RPC_Counter3.Reset();
				}
				else
				{
					RPC_Counter3.Reset();
				}
			}
			else
			{
				RPC_Counter3.Reset();
			}
		}
		else
			RPC_Counter3.Reset();

		static int originalButtons = 0;
		static bool isShooting = false;

		if (Settings::Combat::AutoShoot && Settings::Combat::AutoShootKey.value.Active() &&
			Settings::Combat::Aimbot && Settings::Combat::AimbotKey.value.Active())
		{
			if (Core::Target.IsValid())
			{
				if (hash == HASH_RUNTIME(_("BaseProjectile")) || hash == HASH_RUNTIME(_("FlintStrikeWeapon")) ||
					hash == HASH_RUNTIME(_("BowWeapon")) || hash == HASH_RUNTIME(_("CompoundBowWeapon")) ||
					hash == HASH_RUNTIME(_("CrossbowWeapon")) || hash == HASH_RUNTIME(_("BaseMelee")))
				{
					if (Core::Target.IsVisible(Core::LocalPlayer->GetEyes()->GetPosition()) && Combat::CanSimulateTarget())
					{
						//auto input = Core::LocalPlayer->get_input();
						//if (Memory::IsValidCheck(input)) {
						//	auto state = Memory::read<uintptr_t>(input + Offsets::PlayerInput::State);
						//	if (Memory::IsValidCheck(state)) {
						//		auto current = Memory::read<uintptr_t>(state + Offsets::PlayerInput::CurrentState);
						//		if (Memory::IsValidCheck(current)) {

						//			int buttons = Memory::read<int>(current + Offsets::PlayerInput::CurrentStateButtons);

						//			if (!isShooting) {
						//				// store the original buttons before overwriting
						//				originalButtons = buttons;
						//				isShooting = true;
						//			}

						//			// set fire bit
						//			buttons |= 1024;
						//			Memory::write<int>(current + Offsets::PlayerInput::CurrentStateButtons, buttons);
						//		}
						//	}
						//}

						Weapon->Shoot();
					}
				}
			}
		}
		//else if (isShooting)
		//{
		//	// restore original state once keys are no longer active
		//	auto input = Core::LocalPlayer->get_input();
		//	if (Memory::IsValidCheck(input)) {
		//		auto state = Memory::read<uintptr_t>(input + Offsets::PlayerInput::State);
		//		if (Memory::IsValidCheck(state)) {
		//			auto current = Memory::read<uintptr_t>(state + Offsets::PlayerInput::CurrentState);
		//			if (Memory::IsValidCheck(current)) {
		//				Memory::write<int>(current + Offsets::PlayerInput::CurrentStateButtons, originalButtons);
		//			}
		//		}
		//	}
		//	isShooting = false;
		//}

	}

	detail::g_uwd_caller->call<void>(&func_info, _This);
#ifndef DEBUG
	TidMap_Leave(&GTidMap, CurrentThreadId);
#endif
}