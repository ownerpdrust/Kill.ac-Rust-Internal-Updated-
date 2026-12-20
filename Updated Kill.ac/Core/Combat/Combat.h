#pragma once

namespace PredictionDatas
{
	inline Vector3 avgVel = Vector3{ 0.f, 0.f, 0.f };
	inline Vector3 prevVel = Vector3{ 0.f, 0.f, 0.f };
	inline Vector3 smoothedVel = Vector3{ 0.f, 0.f, 0.f };

	inline Vector3 avgVel1 = Vector3{ 0.f, 0.f, 0.f };
	inline Vector3 prevVel1 = Vector3{ 0.f, 0.f, 0.f };
	inline Vector3 smoothedVel1 = Vector3{ 0.f, 0.f, 0.f };
};


struct AimbotTargetHeli
{
	Vector3 WorldPosition;
	//BasePlayer* TargetPlayer = 0;
	BasePlayer* TargetPlayer = 0;

	//CircularBuffer<Vector3> velocities{ 128 };
	//Vector3 averageVelocity{};

	bool IsVisible(Vector3 fromPosition)
	{
		int num15 = 1075904512;
		//if (ConVar.AntiHack.projectile_terraincheck)
		{
			num15 |= 8388608;
		}
		//if (ConVar.AntiHack.projectile_vehiclecheck)
		{
			num15 |= 134217728;
		}

		return this->IsValid() &&
			GamePhysics::PLOS(this->WorldPosition, fromPosition, num15, 0.2f) &&
			GamePhysics::PLOS(fromPosition, this->WorldPosition, num15, 0.2f);
	}

	bool IsValid()
	{
		return TargetPlayer != 0 && this->WorldPosition.IsValid();
	}

	AimbotTargetHeli() {};
};
struct AimbotTarget
{
	Vector3 WorldPosition;
	BasePlayer* TargetPlayer = 0;
	bool Visible;

	bool IsVisible(Vector3 fromPosition)
	{
		//int num15 = Settings::Combat::Pierce ? 10551296 : 1218519041;

		//int layerMask = 1075904512 | 8388608 | 134217728; // original
		if (!Settings::Combat::VisibleCheck)
			return true;
		
		int layerMask = 1075904512;
		//if (ConVar.AntiHack.projectile_terraincheck)
		{
			layerMask |= 8388608;
		}
		//if (ConVar.AntiHack.projectile_vehiclecheck)
		{
			layerMask |= 134217728;
		}
		if (Settings::Combat::Pierce)
		{
			layerMask &= ~256;     // Deployed
			layerMask &= ~1;       // Default
			layerMask &= ~16;      // Water
			layerMask &= ~32768;   // Vehicle_World
			layerMask &= ~8192;    // Vehicle_Detailed
		}

		return this->IsValid() &&
			GamePhysics::PLOS(this->WorldPosition, fromPosition, layerMask, 0.2f) &&
			GamePhysics::PLOS(fromPosition, this->WorldPosition, layerMask, 0.2f);
	}

	bool IsValid()
	{
		return this->TargetPlayer != 0 && this->WorldPosition.IsValid();
	}

	void Clear()
	{
		this->TargetPlayer = nullptr;
		this->WorldPosition = Vector3();
		Visible = false;
	}

	AimbotTarget() { Clear(); };
};
struct TraceResult {
public:
	bool didHit;
	bool silentCat;
	BasePlayer* hitEntity;
	Vector3 hitPosition;
	Vector3 hitVelocity;
	Vector3 playerPosition;
	Vector3 outVelocity;
	float hitTime;
	float desiredTime;
	float hitDist;
	bool canHit;

	TraceResult() {
		didHit = canHit = silentCat = false;
		hitDist = FLT_MAX;
	}
};

struct PredictionData
{
	bool possible;
	Vector3 predictedPos;
	Vector3 outVelocity;
	Vector3 hitVelocity;
	float hitTime;
	float hitMismatch;
	int difficulty;

	float drag;
	Vector3 gravity;
	Vector3 angle;
};
inline float Clamp(float ff, float xx, float zz)
{
	using LocalP = float(*)(float, float, float);
	static LocalP a1 = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Mathf"), _("Clamp"), _("UnityEngine"), 3)));
	if (!Memory::IsValidCheck(a1))
		return 0.f;

	static auto func_info = detail::g_uwd_caller->generate(a1);
	return detail::g_uwd_caller->call<float>(&func_info, ff, xx, zz);
}

