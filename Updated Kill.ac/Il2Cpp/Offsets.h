#define PROCESSATTACK_FUNCTIONNAME _("%564d9ac20ae9fa35b59dada497d4ed00c670b90c")
#define CLOSESTPOINT_NAME _("%19ee54ecda89a76190999fb77af277c2bbc3b379")
#define ISFULLYDEPLOYED _("%32aa6be6d56c88952a862a8b307b33664747e985")
#define ENTITYREF_CLASSNAME _("%80b04861164e7fe349e5419283deddcd1b403998")
#define PLAYERTICK_CLASSNAME _("%7b30d1612f0481534db1f2b2cfcfd5bd87e406e6")
#define WRITE_TO_STREAM_DELTA _("%55532a9fe9e58a3aead812988a74cf36ef53ce0b")
#define FACEPUNCH_RAKNET_CLIENT _("%e399ad4b50372ef63028f3288bb7653348ea9772")
#define ITEM_CLASSNAME _("%f7c78538ade372f85137e9bcb11f8336fee2de8a")
#define PROJECTILESHOOT_CLASSNAME _("%5cd0d4f277df0c7e7b84384cbcdb9792da4c2943")
#define PROJECTILEATTACK_CLASSNAME _("%4900c2f59e4d358b14fea5e44707991617d7a0f9")
#define MAX_PROJECTILE_ID _("%7a70e6d6447017a2d1096a3a1b48fb93161e0e88")
#define MODELSTATE_CLASSNAME _("%8f58c8713bc41459bc052078729e5cfcbb3e0516")
#define CLIENTINPUT_NAME _("%12a46d174f2de86b50271ed864d3d1c8fd1d801a")
#define GETAIMCONE_NAME _("%c1f96eeb21f0a99c0a0bf844ca9862548223d0ab")
#define PLAYERPROJECTILEUPDATE_CLASSNAME _("%743ec5d9d707527de8bdd3c0d3511deb3efffe12")
#define HITTEST_CLASSNAME _("%ae191b759becd0a6582ea45e3ed00b82e7f8ff02")

#define IS_CONNECTED0 _("%c656c0b4559ec50c953e554d1afd6acd882ce1a6")
#define IS_CONNECTED1 _("%8d4584cd21a395d68904e21fbea9f5ae07e7ee5b")
#define IS_CONNECTED2 _("%7df9fbb6b2ded49e5b3d3a8152ae9ffd2fc167fd")
#define IS_CONNECTED3 _("%ca0829ef89680353be0370fcc64bc7b4eb739d80")
#define IS_CONNECTED4 _("%a18973200f52f0e4f5e9bab7e9652a6f5fe49db7")
#define IS_CONNECTED5 _("%dc22ebbe8b97ca61783bd69cd2196e5d96290d88")
#define IS_CONNECTED6 _("%31bbd00679e0b491dcc929296f67f9e4a4451549")

