#pragma once

__forceinline const char* format_safe(const char* format, ...)
{
    va_list va;
    va_start(va, format);
    const auto message_length = static_cast<size_t>(vsprintf_s(nullptr, 0, format, va));
    if (!message_length)
        return 0;

    const auto message = std::make_unique< char[] >(message_length + 1);
    vsprintf_s(message.get(), message_length + 1, format, va);

    va_end(va);

    return message.get();
}

const unsigned char xor_keyy = 0x10F;

inline void xor_buffer2(il2cppArray<unsigned char>* arr, unsigned char key)
{
    if (!arr || !arr->GetData())
        return;

    for (uintptr_t i = 0; i < arr->m_uMaxLength; ++i)
    {
        unsigned char value = arr->ReadAt(i);
        arr->WriteAt(i, value ^ key);
    }
}

namespace Settings
{

    class i_config_item
    {
    public:
        virtual void read() = 0;
        virtual void save() = 0;

        std::string name;
        virtual void* get_val_ptr() = 0;
    };

    namespace manager
    {
        inline std::string custom_config_path;
        inline std::vector<i_config_item*> config_items{};
        inline rconfig config;

        void read_config();

        void write_config();

        void load();
        void save();

        void autosave();


        void init();
    }
    template <class T>
    class config_item : i_config_item
    {
    public:
        T value;

        config_item(std::string _name, T _value)
        {
            value = _value;
            name = std::to_string(HASH_RUNTIME(_name.c_str()));
           // Log("\n name - %s", name.c_str());
           // MessageBoxA(0, name.c_str(), "name xd", MB_ICONINFORMATION);
            manager::config_items.push_back(this);
           // MessageBoxA(0, std::to_string(manager::config_items.size()).c_str(), "size xd", MB_ICONINFORMATION);
            this->read();
        };

        operator T()
        {
            return value;
        }

        operator T* ()
        {
            return &value;
        }

        virtual void read()
        {
            const T fallback = value;
            value = manager::config.get(name, value);
            if constexpr (std::is_same_v<T, TKO>)
                if (value.key.buttonData.key == KeyCode::escape) // the old default, never a choice: escape can't be bound
                    value.key.buttonData.key = fallback.key.buttonData.key;
        }

        virtual void save()
        {
            manager::config.set(name, value);
        }