inline quat_t GetLookRotation(Vector3 forward)
{
	using LocalP = quat_t(*)(Vector3);
	static LocalP a1 = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Quaternion"), _("LookRotation"), _("UnityEngine"), 1)));
	if (!Memory::IsValidCheck(a1))
		return quat_t();
	static auto func_info = detail::g_uwd_caller->generate(a1);
	quat_t data;
	detail::g_uwd_caller->call<void>(&func_info, &data, &forward);
	return data;
}

inline Vector3 GetEulerAngles(quat_t quat)
{
	using LocalP = quat_t(*)(quat_t);
	static LocalP a1 = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Quaternion"), _("Internal_ToEulerRad"), _("UnityEngine"), 1)));
	if (!Memory::IsValidCheck(a1))
		return Vector3();

	static auto func_info = detail::g_uwd_caller->generate(a1);
	Vector3 eulerRad;
	detail::g_uwd_caller->call<void>(&func_info, &eulerRad, &quat);

	using LocalP2 = Vector3(*)(Vector3);
	static LocalP2 a2 = reinterpret_cast<LocalP2>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Quaternion"), _("Internal_MakePositive"), _("UnityEngine"), 1)));
	if (!Memory::IsValidCheck(a2))
		return Vector3();

	static auto func_info1 = detail::g_uwd_caller->generate(a2);
	Vector3 data2;
	Vector3 quat22 = eulerRad * 57.29578f;
	detail::g_uwd_caller->call<void>(&func_info1, &data2, &quat22);

	return data2;
}

inline float GetStringBonusScale(uintptr_t instance)
{
	using FunctionPointer = float(*)(uintptr_t);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::CompoundBowWeapon::GetStringBonusScale);
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);

	return detail::g_uwd_caller->call<float>(&func_info, instance);
}

inline float GetCompoundBowWeaponVelocity(uintptr_t baseProjectile, bool getMax)
{
	if (!Memory::IsValidCheck(baseProjectile))
		return false;

	float stringBonusVelocity = Memory::read<float>(baseProjectile + Offsets::Field::CompoundBow_stringBonusVelocity);

	float num = getMax ? 1.f : GetStringBonusScale(baseProjectile);
	return reinterpret_cast<BaseProjectile*>(baseProjectile)->get_projectileVelocityScale() + stringBonusVelocity * num;

}
Vector3 EngineLerp(Vector3 a, Vector3 b, float c);

namespace Combat
{
	bool TestNoClipping(Vector3 oldPos, Vector3 newPos, float radius, float backtracking, bool sphereCast, bool vehicleLayer, BaseEntity* ignoreEntity = nullptr);

	bool IsValidTarget(BasePlayer* basePlayer, bool hotbar = false);
	ItemModProjectile* GetModProjectile();
	PredictionData PredictionNew(Vector3 startPosition, Vector3 target, Vector3 velocity, float predictionAccuracy, float Projectilespeed);
	void SimulateMovement();
	PredictionData PredictionNewMelee(Vector3 startPosition, Vector3 target, Vector3 velocity, float predictionAccuracy = 0.15f);

	AimbotTarget FindAimbotTarget(Vector3 From);
	AimbotTargetHeli FindAimbotTargetPatrol(Vector3 From);

	float MaxProjectileDistanceInstantHit(float projSpeed, float desyncTime, float dragAmount, float initialDistance,
		bool drag = false);

	bool CanSimulateTarget();

	AimbotTarget FindHotbarTarget(Vector3 From, float fov);
}

class Random {
public:
	static Vector2 insideUnitCircle()
	{
		using LocalP = Vector2(*)();
		static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Random"), _("get_insideUnitCircle"), _("UnityEngine"))));
		if (!Memory::IsValidCheck(localPlayerFunc))
			return {};

		static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

		Vector2 out;
		detail::g_uwd_caller->call<void>(&func_info, &out);
		return out;
	}
};
inline std::vector<AimbotTarget> multi_target_list;

Vector3 GetModifiedAimConeDirection(float aimCone, Vector3 inputVec, bool anywhereInside);