namespace Offsets
{
    namespace Field
    {
        constexpr size_t PlayerProjectileAttack_WriteToStream = 0xDDB87B0;
        constexpr size_t Class_statics = 0xb8;
        constexpr size_t Icall_Time_get_timeScale = 0x1300D710;
        constexpr size_t BaseProjectile_reloadFractionDuration = 0x3F8;
        constexpr size_t BaseProjectile_reloadStartDuration = 0x3F4;
        constexpr size_t ServerRPC_String = 0x10DF0B0;
        constexpr size_t ShoreContext_boundsInvSize = 0x20;
        constexpr size_t ShoreContext_boundsMin = 0x8;
        constexpr size_t ShoreContext_distanceScale = 0x4;
        constexpr size_t ShoreContext_mapSize = 0x0;
        constexpr size_t ShoreContext_vectorsBuffer = 0x40;
        constexpr size_t TerrainHeightMap_normY = 0x80;
        constexpr size_t TerrainMap_res = 0x40;
        constexpr size_t TerrainMap_src = 0x48;
        constexpr size_t TerrainMeta_Collision = 0x488;
        constexpr size_t TerrainMeta_HeightMap = 0x110;
        constexpr size_t TerrainMeta_SplatMap = 0x398;
        constexpr size_t TerrainMeta_Texturing = 0x8d8;
        constexpr size_t TerrainMeta_TopologyMap = 0x7d8;
        constexpr size_t TerrainSplatMap_num = 0x7c;
        constexpr size_t TerrainTexturing_localShoreContext = 0xf8;
        constexpr size_t TerrainTexturing_shoreDistanceScale = 0x9c;
        constexpr size_t TerrainTexturing_shoreMapSize = 0x98;
        constexpr size_t TerrainTexturing_shoreVectorCtx = 0x98;
        constexpr size_t TerrainTexturing_shoreVectors = 0xd8;
        constexpr size_t TerrainTexturing_terrainSize = 0x90;
        constexpr size_t World_Static__size = 0xa8;
        constexpr size_t World_Static_staticFields = 0xb8;
        constexpr size_t ItemDefinition_iconSprite = 0x50;
        constexpr size_t PlayerWalkMovement_grounded = 0x5C;
        constexpr size_t PlayerWalkMovement_groundTime = 0x120;
        constexpr size_t PlayerWalkMovement_jumpTime = 0x128;
        constexpr size_t PlayerWalkMovement_landTime = 0x130;
        constexpr size_t StringPool_Get = 0x96C8400;
        constexpr size_t Poolable_prefabID = 0x28;
        constexpr size_t BaseViewModel_useViewModelCamera = 0x48;
        constexpr size_t AttackEntity_IsFullyDeployed = 0x8e1cf30;
        constexpr size_t BaseEntity_SendSignalBroadcast = 0x10d8060;
        constexpr size_t BaseMelee_ProcessAttack = 0x2b1fcb0;
        constexpr size_t BasePlayer_OnViewModeChanged = 0x3698ff0;
        constexpr size_t BaseProjectile_DidAttackClientside = 0x2181090;
        constexpr size_t BaseProjectile_DoAttack = 0x219e080;
        constexpr size_t BaseProjectile_GetAimCone = 0x21a4350;
        constexpr size_t BaseProjectile_ShotFired = 0x21a1ef0;
        constexpr size_t BaseProjectile_UpdateAmmoDisplay = 0x218efd0;
        constexpr size_t ItemIcon_RunTimedAction = 0x5e88e90;
        constexpr size_t Magazine_contents = 0x1c;
        constexpr size_t PlayerWalkMovement_TeleportTo = 0x1b53750;
        constexpr size_t ServerRPC_Vector3 = 0x1155f60;
        constexpr size_t Projectile_owner = 0x1E8;
        constexpr size_t AttackEntity_repeatDelay = 0x2f4;
        constexpr size_t BaseCombatEntity_lifestate = 0x2b0;
        constexpr size_t BaseEntity_bounds = 0x194;
        constexpr size_t BaseEntity_model = 0x1c0;
        constexpr size_t BaseMelee_attackRadius = 0x3ac;
        constexpr size_t BaseMelee_canThrowAsProjectile = 0x388;
        constexpr size_t BaseMelee_damageProperties = 0x390;
        constexpr size_t BaseMelee_maxDistance = 0x3a8;
        constexpr size_t BasePlayer_clothingMoveSpeedReduction = 0x848;
        constexpr size_t BasePlayer_clothingWaterSpeedBonus = 0x84c;
        constexpr size_t BasePlayer_currentTeam = 0x5a8;
        constexpr size_t BasePlayer_playerFlags = 0x758;
        constexpr size_t BaseProjectile_Magazine_ammoType = 0x20;
        constexpr size_t BaseProjectile_Magazine_capacity = 0x18;
        constexpr size_t BaseProjectile_Magazine_contents = 0x1c;
        constexpr size_t BaseProjectile_aimconeCurve = 0x418;
        constexpr size_t BaseProjectile_automatic = 0x3a0;
        constexpr size_t BaseProjectile_fractionalReload = 0x3f0;
        constexpr size_t BaseProjectile_primaryMagazine = 0x3e8;
        constexpr size_t BaseProjectile_projectileVelocityScale = 0x39c;
        constexpr size_t BaseProjectile_recoil = 0x410;
        constexpr size_t BaseProjectile_reloadTime = 0x3e0;
        constexpr size_t ItemDefinition_category = 0x58;
        constexpr size_t ItemDefinition_displayName = 0x40;
        constexpr size_t ItemDefinition_itemid = 0x20;
        constexpr size_t ItemModProjectile_projectileObject = 0x20;
        constexpr size_t ItemModProjectile_projectileSpread = 0x3c;
        constexpr size_t ItemModProjectile_projectileVelocity = 0x40;
        constexpr size_t ItemModProjectile_projectileVelocitySpread = 0x44;
        constexpr size_t Model_boneTransforms = 0x50;
        constexpr size_t Model_rootBone = 0x28;
        constexpr size_t PatrolHelicopter_weakspots = 0x2d8;
        constexpr size_t Projectile_drag = 0x34;
        constexpr size_t Projectile_gravityModifier = 0x38;
        constexpr size_t Projectile_initialDistance = 0x44;
        constexpr size_t Projectile_initialVelocity = 0x28;
        constexpr size_t Projectile_thickness = 0x3c;
        constexpr size_t RecoilProperties_newRecoilOverride = 0x80;
        constexpr size_t RecoilProperties_recoilPitchMax = 0x24;
        constexpr size_t RecoilProperties_recoilPitchMin = 0x20;
        constexpr size_t RecoilProperties_recoilYawMax = 0x1c;
        constexpr size_t RecoilProperties_recoilYawMin = 0x18;
        constexpr size_t TOD_CloudParameters_Brightness = 0x30;
        constexpr size_t TOD_CloudParameters_Size = 0x10;
        constexpr size_t TOD_DayParameters_AmbientMultiplier = 0x54;
        constexpr size_t TOD_DayParameters_LightIntensity = 0x48;
        constexpr size_t TOD_DayParameters_ReflectionMultiplier = 0x5c;
        constexpr size_t TOD_DayParameters_SkyColor = 0x28;
        constexpr size_t TOD_NightParameters_AmbientColor = 0x48;
        constexpr size_t TOD_NightParameters_AmbientMultiplier = 0x5c;
        constexpr size_t TOD_NightParameters_ReflectionMultiplier = 0x64;
        constexpr size_t TOD_Sky_Day = 0x58;
        constexpr size_t TOD_Sky_Night = 0x60;
        constexpr size_t TOD_Sky_Stars = 0x78;
        constexpr size_t TOD_StarParameters_Brightness = 0x14;
        constexpr size_t TOD_StarParameters_Size = 0x10;
        constexpr size_t BaseProjectile_LaunchProjectile = 0x2187200;
        constexpr size_t PlayerWalkMovement_ClientInput = 0x88FA710;
        constexpr size_t ItemIcon_TryToMove = 0x5E821A0;
        constexpr size_t BaseMelee_OnViewmodelEvent = 0x2b1e080; // HeldEntity's virtual, slot 0x46b
        constexpr size_t ProjectileShoot_WriteToStream = 0xE7E0EB0;
        constexpr size_t RaknetClient_IsConnected = 0x9BA93F0;
        constexpr size_t BasePlayer_SendClientTick = 0x3531860;
        constexpr size_t RaknetClient_IsConnectedSlot = 0x208;
        constexpr size_t Icall_Transform_SetPositionAndRotation = 0x1300D8F0;
        constexpr size_t MethodInfo_Unmarshal_Transform = 0x12B00A80;
        constexpr size_t MethodInfo_Unmarshal_GameObject = 0x12C1A418;
        constexpr size_t UnmarshalUnityObject = 0xA7E23F0;
        constexpr size_t ItemModProjectile_numProjectiles = 0x38;
        constexpr size_t ItemModProjectile_spreadScalar = 0x50;
        constexpr size_t ItemModProjectile_useCurve = 0x48;
        constexpr size_t HeldEntity_muzzleForDraw = 0x3D8;
        constexpr size_t BaseProjectile_muzzlePoint = 0x320;
        constexpr size_t CompoundBow_stringBonusVelocity = 0x4FC;
        constexpr size_t ProjectileWeaponMod_isMuzzleBoost = 0x296;
        constexpr size_t ProjectileWeaponMod_isMuzzleBrake = 0x295;
        constexpr size_t ProjectileWeaponMod_isSilencer = 0x220;
        constexpr size_t ProjectileWeaponMod_velocityScalar = 0x238;
        constexpr size_t PlayerCorpse_steamID = 0x328;
        constexpr size_t PlayerCorpse_playerName = 0x318;
        constexpr size_t PlayerTick_parentID = 0x10;
        constexpr size_t PlayerWalkMovement_TargetMovement = 0x44;
        constexpr size_t PlayerWalkMovement_ducking = 0x54;
        constexpr size_t PlayerWalkMovement_groundAngleNew = 0x118;
        constexpr size_t PlayerWalkMovement_maxVelocity = 0x108;
        constexpr size_t InputMessage_aimAngles = 0x2C;
        constexpr size_t TerrainMeta_Position = 0xA8;
        constexpr size_t TerrainMeta_Size = 0xD0;
        constexpr size_t TerrainMeta_OneOverSize = 0x750;
        constexpr size_t TerrainMeta_staticFields = 0xB8;
        constexpr size_t TerrainMeta_TypeInfo = 0x12B08B98;
        constexpr size_t BasePlayer_eyes = 0x860;
        constexpr size_t BasePlayer_inventory = 0x2E0;
        constexpr size_t HiddenValue_hasValue = 0x14; // 0x10 is a counter: it reads 0 now and then
        constexpr size_t HiddenValue_high = 0x1C;
        constexpr size_t HiddenValue_low = 0x18;
        constexpr size_t Phrase_english = 0x20;
    }

