#include "pch.h"


bool BasePlayer::IsDead()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	return this->get_lifestate() == BaseCombatEntityLifeState::Dead;
}

bool BasePlayer::IsWounded()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	return this->get_playerFlags() & PlayerFlags::Wounded;
}

float BasePlayer::GetDesyncTimeRaw()
{
	float timeSinceLastTick = Time::GetRealtimeSinceStartup() - Core::LastSentTickTime;

	return std::max(timeSinceLastTick - Time::GetDeltaTime(), 0.f);
}

float BasePlayer::GetDesyncTimeClamped(float maxDesync)
{
	return std::min(GetDesyncTimeRaw(), maxDesync);
}

void ViewModel::Play(UnityString* str)
{
	using LocalP = BaseViewModel * (*)(void*, UnityString*, int);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("ViewModel"), _("Play"),_(""), 2, 1)));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info,this, str, 0);
}

BaseViewModel* BaseViewModel::Get()
{
	using LocalP = BaseViewModel*(*)();
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::BaseViewModel::GetActiveModel);
	if (!Memory::IsValidCheck(localPlayerFunc))
		return nullptr;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<BaseViewModel*>(&func_info);
}

bool BasePlayer::IsOnGround()
{
	if (!Memory::IsValidCheck(this))
		return false;

	if(Memory::IsValidCheck(this->get_movement()))
	{
		return Memory::read<float>(this->get_movement() + 0x54) > 0.5f;
	}

	if (!Memory::IsValidCheck(this->get_modelState()))
		return false;

	return this->get_modelState()->HasFlag(ModelStateFlag::OnGroundd);
}

bool BasePlayer::IsSwimming()
{
	if (!Memory::IsValidCheck(this))
		return false;

	if (!Memory::IsValidCheck(this->get_modelState()))
		return false;

	return this->get_modelState()->waterLevel() >= 0.65f;
}

bool BasePlayer::OnLadder()
{
	if (!Memory::IsValidCheck(this))
		return false;

	if (!Memory::IsValidCheck(this->get_modelState()))
		return false;

	return this->get_modelState()->HasFlag(ModelStateFlag::OnLadder) && this->FindTrigger(HASH_RUNTIME(_("TriggerLadder")));
}

bool BasePlayer::IsFriend()
{
	if (!Memory::IsValidCheck(this))
		return false;

	return ((this->get_currentTeam() == Core::LocalTeamID && Core::LocalTeamID != 0)
		|| IsIgnored(this->get_userIDString()->read_string()));
}

float BasePlayer::GetParentVelocityFloat()
{
	auto mounted = this->get_mounted();
	if (!Memory::IsValidCheck(mounted))
		return 0.f;

	auto parentEnt = Memory::read<BaseEntity*>(mounted + Offsets::BaseNetworkable::parentEntity);

	if (!Memory::IsValidCheck(parentEnt))
	{
		return 0.f;
	}

	const uint64_t klassHash = HASH_RUNTIME(parentEnt->GetClassName_());

	if (HASH_EQUAL2(klassHash, HASH_CTIME("AttackHelicopter")) || HASH_EQUAL2(klassHash, HASH_CTIME("Minicopter")) || HASH_EQUAL2(klassHash, HASH_CTIME("ScrapTransportHelicopter")))
	{
		return 34.f;
	}
	else if (HASH_EQUAL2(klassHash, HASH_CTIME("Bike")) || HASH_EQUAL2(klassHash, HASH_CTIME("MotorRowboat")) || HASH_EQUAL2(klassHash, HASH_CTIME("RHIB")))
	{
		return 25.f;
	}
	else if (HASH_EQUAL2(klassHash, HASH_CTIME("RidableHorse")) || HASH_EQUAL2(klassHash, HASH_CTIME("BaseRidableAnimal")))
	{
		return 10.f;
	}

	return 0.f;
}

void BasePlayer::SendClientTick()
{
	//ClientUpdateLocalPlayer
	using LocalP = void (*)(void*, int);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::BasePlayer::SendClientTick);
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, 0);
}

bool BasePlayer::IsSleeping()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	return this->get_playerFlags() & PlayerFlags::Sleeping;
}

HeldEntity* BasePlayer::GetHeldEntity()
{
	if (!Memory::IsValidCheck(this))
		return {};

	ILCallOffset(HeldEntity*, HeldEntity * (*)(BasePlayer*), Offsets::BasePlayer::GetHeldEntity, this);
}

Transform* BasePlayer::GetParented()
{
	if (!Memory::IsValidCheck(this))
		return nullptr;

	auto transform = this->GetTransform();
	if (!Memory::IsValidCheck(transform))
		return nullptr;

	Transform* Parent = transform->GetParent();
	if (!Memory::IsValidCheck(transform))
		return Parent;

	return Parent;
}