        virtual void* get_val_ptr()
        {
            return &this->value;
        }
    };

#define CFG_ITEM(type, name, value) \
    inline config_item<type> name{ _(#name), value }

    namespace Sky
    {
        CFG_ITEM(bool, BrightNight, false);
        CFG_ITEM(bool, AmbientChanger, false);
        CFG_ITEM(CColor, AimbientColor, CColor(48, 49, 51));
        CFG_ITEM(bool, SkyBox, false);
        CFG_ITEM(bool, Stars, false);
        CFG_ITEM(CColor, SkyBoxColor, CColor(255, 0, 0));
        CFG_ITEM(bool, BrightCave, false);
        CFG_ITEM(bool, CustomTime, false);
        CFG_ITEM(float, CustomTimeValue, 12.f);
    }

    namespace DroppedItems 
    {
        CFG_ITEM(bool, Enabled, false);
        CFG_ITEM(int, Distance, 300);
        CFG_ITEM(bool, DroppedItems, false);
        CFG_ITEM(bool, ShowWeapons, true);
        CFG_ITEM(bool, ShowAmmo, false);
        CFG_ITEM(bool, ShowAttire, false);
        CFG_ITEM(bool, ShowCommon, false);
        CFG_ITEM(bool, ShowFood, false);
        CFG_ITEM(bool, ShowItems, false);
        CFG_ITEM(bool, ShowMedical, false);
        CFG_ITEM(bool, ShowMisc, false);
        CFG_ITEM(bool, ShowResource, false);
        CFG_ITEM(bool, ShowTool, false);
        CFG_ITEM(bool, ShowTraps, false);
        CFG_ITEM(bool, ShowComps, false);
        CFG_ITEM(bool, DrawOther, false);

        CFG_ITEM(CColor, WeaponColor, CColor(251, 7, 160));
        CFG_ITEM(CColor, OtherColor, CColor(251, 7, 160));

    }

    namespace Raid
    {
        CFG_ITEM(bool, Enabled, false);
        CFG_ITEM(bool, Rocket, false);
        CFG_ITEM(bool, C4, false);
        CFG_ITEM(bool, Satchel, false);
        CFG_ITEM(int, GroupByDistance, 10);
        CFG_ITEM(bool, MLRS, false);
        CFG_ITEM(bool, ExplosiveAmmo, false);
        CFG_ITEM(bool, RocketIncendiary, false);
        CFG_ITEM(bool, Molotov, false);
        CFG_ITEM(bool, HighVelocityRocket, false);
        CFG_ITEM(int, Distance, 300);
        CFG_ITEM(CColor, RaidColor, CColor(255, 0, 0));
        CFG_ITEM(bool, ShowWhenStarted, false);
        CFG_ITEM(bool, ShowLastExplosion, false);
        CFG_ITEM(bool, ShowGrid, false);
        CFG_ITEM(int, MaxShowTime, 20);

    }

    namespace Ores
    {
        CFG_ITEM(bool, Enabled, false);
        CFG_ITEM(int, Distance, 150);
        CFG_ITEM(bool, ShowOnTool, false);


        CFG_ITEM(bool, StoneEnabled, false);
        CFG_ITEM(bool, SulfurEnabled, false);
        CFG_ITEM(bool, MetalEnabled, false);

        CFG_ITEM(CColor, StoneColor, CColor(130, 130, 130));
        CFG_ITEM(CColor, SulfurColor, CColor(255, 221, 50));
        CFG_ITEM(CColor, MetalColor, CColor(120, 100, 90));
    }
    namespace Collectibles
    {
        CFG_ITEM(bool, Enabled, false);
        CFG_ITEM(bool, Fade, false);
        CFG_ITEM(bool, AntiClutter, false);
        CFG_ITEM(bool, Berries, false);
        CFG_ITEM(int, Distance, 150);
        CFG_ITEM(int, MaxAnticlutterCount, 5);
        CFG_ITEM(bool, ShowOnMap, false);
        CFG_ITEM(bool, CollectEasterEgg, false);

        CFG_ITEM(bool, Hemp, false);
        CFG_ITEM(bool, Mushroom, false);
        CFG_ITEM(bool, Corn, false);
        CFG_ITEM(bool, Potato, false);
        CFG_ITEM(bool, Pumpkin, false);

        CFG_ITEM(CColor, HempColor, CColor(102, 205, 170));  // Medium Aquamarine
        CFG_ITEM(CColor, MushroomColor, CColor(160, 82, 45));    // Sienna
        CFG_ITEM(CColor, CornColor, CColor(255, 223, 0));    // Gold
        CFG_ITEM(CColor, PotatoColor, CColor(210, 180, 140));  // Tan
        CFG_ITEM(CColor, PumpkinColor, CColor(255, 117, 24));   // Pumpkin Orange

        CFG_ITEM(CColor, RedBerryColor, CColor(220, 20, 60));    // Crimson
        CFG_ITEM(CColor, WhiteBerryColor, CColor(245, 245, 245));  // White Smoke
        CFG_ITEM(CColor, BlueBerryColor, CColor(65, 105, 225));   // Royal Blue
        CFG_ITEM(CColor, YellowBerryColor, CColor(255, 255, 102));  // Light Yellow

        CFG_ITEM(CColor, GreenBerryColor, CColor(34, 139, 34));    // Forest Green
        CFG_ITEM(CColor, BlackBerryColor, CColor(25, 25, 25));     // Very Dark Gray (almost black)
        CFG_ITEM(CColor, AdvancedBlueprintColor, CColor(34, 139, 34));    // Forest Green
        CFG_ITEM(CColor, BasicBlueprintColor, CColor(25, 25, 25));     // Very Dark Gray (almost black)
        CFG_ITEM(bool, RedBerry, false);
        CFG_ITEM(bool, WhiteBerry, false);
        CFG_ITEM(bool, BlueBerry, false);
        CFG_ITEM(bool, YellowBerry, false);
        CFG_ITEM(bool, GreenBerry, false);
        CFG_ITEM(bool, BlackBerry, false);
        CFG_ITEM(bool, BasicBlueprint, false);
        CFG_ITEM(bool, AdvancedBlueprint, false);

    }

    namespace Corpse
    {
        CFG_ITEM(bool, Enabled, true);
        CFG_ITEM(bool, Name, true);
        CFG_ITEM(int, Distance, 150);
        CFG_ITEM(CColor, CorpseColor, CColor(120, 180, 255));

    }
    namespace Backpacks
    {
        CFG_ITEM(bool, Enabled, true);
        CFG_ITEM(int, Distance, 150);
        CFG_ITEM(CColor, BackpackColor, CColor(120, 180, 255));

    }
    namespace Movement
    {
        CFG_ITEM(int, CustomWalkStyle, 0);

        CFG_ITEM(bool, SilentWalk, false);
        CFG_ITEM(TKO, SilentWalkKey, TKO(KeyCode::z, true));

        CFG_ITEM(bool, SpiderMan, false);
        // in the menu, nothing reads JumpShoot yet
        CFG_ITEM(bool, InfiniteJump, false);
        CFG_ITEM(bool, JumpShoot, false);

        CFG_ITEM(bool, OmniSprint, false);
        CFG_ITEM(bool, Speedhack, false);
        CFG_ITEM(TKO, SpeedhackKey, TKO(KeyCode::z, true));
        CFG_ITEM(float, timescaleScale, 1.f);

    }

    namespace Minimap
    {
        CFG_ITEM(bool, Enabled, false);
        CFG_ITEM(bool, Players, true);
        CFG_ITEM(bool, Friends, false);
        CFG_ITEM(bool, Enemies, false);
        CFG_ITEM(bool, NPCs, true);
        CFG_ITEM(bool, TeamColors, false);
        CFG_ITEM(int, Orientation, 1);
        CFG_ITEM(int, LocalIndicator, 1);
        CFG_ITEM(int, EnemyIndicator, 0);
        CFG_ITEM(float , Size, 300);
        CFG_ITEM(float, Zoom, 9);
        CFG_ITEM(float, IndicatorScale, 1);
        CFG_ITEM(float, x, 200);
        CFG_ITEM(float, y, 200);
        CFG_ITEM(CColor, Color, CColor(255, 255, 255));
        CFG_ITEM(CColor, PlayerColor, CColor(255, 255, 255));
        CFG_ITEM(CColor, FriendlyColor, CColor(0, 255, 0));
        CFG_ITEM(CColor, EnemyColor, CColor(255, 0, 0));
        CFG_ITEM(CColor, NPCColor, CColor(255, 255, 255));
        inline  bool NeedsCreation = false;
        inline   float CameraFOV = 90.f;
        inline    float ImageSize = 10000.f;
       inline  void* ShaderResourceView = nullptr;
    }

    namespace Radar
    {
        CFG_ITEM(bool, Enabled, false);
        CFG_ITEM(bool, NPCRadar, false);
        CFG_ITEM(bool, SleeperRadar, false);
        CFG_ITEM(bool, WoundedRadar, false);
        CFG_ITEM(bool, FriendRadar, false);
        CFG_ITEM(float, RadarSize, 150.f);

        CFG_ITEM(CColor, RadarEnemies, CColor::red());
        CFG_ITEM(CColor, RadarNPC, CColor::yellow());
        CFG_ITEM(CColor, RadarSleeper, CColor::grey());
        CFG_ITEM(CColor, RadarWounded, CColor::blue());
        CFG_ITEM(CColor, RadarFriends, CColor::blue());

    }

    namespace Vehicles
    {
        CFG_ITEM(bool, PatrolHelicopter, false);
        CFG_ITEM(int, PatrolDistance, 3000);

        CFG_ITEM(CColor, PatrolColor, CColor::orange());

    }

    namespace Local
    {
        CFG_ITEM(bool, LootThruWall, false);
        CFG_ITEM(bool, Watermark, true);
        CFG_ITEM(bool, FeatureList, true);
        CFG_ITEM(TKO, LootThruWallKey, TKO(KeyCode::escape, true));
        // in the menu, nothing reads these yet
        CFG_ITEM(bool, CorpseLooter, false);
        CFG_ITEM(TKO, CorpseLooterKey, TKO(KeyCode::x, true));
        /* They Removed it server now checks it
        CFG_ITEM(bool, LootWithoutUntie, false);
        CFG_ITEM(TKO, LootWithoutUntieKey, TKO(KeyCode::e, true));
        */
        CFG_ITEM(bool, InstantLootBox, false);
        CFG_ITEM(TKO, InstantLootBoxKey, TKO(KeyCode::e, true));
        CFG_ITEM(bool, NoScreenShake, false);
        CFG_ITEM(bool, AntiAFK, false);
        CFG_ITEM(bool, AutoStealCodelock, false);
        CFG_ITEM(bool, AutoAuthCodelock, false);
        CFG_ITEM(bool, InstantLootSupplyDrop, false);

        CFG_ITEM(bool, Suicide, false);
        CFG_ITEM(TKO, SuicideKey, TKO(KeyCode::escape, true));
        CFG_ITEM(bool, AspectRatioChanger, false);
        CFG_ITEM(float, AspectRatio, 1.4f);
        CFG_ITEM(bool, AntiFlyKick, false);

        CFG_ITEM(bool, SpinBot, false);
        CFG_ITEM(float, SpinSpeed, 10.f);
        CFG_ITEM(int, AAType, 0);

        CFG_ITEM(bool, AutoRefillJackHammer, false);
        CFG_ITEM(TKO, AutoRefillJackHammerKey, TKO(KeyCode::x, true));
        CFG_ITEM(bool, InteractiveDebug, false);
        CFG_ITEM(TKO, InteractiveDebugKey, TKO(KeyCode::x, true));

        CFG_ITEM(bool, WalkOnWater, false);
        CFG_ITEM(bool, NoPlayerCollisions, false);

        CFG_ITEM(bool, NoFall, false);
        CFG_ITEM(bool, Fov, false);
        CFG_ITEM(float, FovAmount, 90.f);

        CFG_ITEM(bool, FlyHack, false);
        CFG_ITEM(TKO, FlyHackKey, TKO(KeyCode::x, true));
        CFG_ITEM(bool, Zoom, false);
        CFG_ITEM(TKO, ZoomKey, TKO(KeyCode::x, true));
        CFG_ITEM(float, ZoomPercent, 50);

        CFG_ITEM(bool, AdminFlags, false);

        CFG_ITEM(bool, DebugCamCrouch, false);

        CFG_ITEM(bool, InstantLoot, false);

        CFG_ITEM(bool, Teleport, false);
        CFG_ITEM(TKO, TeleportKey, TKO(KeyCode::v, true));
        // CFG_ITEM(bool, NameSpoofer, false);

        CFG_ITEM(bool, DebugCamera, false);
        CFG_ITEM(TKO, DebugCameraKey, TKO(KeyCode::k, true));
    }

    namespace Weapon
    {
        CFG_ITEM(float, RecoilAmount, 100.f);
        CFG_ITEM(float, SpreadAmount, 100.f);
        CFG_ITEM(bool, AutoHotSpot, false);

        CFG_ITEM(bool, NoSpread, false);
        CFG_ITEM(bool, InstantEoka, false);
        CFG_ITEM(bool, Automatic, false);
        CFG_ITEM(bool, AlwaysShoot, false);
        // in the menu, nothing reads these yet
        CFG_ITEM(float, FireRate, 1.f);

    }
    namespace Combat
    {
        CFG_ITEM(float, AimSmooth, 0.f);

        CFG_ITEM(bool, VisibleCheck, true);
        CFG_ITEM(bool, ShowBulletTeleportRadius, true);
        CFG_ITEM(CColor, BulletTPColor, CColor(255, 255, 255));
        CFG_ITEM(bool, BulletTracers, false);
        CFG_ITEM(int, TracerStyle, 0); // 0 ImGui, 1 DDraw, 2 both
        CFG_ITEM(float, TracerTime, 3.f);
        CFG_ITEM(CColor, TracerColor, CColor(255, 40, 80));

        CFG_ITEM(bool, UKNMagic, false);

        CFG_ITEM(bool, SimulateProjectile, false);

        CFG_ITEM(bool, MountedMagic, false);
        CFG_ITEM(float, AimbotAccuracy, 100.f);

        CFG_ITEM(bool, TargetPatrol, false);
        CFG_ITEM(bool, PatrolMagic, false);

        CFG_ITEM(bool, DoubleTap, false);
        CFG_ITEM(bool, Desync, false);

        CFG_ITEM(bool, WaterReflect, false);

        CFG_ITEM(bool, CopyTargetSteamID, false);
        CFG_ITEM(TKO, CopyTargetSteamIDKey, TKO(KeyCode::escape, true));
        CFG_ITEM(TKO, DesyncKey, TKO(KeyCode::mouse4, true));

        CFG_ITEM(bool, SilentMelee, false);
        CFG_ITEM(TKO, SilentMeleeKey, TKO(KeyCode::mouse2, true));
        CFG_ITEM(bool, MemoryAimbot, false);
        CFG_ITEM(TKO, MemoryAimbotKey, TKO(KeyCode::escape, true));

        CFG_ITEM(bool, Pierce, false);

        CFG_ITEM(bool, SilentReloadIcon, false);

        CFG_ITEM(bool, SilentReload, false);

        CFG_ITEM(bool, GlassHitBox, false);

        CFG_ITEM(int, BulletTPHixBox, 0);

        CFG_ITEM(bool, BulletTeleport, false);

        CFG_ITEM(bool, FOVCircle, false);
        CFG_ITEM(CColor, FOVCircleColor, CColor(255, 255, 255));
        CFG_ITEM(int, AimbotType, 1);

        CFG_ITEM(bool, Aimbot, false);
        CFG_ITEM(TKO, AimbotKey, TKO(KeyCode::mouse1, true));

        CFG_ITEM(bool, AutoShoot, false);
        CFG_ITEM(TKO, AutoShootKey, TKO(KeyCode::mouse3, true));
        CFG_ITEM(TKO, DoubleTapKey, TKO(KeyCode::mouse1, true));

        CFG_ITEM(float, AimbotFOV, 300.f);

        CFG_ITEM(bool, Target360, false);
        CFG_ITEM(int, AimBone, 0);
        CFG_ITEM(bool, IgnoreSleepers, true);
        CFG_ITEM(bool, IgnoreNPC, false);
        CFG_ITEM(bool, IgnoreWounded, false);
        CFG_ITEM(bool, IgnoreTeam, false);
        CFG_ITEM(bool, TargetDead, false);
        CFG_ITEM(bool, IncreaseVelocity, false);
        CFG_ITEM(float, projectilespeed, 1.f);
        CFG_ITEM(bool, InstantHit, false);

    }
    namespace Chams
    {
        CFG_ITEM(bool, IgnoreHands, false);
        CFG_ITEM(bool, HandChams, false);
        CFG_ITEM(bool, ChamsEnabled, false);
        CFG_ITEM(int, HandChamsType, 0);
        CFG_ITEM(int, ChamsType, 0);
        CFG_ITEM(int, OutlineWidth, 4);

        CFG_ITEM(CColor, VisColor, CColor::green());
        CFG_ITEM(CColor, InVisColor, CColor::red());
        CFG_ITEM(CColor, OutlineColor, CColor::red());

    }
    namespace Players
    {
        CFG_ITEM(int, HotbarStyle, 0); // 0 new, 1 classic
        CFG_ITEM(CColor, OOFOV_Visible, CColor::red());

        CFG_ITEM(int, OOFOVType, 0);
        CFG_ITEM(int, OOFDist, 140);
        CFG_ITEM(bool, OOFIndicators, false);

        CFG_ITEM(bool, DrawTeam, false);

        CFG_ITEM(bool, PlayerInventory, false);

        CFG_ITEM(bool, DrawFootSteps, false);

        CFG_ITEM(bool, LimitPlayerDistance, false);
        CFG_ITEM(int, PlayerDistance, 300);

        CFG_ITEM(bool, MuzzlePosition, false);
        CFG_ITEM(bool, NameEsp, false);
        CFG_ITEM(bool, BoxEsp, false);
        CFG_ITEM(int, BoxType, 0);

        CFG_ITEM(bool, HeldEsp, false);
        CFG_ITEM(bool, SkeletonEsp, false);   
        CFG_ITEM(bool, DistanceEsp, false);
        CFG_ITEM(bool, SteamID, false);
        CFG_ITEM(bool, TeamID, false);

        CFG_ITEM(bool, DrawWounded, false);     
        CFG_ITEM(bool, DrawSafeZone, false);
        CFG_ITEM(bool, DrawScientist, false);
        CFG_ITEM(bool, DrawSleepers, false);
        CFG_ITEM(bool, DrawFlags, false);

        CFG_ITEM(CColor, NameColor, CColor::white()); 
        CFG_ITEM(CColor, BoxColor, CColor::white());
        CFG_ITEM(CColor, WeaponColor, CColor::white());
        CFG_ITEM(CColor, SkeletonColor, CColor::white());
        CFG_ITEM(CColor, DistanceColor, CColor::white());
        CFG_ITEM(CColor, SteamIDColor, CColor::white());
        CFG_ITEM(CColor, FootColors, CColor::red());

        CFG_ITEM(CColor, MuzzlePositionColor, CColor::red());
        CFG_ITEM(CColor, ColorVisible, CColor::green());

        //CFG_ITEM(CColor, WoundedColor, CColor::white());
        CFG_ITEM(CColor, FriendColor, CColor::green());

    }
}