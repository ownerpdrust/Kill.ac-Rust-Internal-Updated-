#pragma once
struct AimbotTarget;
struct AimbotTargetHeli;
class Projectile;
class BoxCollider;
class Texture2D;

struct PlayerListStruct {
	std::string name;
	std::string lastSeenGrid;
	std::string serverIP;
	std::string steamId;
	bool isFriend;
};


struct PlayerDataInfo
{
	std::string name;
	std::string steamId;
	std::string kdr;
	std::string publicprofile;
	std::string hours;
};

#include <__msvc_int128.hpp>

// the path one of our bullets took, for drawing
struct ShotTracer {
	Projectile* projectile;
	float travelled;   // how far the bullet had gone at the last point
	float updated;     // when the last point went in
	std::vector<Vector3> points;
};

namespace Core
{
	void Init();
	void Clear();
	extern Texture2D* MapTexture;
	extern bool GetMap;
	extern Vector3 cameraPosition;
	extern float cameraYaw;
	extern AssetBundle* AetherChamsBundle;

	extern AssetBundle* ChamBundle;
	extern AssetBundle* MenuBundle;
	extern AssetBundle* AetherIconBundle;
	extern AssetDownloader* Assets;
	extern BasePlayer* LocalPlayer;
	extern AimbotTargetHeli TargetPatrol;
	extern Camera* MainCamera;	
	extern bool IsConnected;
	extern int LocalTeamID;
	extern AimbotTarget Target;
	extern AimbotTarget HotbarTarget;
	extern float InitialDistanceDebug;
	extern float FiredTime;
	extern float ProjectileTravelTime;	
	extern Projectile* CachedProjectile;
	extern float MagicBulletTimer;
	extern Vector3 LaunchPosition;
	extern bool DoneReload;
	extern bool StartReload ;
	extern float time_since_shot;
	extern float fixed_time_since_shot;
	extern float RealReloadTime;
	extern float LastSentTickTime;

	extern std::vector<Vector3> positions;
	extern Vector3 InteractivePosRage;
	extern Vector3 startTeleportPosition;
	extern float teleportdistance;
	extern float lastReloadCheckTime;
	extern float reload;
	extern float g_fLastShotTime;
	extern float lastReloadTime;
	extern bool isReloading;
	extern bool reloadStarted;
	extern bool justShot;
	extern bool is_reloading;
	extern bool IsDeveloperMode;
	extern std::vector<PlayerListStruct> PlayerList;
	extern std::vector< PlayerDataInfo> PlayerInfo;
	extern std::string AimbotPrioritySteamID;
	extern std::unordered_set<std::string> AimbotIgnoreList;
	extern Projectile* CacheProjWater;
	extern Vector3 EndPos;
	extern std::vector<ShotTracer> Tracers;
	extern std::vector<Vector3> CachedAngles;
	extern std::vector<Vector3> CachedAngles2;
	inline Vector3 lastSentTickPosition;
}