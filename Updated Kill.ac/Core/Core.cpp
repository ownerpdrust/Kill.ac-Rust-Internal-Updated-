#include "pch.h"

namespace Core {
    bool GetMap = false;
    Vector3 cameraPosition{};
    float cameraYaw = 0.f;
    AssetBundle* ChamBundle = nullptr;

    AssetBundle* AetherIconBundle = nullptr;
    AssetBundle* MenuBundle = nullptr;
    AssetDownloader* Assets = nullptr;
    BasePlayer* LocalPlayer = nullptr;
    Camera* MainCamera = nullptr;
    bool IsConnected = false;
    int LocalTeamID = 0;
    AimbotTarget Target = AimbotTarget( );
    AimbotTarget HotbarTarget = AimbotTarget( );
 

    float ProjectileTravelTime = 0.f;
    Projectile* CachedProjectile = nullptr;
    float MagicBulletTimer = 0.f;
    bool DoneReload = 0.f;
    bool StartReload = 0.f;
    float time_since_shot = 0.f;
    float fixed_time_since_shot = 0.f;
    float RealReloadTime = 0.f;
    float LastSentTickTime = 0.f;
    std::vector<Vector3> positions = {};
    Vector3 InteractivePosRage = Vector3( );
    Vector3 startTeleportPosition = Vector3( );
    float teleportdistance = 0.f;

    float lastReloadCheckTime = 0.f;
    float reload = 0.f;
    float g_fLastShotTime = 0.f;
    float lastReloadTime = 0.f;
    bool isReloading = false;
    bool reloadStarted = false;
    bool justShot = false;
    bool is_reloading = false;
    bool IsDeveloperMode = false;

    std::vector<PlayerListStruct> PlayerList;
    std::vector< PlayerDataInfo> PlayerInfo;
    std::string AimbotPrioritySteamID;
    std::unordered_set<std::string> AimbotIgnoreList;
    Projectile* CacheProjWater;
    Vector3 EndPos;
    std::vector<ShotTracer> Tracers;
    AimbotTargetHeli TargetPatrol;
    std::vector<Vector3> CachedAngles;
    std::vector<Vector3> CachedAngles2;
    Texture2D* MapTexture = nullptr;
    AssetBundle* AetherChamsBundle = nullptr;
    float InitialDistanceDebug = 0.f;
    float FiredTime = 0.f;
    Vector3 LaunchPosition = Vector3( );
}

void Core::Clear( ) {
    Tracers.clear( );
    LaunchPosition = Vector3( );
    InitialDistanceDebug = 0.f;
    m_chamHandler->Clear( );
    RecoilMap.clear( );
    //AetherChamsBundle = nullptr;
    GetMap = false;
    MapTexture = nullptr;
    CachedAngles.clear( );
    FiredTime = 0.f;
    CachedAngles2.clear( );
    PlayerInfo.clear( );
    PlayerList.clear( );
    TargetPatrol = AimbotTargetHeli( );
    EndPos = Vector3( );
    CacheProjWater = nullptr;
    AimbotPrioritySteamID.clear( );
    LocalPlayer = nullptr;
    MainCamera = nullptr;
    IsConnected = false;
    LocalTeamID = 0;
    Target = AimbotTarget( );
    HotbarTarget = AimbotTarget( );

    ProjectileTravelTime = 0.f;
    CachedProjectile = nullptr;
    DebugCamera::Reset( );
    MagicBulletTimer = 0.f;
    DoneReload = 0.f;

    PredictionDatas::smoothedVel1 = Vector3( );
    PredictionDatas::avgVel1 = Vector3( );
    PredictionDatas::prevVel1 = Vector3( );

    PredictionDatas::smoothedVel = Vector3( );
    PredictionDatas::avgVel = Vector3( );
    PredictionDatas::prevVel = Vector3( );

    StartReload = 0.f;
    time_since_shot = 0.f;
    fixed_time_since_shot = 0.f;
    RealReloadTime = 0.f;
    LastSentTickTime = 0.f;
    //cache clearing
    lastReloadCheckTime = 0.f;
    positions.clear( );
    InteractivePosRage = Vector3( );
    startTeleportPosition = Vector3( );
    teleportdistance = 0.f;
    reload = 0.f;
    lastReloadTime = 0.f;
    g_fLastShotTime = 0.f;
    isReloading = false;
    reloadStarted = false;
    justShot = false;
    is_reloading = false;
    g_projectiles.clear( );

    processedEffects.clear( );
    Cache::items.clear( );

    Cache::raids.clear( );
    Cache::m_Raids.clear( );

    if ( Cache::steamPlayerNames.size( ) > 0 )
        Cache::steamPlayerNames.clear( );

    if ( Cache::playerNames.size( ) > 0 )
        Cache::playerNames.clear( );

    if ( Cache::entityName.size( ) > 0 )
        Cache::entityName.clear( );

    Cache::stringPool = {};
    Cache::PlayerCount = 0;
    Cache::NPCCount = 0;
    Cache::ClearEntities( );
}

void Core::Init( ) {
    m_game_assembly = ( uintptr_t )Memory::ModuleBase( _( "GameAssembly.dll" ) );
    g_cached_sdk = new CachedSDK( );
    m_chamHandler = ChamHandler::Get( );
    Assets = new AssetDownloader( );
    Hooks::Start( );
}