Transform* BasePlayer::GetBoneTransform(int bone) {
	if (!Memory::IsValidCheck(this))
		return {};

	const auto& model = this->model();
	if (!Memory::IsValidCheck(model))
		return { };

	const auto& bone_transforms = model->boneTransforms();
	if (!Memory::IsValidCheck(bone_transforms))
		return { };

	return bone_transforms->Get(bone);
}
void BasePlayer::OnLand(float land)
{
	ILCall(void, void(*)(void*, float), "BasePlayer", "OnLand", 1, "UnityEngine", this, land);
}
//PlayerItem* PlayerBelt::GetActiveItem()
//{
//	if (!Memory::IsValidCheck(this))
//		return {};
//
//	ILCallOffset(PlayerItem*, PlayerItem * (*)(PlayerBelt*), Offsets::PlayerBelt::GetActiveItem, this);
//}

bool BasePlayer::IsNpc2(const void* object)
{
	static const uintptr_t klass = il2cpp::FindClass(_("ScientistNPC2"), _("Rust.Ai.Gen2"));
	return klass && Memory::IsValidCheck(const_cast<void*>(object)) && Memory::read<uintptr_t>(reinterpret_cast<uintptr_t>(object)) == klass;
}

PlayerEyes* BasePlayer::GetEyes()
{
	if (IsNpc2(this))
		return nullptr;
	if (!Memory::IsValidCheck(this))
		return {};

	return (PlayerEyes*)Hidden::Resolve(Memory::read<uint64_t>(reinterpret_cast<uint64_t>(this) + Offsets::Field::BasePlayer_eyes), Hidden::Eyes);
}

uintptr_t BasePlayer::GetInventory()
{
	if (IsNpc2(this))
		return 0;
	if (!Memory::IsValidCheck(this))
		return {};

	return (uintptr_t)Hidden::Resolve(Memory::read<uint64_t>(reinterpret_cast<uint64_t>(this) + Offsets::Field::BasePlayer_inventory), Hidden::Inventory);
}


float BasePlayer::GetPlayerSpeedMaximum( bool flyhackActive )
{
	auto* modelState = this->get_modelState( );

	float mult = 1.f;

	mult -= this->get_clothingMoveSpeedReduction( );

	if ( modelState->waterLevel( ) >= 0.675f )
		mult += this->get_clothingWaterSpeedBonus( );

	float ducking = ( modelState->HasFlag( ModelStateFlag::Ducked ) || ( modelState->waterLevel( ) >= 0.675f && !flyhackActive ) );

	Vector3 vec1 = { 2.8f, 5.5f, 1.f };
	Vector3 vec2 = { vec1.Lerp( ), 1.7f, ducking };

	return vec2.Lerp( ) * mult;
}

Vector3 BasePlayer::GetSize(bool ducked)
{
	if (ducked)
	{
		return Vector3(1.f, 1.1f, 1.f);
	}
	return Vector3(1.f, 1.8f, 1.f);
}

Vector3 BasePlayer::GetOffset(bool ducked)
{
	if (ducked)
	{
		return Vector3(0.f, 0.55f, 0.f);
	}
	return Vector3(0.f, 0.9f, 0.f);
}

Bounds BasePlayer::GetBoundsz(bool ducked)
{
	if (!Memory::IsValidCheck(this))
		return Bounds();

	return Bounds(this->GetTransform()->GetPosition() + this->GetOffset(ducked), this->GetSize(ducked));
}
struct bone_t {
	Vector3 screen;
	int8_t     index;
	bool       on_screen;
	Vector3 world_position;
	bool visible;
};
Transform* BasePlayer::GetBone(bool vischeck, Vector3 from)
{
	std::array<bone_t, 10> bones = {
						bone_t{ Vector3{}, 2, false, Vector3{}, false },  // l_hip
						bone_t{ Vector3{}, 5, false, Vector3{}, false },  // l_toe
						bone_t{ Vector3{}, 25, false, Vector3{}, false }, // l_forearm
						bone_t{ Vector3{}, 26, false, Vector3{}, false }, // l_hand
						bone_t{ Vector3{}, 48, false, Vector3{}, false }, // jaw
						bone_t{ Vector3{}, 1, false, Vector3{}, false },  // pelvis
						bone_t{ Vector3{}, 15, false, Vector3{}, false }, // r_foot
						bone_t{ Vector3{}, 14, false, Vector3{}, false }, // r_knee
						bone_t{ Vector3{}, 56, false, Vector3{}, false }, // r_forearm
						bone_t{ Vector3{}, 57, false, Vector3{}, false }, // r_hand
	};
	return nullptr;
}