    namespace Attack
    {
        constexpr size_t hitBone = 0x24;
        constexpr size_t hitNormalLocal = 0x28;
        constexpr size_t hitPartID = 0x70;
        constexpr size_t hitPositionLocal = 0x18;
        constexpr size_t hitPositionWorld = 0x44;
    }

    namespace AttackEntity
    {
        constexpr size_t HasAttackCooldown = 0x8E1A9B0;
        constexpr size_t StartAttackCooldown = 0x8E1ED90;
    }

    namespace BaseCombatEntity
    {
        constexpr size_t _health = 0x2BC;
        constexpr size_t _maxHealth = 0x2C0;
    }

    namespace BaseEntity
    {
        constexpr size_t GetWorldVelocity = 0x1129550;
        constexpr size_t triggers = 0x130;
    }

    namespace BaseMelee
    {
        constexpr size_t DoThrow = 0x2B20850; // 0x2B22D60 is the (player, item, mod) helper it calls
    }

    namespace BaseNetworkable
    {
        constexpr size_t BaseNetworkable_C = 0x12B48CE8;
        constexpr size_t DecryptClientEntities = 0xcdaf90;
        constexpr size_t DecryptClientEntitiesMethod = 0xd19f4b0;
        constexpr size_t DecryptEntityList = 0x7cd0420;
        constexpr size_t DecryptEntityListMethod = 0xd2030d8;
        constexpr size_t children = 0x78;
        constexpr size_t clientEntities = 0x10;
        constexpr size_t entity = 0x18;
        constexpr size_t entityList = 0x18;
        constexpr size_t parentEntity = 0x38;
        constexpr size_t staticFields = 0xB8;
    }

