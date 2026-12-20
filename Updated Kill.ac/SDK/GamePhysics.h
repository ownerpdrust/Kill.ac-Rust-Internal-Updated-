#pragma once

class BaseEntity;
class BasePlayer;

enum class Layers : int
{
	Terrain = 8388608,
	World = 65536,
	Ragdolls = 512,
	Construction = 2097152,
	ConstructionSocket = 4194304,
	Craters = 1,
	GameTrace = 16384,
	Trigger = 262144,
	VehiclesLarge = 134217728,
	VehiclesDetailed = 8192,
	Tree = 1073741824,
	Harvestable = 524288,
	RainFall = 161546513,
	Deploy = 1235288065,
	DefaultDeployVolumeCheck = 537001984,
	PreventBuilding = 536870912,
	BuildLineOfSightCheck = 2097152,
	ProjectileLineOfSightCheck = 1075904512,
	MeleeLineOfSightCheck = 1075904512,
	EyeLineOfSightCheck = 2162688,
	EntityLineOfSightCheck = 1218519041,
	PlayerBuildings = 153092352,
	PlannerPlacement = 161546496,
	IndustrialPipeObstruction = 2162944,
	Solid = 1218652417,
	StaticSolid = 1084293377,
	StaticSolidAndVehicleLarge = 1218511105,
	VisCulling = 10551297,
	HABGroundEffect = 1218511105,
	AILineOfSight = 1218519297,
	DismountCheck = 1486946561,
	AIPlacement = 429981697,
	WheelRay = 1235321089,
	Water = 16,
	Sprays = 2,
	InactivePhysicsStuff = 524288,
	InactivePhysicsStuffLayer = 19,
};



class GamePhysics {
public:
	static bool LineOfSight(Vector3 a1, Vector3 a2, int a3, float a4, float a5, float a6, BasePlayer* a7);
	static bool LineOfSightInternal(Vector3 a, Vector3 b, int layerMask = 0, float radius = 0.f, float padding0 = 0.f, float padding1 = 0.f);
	static bool PLOS(Vector3 p0, Vector3 p1, int layerMask = 1218519041 | 1075904512, float padding0 = 0.f, float padding1 = 0.f);

	static bool Trace(Ray* _Ray, float Radius, RayCastHit* OutHitInfo, float maxDistance, int layerMask, QueryTriggerInteraction TriggerInteraction, BaseEntity* IgnoreEntity);
	static bool Verify(Ray* ray, RayCastHit* hitInfo, BaseEntity* ignoreEntity);
	static Vector3 GamePhysics::SimulateProjectile(Vector3& position, Vector3& velocity, float& outTravelTime, float travelTime, Vector3 gravity, float drag, int layer);
	static bool RaycastHT(Vector3 origin, Vector3 direction, RayCastHit* ray, float maxDistance, int LayerMask);
	static bool Raycast(Vector3 pos, Vector3 dir, float maxDistance, int layerMask, RayCastHit* hit) // Internal_Raycast
	{
		using FunctionPointer = int (*)(Vector3, Vector3, float, int, RayCastHit*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("Physics"), _("Raycast"), 6, _(""), _("UnityEngine"))));

		// Generate function information using the function pointer.
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, &pos, &dir, &hit, maxDistance, layerMask, 0);
		unsigned char result = (unsigned char)(aaaaa & 0xFF);

		return result;
	}

	static bool Raycast2(Vector3 pos, Vector3 dir, float maxDistance, int layerMask, QueryTriggerInteraction hit) // Internal_Raycast
	{
		using FunctionPointer = int (*)(Vector3, Vector3, float, int, QueryTriggerInteraction);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("Physics"), _("Raycast"), 5, _(""), _("UnityEngine"))));

		// Generate function information using the function pointer.
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, &pos, &dir, maxDistance, layerMask, &hit);
		unsigned char result = (unsigned char)(aaaaa & 0xFF);

		return result;
	}
};

class Physics {
public:
	//get_gravity
	static bool CheckCapsule(Vector3 start, Vector3 end, float radius, int layerMask, int queryTriggerInteraction);
	static bool SphereCast(Ray ray, float radius, float maxDistance, int layerMask);
	static Vector3 GetGravity();
};