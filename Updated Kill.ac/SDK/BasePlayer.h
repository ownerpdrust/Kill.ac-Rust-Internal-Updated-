#pragma once
//
//class PlayerInput3 {
//public:
//	//OFFSET_FIELD(Offsets::PlayerInput::CurrentStateButtons, buttons, int);
//	OFFSET_FIELD2("%64c98ce287e60a9ba556a68ce0bcfdbc08334532", "%e6134d63d811d6df1474b5666d5e55d171836cdc", "", buttons, int);
//};
//
//class PlayerInput2 {
//public:
//	//OFFSET_FIELD(Offsets::PlayerInput::CurrentState, _a3, PlayerInput3*);
//	OFFSET_FIELD2("%23f3ea3152c22afd7b001493eb5854308c2227e2", "%1279744c6fdd1ea1f46e3010c69ad6952ae63ca0", "", _a3, PlayerInput3*);
//	OFFSET_FIELD2("%23f3ea3152c22afd7b001493eb5854308c2227e2", "%2e477ac65fd0e2d27f8b9eea02b352b14a50267f", "", SwallowedButtons, int);
//
//};
//
class PlayerInput {
public:
	OFFSET_FIELD(
		
		
		50, bodyAngles, Vector2);
	//OFFSET_FIELD2("PlayerInput", "%a896f6c58868d8aa61615b01f4621053d22cb4e5", "", _a2, PlayerInput2*);

};

class BowWeapon {
public:
	//protected bool attackReady;
	OFFSET_FIELD(0x4e0, attackReady, bool);

	void TryBowReload();
};

class BaseMountable : public BaseCombatEntity {
public:
	OFFSET_FIELD2("BaseMountable", "eyePositionOverride", "", eyePositionOverride, Transform*);

};

class ViewModel {
public:
	void Play(UnityString* str);
};

class BaseViewModel : public ViewModel {
public:
	static BaseViewModel* Get();
};
class PlayerItem;

class PlayerBelt {
public:
	PlayerItem* GetActiveItem();
};

class BasePlayer : public BaseCombatEntity {
public:
	OFFSET_FIELD(Offsets::BasePlayer::displayName, displayName, UnityString*);
	OFFSET_FIELD(Offsets::BasePlayer::userID, userID, unsigned int);
	OFFSET_FIELD(Offsets::BasePlayer::modelState, modelState, ModelState*);
	OFFSET_FIELD(Offsets::BasePlayer::input, input, PlayerInput*);
	OFFSET_FIELD(Offsets::BasePlayer::movement, movement, PlayerWalkMovement*);
	OFFSET_FIELD(Offsets::BasePlayer::mounted, mounted, uintptr_t);
	OFFSET_FIELD(Offsets::BasePlayer::playerModel, playerModle, PlayerModel*);
	/*OFFSET_FIELD(Offsets::BasePlayer::ContainerBelt, ContainerBelt, PlayerBelt*);*/

	//public string %
	//OFFSET_FIELD(0x478, userIDString, UnityString*);
	OFFSET_FIELD(Offsets::BasePlayer::userIDString, userIDString, UnityString*);

	OFFSET_FIELD(Offsets::Field::BasePlayer_playerFlags, playerFlags, int);
	OFFSET_FIELD(Offsets::Field::BasePlayer_currentTeam, currentTeam, int);
	OFFSET_FIELD(Offsets::Field::BasePlayer_clothingMoveSpeedReduction, clothingMoveSpeedReduction, float);
	OFFSET_FIELD(Offsets::Field::BasePlayer_clothingWaterSpeedBonus, clothingWaterSpeedBonus, float);
    OFFSET_FIELD(Offsets::BasePlayer::maxProjectileID, maxProjectileID, int); //Offsets::BasePlayer::maxProjectileID

	uintptr_t GetInventory();
	Transform* GetBoneTransform(int bone);
	HeldEntity* GetHeldEntity();
	// the newer scientists are not players: reading one as a player crashes
	static bool IsNpc2(const void* object);
	PlayerEyes* GetEyes();
	void SendClientTick();
	bool IsFriend();
	uintptr_t GetMounted2();
	Vector3 GetSize(bool ducked);
	Vector3 GetOffset(bool ducked);
	Bounds GetBoundsz(bool ducked);
	BaseMountable* GetMounted();
	float GetParentVelocityFloat();
	float GetDesyncTimeRaw();
	float GetDesyncTimeClamped(float maxDesync = 0.74f);
	//functions
	void OnLand(float land);

	bool IsDead();
	bool IsWounded();
	bool IsSleeping();
	bool OnLadder();
	bool IsSwimming();
	bool IsOnGround();
	float GetPlayerSpeedMaximum(bool flyhackActive);
	Transform* GetParented();
	Transform* GetBone(bool vischeck = false, Vector3 from = Vector3::Zero());
};