    namespace BasePlayer
    {
        constexpr size_t GetEyes = 0x2ECBF60;
        constexpr size_t GetHeldEntity = 0x3556590;
        constexpr size_t GetInventory = 0x2EA9880;
        constexpr size_t LastSentTick = 0x340;
        constexpr size_t NewProjectileID = 0x7CFC90;
        constexpr size_t OwnerItemDefinition = 0x2D2A160;
        constexpr size_t SendClientTick = 0x3531860;
        constexpr size_t SendProjectileUpdate = 0x368C530;
        constexpr size_t belt = 0x3e0;
        constexpr size_t collision = 0x4C8;
        constexpr size_t displayName = 0x318;
        constexpr size_t input = 0x4E8;
        constexpr size_t lastHitCollider = 0x338;
        constexpr size_t maxProjectileID = 0x5A4;
        constexpr size_t modelState = 0x510;
        constexpr size_t mounted = 0x630;
        constexpr size_t movement = 0x778;
        constexpr size_t playerModel = 0x580;
        constexpr size_t userID = 0x7A0;
        constexpr size_t userIDString = 0x2D8;
    }

    namespace BaseProjectile
    {
        constexpr size_t GetRecoil = 0x17CC950;
        constexpr size_t HasReloadCooldown = 0x216F850;
        constexpr size_t LaunchProjectileClientside = 0x2187200;
    }

    namespace BaseViewModel
    {
        constexpr size_t GetActiveModel = 0x694FC20;
    }

    namespace BowWeapon
    {
        constexpr size_t TryReload = 0x5471300;
    }

    namespace CompoundBowWeapon
    {
        constexpr size_t GetStringBonusScale = 0x963FFF0;
    }

    namespace ConsoleSystem
    {
        constexpr size_t All = 0x10;
        constexpr size_t AllowRunFromServer = 0x69;
        constexpr size_t ConsoleSystem_C = 0x12A98828;
        constexpr size_t FullName = 0x28;
        constexpr size_t Run = 0x9A5CFA0;
    }

    namespace DDraw
    {
        constexpr size_t Arrow = 0x3D2BAB0;
        constexpr size_t Line = 0x8C8AC60;
        constexpr size_t Sphere = 0x8C7A020;
        constexpr size_t Text = 0x3D18E40;
    }

    namespace EnvironmentManager
    {
        constexpr size_t Get = 0x1982490;
    }

    namespace FacepunchRaknet
    {
        constexpr size_t Client_C = 0xE37C488;
    }

    namespace GameManager
    {
        constexpr size_t CreatePrefab = 0x20FEA90;
        constexpr size_t GameManagerInstance = 0x30;
        constexpr size_t GameManager_C = 0x12B10568;
        constexpr size_t Pool = 0x10;
    }

    namespace GameManifest
    {
        constexpr size_t GUIDToObject = 0x61E0200;
    }

    namespace GamePhysics
    {
        constexpr size_t LineOfSightInternal = 0x94D4640;
        constexpr size_t Trace = 0x94FF310;
        constexpr size_t Verify = 0x94CDE90;
    }

    namespace GameTrace
    {
        constexpr size_t Trace = 0x65E1C80;
    }

    namespace Graphics
    {
        constexpr size_t _fov = 0x49C;
        constexpr size_t get_fov = 0x5025030;
        constexpr size_t graphics_c = 0x12B08F90;
    }

    namespace HeldEntity
    {
        constexpr size_t GetOwnerPlayer = 0x2D2D4A0;
    }

    namespace HitInfo
    {
        constexpr size_t LoadFromAttack = 0x51FE1A0;
    }

    namespace HitTest
    {
        constexpr size_t AttackRay = 0x24;
        constexpr size_t BestHit = 0x5c;
        constexpr size_t DamageProperties = 0xA0;
        constexpr size_t DidHit = 0x78;
        constexpr size_t Forgivness = 0x98;
        constexpr size_t HitDistance = 0xd0;
        constexpr size_t HitEntity = 0xA8;
        constexpr size_t HitMaterial = 0x70;
        constexpr size_t HitNormal = 0xC8;
        constexpr size_t HitPart = 0x90;
        constexpr size_t HitPoint = 0x94;
        constexpr size_t HitTransform = 0xB8;
        constexpr size_t IgnoreEntity = 0x68;
        constexpr size_t MaxDistance = 0x20;
        constexpr size_t MultiHit = 0xc0;
        constexpr size_t Radius = 0x14;
        constexpr size_t RayHit = 0x3C;
        constexpr size_t Type = 0xB0;
    }

    namespace HookStuff
    {
        constexpr size_t InitializeVelocityQWORD = 0x1300CF28;
        constexpr size_t Internal_RaycastNonAllocQWORD = 0x1300FF58;
        constexpr size_t IsConnectedVTable = 0x418;
        constexpr size_t MoveGameObjectToSceneQWORD = 0x1300DCA8;
        constexpr size_t ProcessAttackVTable = 0x46A8;
        constexpr size_t WriteToStreamDeltaVTable = 0x1B8;
    }

    namespace Item
    {
        constexpr size_t Amount = 0x48;
        constexpr size_t GetIconSprite = 0x1B120C0;
        constexpr size_t UID = 0x20;
        constexpr size_t definition = 0x10;
        constexpr size_t position = 0xcc; // slot number
    }

    namespace ItemContainer
    {
        constexpr size_t ItemList = 0x30;
    }

    namespace ItemDefinition
    {
        constexpr size_t GetIconSprite = 0x48C8F80;
        constexpr size_t GetTranslated = 0xA1B5B20;
    }

    namespace ItemIcon
    {
        constexpr size_t Item = 0x1A0;
    }

    namespace LocalPlayer
    {
        constexpr size_t DropItem = 0x50C3E80;
        constexpr size_t GetEntity = 0x898D180;
        constexpr size_t ItemCommand = 0x898FA50;
    }

    namespace MainCamera
    {
        constexpr size_t Chain1 = 0xb8;
        constexpr size_t Chain2 = 0x70;
        constexpr size_t Chain3 = 0x10;
        constexpr size_t MainCamera_c = 0xd2099b0;
    }

    namespace ModelState
    {
        constexpr size_t flags = 0x3C;
        constexpr size_t waterLevel = 0x40;
    }

    namespace PlayerBelt
    {
        constexpr size_t GetActiveItem = 0x173f710;
    }

    namespace PlayerEyes
    {
        constexpr size_t BodyForward = 0x1627430;
        constexpr size_t GetPosition = 0x162C9B0;
    }

    namespace PlayerInput
    {
        constexpr size_t CurrentState = 0x18;
        constexpr size_t CurrentStateButtons = 0x20;
        constexpr size_t State = 0x28;
    }

    namespace PlayerInventory
    {
        constexpr size_t ContainerBelt = 0x70;
        constexpr size_t ContainerMain = 0x68;
        constexpr size_t ContainerWear = 0x18;
    }

    namespace PlayerModel
    {
        constexpr size_t _multiMesh = 0x6C8;
    }

    namespace PlayerProjectileUpdate
    {
        constexpr size_t curPosition = 0x28;
        constexpr size_t curVelocity = 0x10;
        constexpr size_t projectileID = 0x24;
        constexpr size_t travelTime = 0x1C;
    }

    namespace PlayerTick
    {
        constexpr size_t eyePos = 0x20;
        constexpr size_t position = 0x40;
    }

    namespace Projectile
    {
        constexpr size_t DoHit = 0x20A3500;
        constexpr size_t DoMovement = 0x20AC590;
        constexpr size_t DoVelocityUpdate = 0x20D7A00;
        constexpr size_t IsAuthorative = 0x22F32C0;
        constexpr size_t IsWaterHit = 0x150F700;
        constexpr size_t Retire = 0x20A45B0;
        constexpr size_t SetEffectScale = 0x20DEB00;
        constexpr size_t UpdateVelocity = 0x20BD670;
        constexpr size_t currentPosition = 0x178;
        constexpr size_t currentVelocity = 0x16C;
        constexpr size_t integrity = 0x144;
        constexpr size_t maxDistance = 0x148;
        constexpr size_t previousTraveledTime = 0x1B4;
        constexpr size_t previousVelocity = 0x1A8;
        constexpr size_t sentPosition = 0x190;
        constexpr size_t traveledDistance = 0x184;
        constexpr size_t traveledTime = 0x188;
    }

    namespace ProjectileShoot
    {
        constexpr size_t projectiles = 0x18;
    }

    namespace ProjectileShoot_Projectile
    {
        constexpr size_t StartPos = 0x1C;
        constexpr size_t StartVel = 0x10;
        constexpr size_t projectileID = 0x30;
    }

    namespace SingletonComponent
    {
        constexpr size_t CameraMan = 0xE38A778;
        constexpr size_t SingletonInstance = 0x8;
    }

    namespace SkinnedMultiMesh
    {
        constexpr size_t _renderers = 0xA0;
    }

    namespace UtilShit
    {
        constexpr size_t caller_addr = 0x2D99524;
    }

    namespace WaterLevel
    {
        constexpr size_t Test = 0x23A3E10;
    }

    namespace WaterSystem
    {
        constexpr size_t WaterSystem_c = 0x12C2C568;
    }

    namespace World
    {
        constexpr size_t World_C = 0x12B08BA0;
        constexpr size_t seed = 0x294;
        constexpr size_t size = 0x190;
    }

    namespace WorldItem
    {
        constexpr size_t Item = 0x210;
    }
}