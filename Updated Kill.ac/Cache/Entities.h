#pragma once
#include <cstdint>
struct Box
{
    Vector2 points[2];

    Box(Vector2 p1, Vector2 p2)
    {
        points[0] = p1;
        points[1] = p2;
    }

    Box(float x, float y, float x2, float y2)
    {
        points[0] = Vector2(x, y);
        points[1] = Vector2(x2, y2);
    }

    Box()
    {
        points[0] = Vector2();
        points[1] = Vector2();
    }

    Vector2 ToVector2(int idx) const
    {
        return Vector2(points[idx].x, points[idx].y);
    }
    ImVec2 ToImVec2(int idx) const
    {
        return ImVec2(points[idx].x, points[idx].y);
    }
    Box Offset(float offset) const
    {
        return Box(points[0].x + offset, points[0].y + offset, points[1].x - offset, points[1].y - offset);
    }


    bool IsValid()
    {
        return points[0].IsValid() && points[1].IsValid();
    }
};
template <typename T> struct Entity
{
    T* entity{};
    // or Item ID
    uint32_t prefabId{};
    uint32_t prefabHsh{};

    Vector3  position{};
    float    distance{};
    bool hasLos;
};

struct OreResource : Entity<BaseEntity>
{
};


struct CodeLock : Entity<BaseEntity>
{
};

struct Backpack : Entity<BaseEntity>
{
};

struct Corpse : Entity<BaseEntity>
{
};

struct Stash : Entity<BaseEntity>
{
};
enum class EffectType : uint32_t
{
    Invalid = 0,
    C4,
    Satchel,
    Rocket,
    RocketIncen,
    ExplosiveAmmo,
    // ExplosiveGrenade,
    MLRS,
    Molotov,
    HighVelocityRocket,
    AK,
    MP5,
    Count
};


struct EffectInfo
{
    Vector3    position;
    EffectType type;

    EffectInfo(Vector3 position, EffectType type) : position(position), type(type) {};
};

struct RaidEffectData
{
    int count{};
};

struct RaidInfo
{
    // starting position
    Vector3 position{};
    float   startTime{};
    float   lastExplosionTime{};
    RaidEffectData effects[(int)EffectType::Count]{};

    RaidInfo(EffectType type, Vector3 position, float startTime)
    {
        this->position = position;

        this->startTime = startTime;
        this->lastExplosionTime = startTime;

        effects[(int)type].count = 1;
    }

    int GetAllEffectCount()
    {
        int count = 0;

        for (int i = 0; i < (int)EffectType::Count; i++)
            count += effects[i].count;

        return count;
    }

    void RaidInfo::AddNewEffect(EffectType type, Vector3 incomingPosition, float startTime)
    {
        effects[(int)type].count++;
        this->position = (incomingPosition + this->position) / 2.f;
        this->lastExplosionTime = startTime;
    }
    void AddNewEffect(bool opt, EffectType type, Vector3 incomingPosition, float startTime)
    {
        if (!opt)
            return;

        int     totalEffectCount{};
        Vector3 totalPosition{};

        this->effects[(int)type].count++;
        this->position = (incomingPosition + this->position) / 2.f;

        this->lastExplosionTime = startTime;
    }
};

struct Item : Entity<BaseEntity>
{
    // points to name dict so its always valid
    ItemCategory category;
    int          amount{};
    int32_t      itemid{};
    UnityString* namePool{};
};

struct Sign : Entity<BaseEntity>
{
    SignType signType;
};

struct Animal : Entity<BaseEntity>
{
};

struct Player : Entity<BasePlayer>
{
    // char name[128 + 1]{}; // 32 chars max, but utf8 (1 to 4 bytes per char) forced by steam
    const char* namePool{};
    std::string steamID;
    Box box;
};


struct Collectible : Entity<BaseEntity>
{
};

struct RadTown : Entity<BaseEntity>
{
};

struct Vehicle : Entity<BaseEntity>
{
};

struct Base : Entity<BaseEntity>
{
};

struct Trap : Entity<BaseEntity>
{
};

class PlayerCorpse_o {
public:
    unsigned int steamID()
    {
        return MemcpyRef<unsigned int>{reinterpret_cast<UINT_PTR>(this) + Offsets::Field::PlayerCorpse_steamID};

       //ILFieldOffset(unsigned int, 0x2A8);
        // ILField(unsigned int, ("LootableCorpse"), ("%e10551c8c54b9d9eade694a4a109dda42cc686dc"), (""));
    }

    UnityString* playername()
    {
        //0x2C8
        return MemcpyRef<UnityString*>{reinterpret_cast<UINT_PTR>(this) + Offsets::Field::PlayerCorpse_playerName};

       // ILFieldOffset(UnityString*, 0x2B8);
    }
};

enum class SilentFarmTargetType
{
    Player,
    Tree,
    Ore,
    TreeMarker,
    OreHotSpot
};

struct SilentFarmTarget : Entity<BaseEntity>
{
    SilentFarmTargetType type{};
};
namespace Prefabs
{
    constexpr uint32_t snake_entity_p = 711144264; // assets/rust.ai/agents/snake/snake.entity.prefab
    constexpr uint32_t tiger_p = 3242487723;
    constexpr uint32_t crocodile_p = 43745372; // assets/rust.ai/agents/crocodile/crocodile.prefab
    constexpr uint32_t panther_p = 711690240;
    constexpr uint32_t simpleshark_p = 947646353;
    constexpr uint32_t patrolhelicopter_p = 3029415845;
    constexpr uint32_t wolf_p = 2144238755; // assets/rust.ai/agents/wolf/wolf.prefab
    constexpr uint32_t wolf2_p = 2288788453; // assets/rust.ai/agents/wolf/wolf2.prefab

    constexpr uint32_t cupboard_tool_deployed_p = 2476970476;
    constexpr uint32_t cupboard_tool_retro_deployed_p = 785685130;
    constexpr uint32_t cupboard_tool_shockbyte_deployed_p = 3932172323;
    constexpr uint32_t sam_site_turret_deployed_p = 2059775839;
    constexpr uint32_t sam_static_p = 2934818568;

    constexpr uint32_t supplydrop_p = 2138306232;
    constexpr uint32_t supply_drop_p = 3632568684;

    constexpr uint32_t sign_huge_wood_p = 3618197174; // assets/prefabs/deployable/signs/sign.huge.wood.prefab
    constexpr uint32_t sign_large_wood_p = 3479792512; // assets/prefabs/deployable/signs/sign.large.wood.prefab
    constexpr uint32_t sign_medium_wood_p = 3715545584; // assets/prefabs/deployable/signs/sign.medium.wood.prefab
    constexpr uint32_t sign_small_wood_p = 1447270506; // assets/prefabs/deployable/signs/sign.small.wood.prefab

    //constexpr uint32_t locker_a_p = 2555546582; // assets/content/props/lockers/locker_a.prefab
    //constexpr uint32_t locker_a_p = 2555546582; // assets/content/props/lockers/locker_a.prefab
    //constexpr uint32_t locker_deploy_p = 450693198; // assets/prefabs/deployable/locker/effects/locker-deploy.prefab
    constexpr uint32_t locker_deployed_p = 177343599; // assets/prefabs/deployable/locker/locker.deployed.prefab
}
#include <Utils/md5.h>

namespace prefabIDs
{

    namespace other {
        constexpr auto treeMarker1 = 7676039;
        constexpr auto treeMarker2 = 9397241;
        constexpr auto workbench1 = 2365178;
        constexpr auto workbench2 = 1239212;
        constexpr auto workbench3 = 7808662;
        constexpr auto toolcupboard = 7270276;
        constexpr auto sleepingbag = 5568173;
    } // namespace other

    namespace weapon {
        constexpr auto eoka = 8896194;
        constexpr auto ice_ak = 8146688;
        constexpr auto hunting_bow = 5072469;
        constexpr auto coumpound_bow = 5516046;
    } // namespace weapon

    namespace effects {
        constexpr auto grenadeExplosion = 3151173;
        constexpr auto mlrsExplostion = 4633199;
        constexpr auto rocketExplosion = 6708629;
        constexpr auto rocketIncendiaryExplosion = 1244554;
        constexpr auto c4Explosion = 5855797;
        constexpr auto molotovExplosion = 311972;
        constexpr auto highVelocityRocketExplosion = 8569526;
        constexpr auto Satchel_Explosion = 4948332;
        constexpr auto RifleBulletExplosion = 7981297;
    } // namespace effects

    namespace underwater {
        constexpr auto crate = 9423572;
        constexpr auto crate_advanced = 6517124;
    } // namespace underwater

    namespace vehicles {
        constexpr auto rhib = 5598686;
        constexpr auto rowboat = 1816674;
        constexpr auto tugboat = 1421278;
        constexpr auto horse = 9840550;
        constexpr auto mini = 8920579;
        constexpr auto scrap = 9017354;
        constexpr auto airballoon = 97370;
        constexpr auto submarinesolo = 4126402;
        constexpr auto submarineduo = 6259473;
        constexpr auto bradleyapc = 2871775;
        constexpr auto patrolheli = 7279010;
        constexpr auto chinook = 108210;
    } // namespace vehicles

    namespace player {
        constexpr auto player_model = 6930678;
        constexpr auto player = 6465048;
        constexpr auto bottest = 2558836;
        constexpr auto scarecrow = 7930632;
        constexpr auto scientistnpc_arena = 790723;
        constexpr auto scientistnpc_bradley = 2453757;
        constexpr auto scientistnpc_bradley_heavy = 1196461;
        constexpr auto scientistnpc_outbreak = 5337491;
        constexpr auto scientistnpc_patrol_arctic = 1152643;
        constexpr auto scientistnpc_cargo = 9749714;
        constexpr auto scientistnpc_cargo_turret_any = 6487344;
        constexpr auto scientistnpc_cargo_turret_lr300 = 8536759;
        constexpr auto scientistnpc_ch47_gunner = 7888322;
        constexpr auto scientistnpc_excavator = 2905085;
        constexpr auto scientistnpc_full_any = 2690246;
        constexpr auto scientistnpc_full_lr300 = 1310385;
        constexpr auto scientistnpc_full_mp5 = 5794192;
        constexpr auto scientistnpc_full_pistol = 2333965;
        constexpr auto scientistnpc_full_shotgun = 8311702;
        constexpr auto scientistnpc_heavy = 9431247;
        constexpr auto scientistnpc_heavy2 = 9683978;
        constexpr auto scientistnpc_junkpile_pistol = 1487158;
        constexpr auto scientistnpc_oilrig = 922240;
        constexpr auto scientistnpc_patrol = 2574692;
        constexpr auto scientistnpc_peacekeeper = 8580942;
        constexpr auto scientistnpc_roam = 6216245;
        constexpr auto scientistnpc_roam_nvg_variant = 7251593;
        constexpr auto scientistnpc_roamtethered = 3386930;
        constexpr auto npc_tunneldweller = 7993626;
        constexpr auto npc_bandit_guard = 481809;
        constexpr auto npc_underwaterdweller = 6151126;
    } // namespace player

    namespace ore {
        constexpr auto metal = 2067456;
        constexpr auto metal2 = 3013740;
        constexpr auto metal3 = 3240615;
        constexpr auto metal4 = 9330676;
        constexpr auto sulfur = 5674430;
        constexpr auto sulfur2 = 5664740;
        constexpr auto sulfur3 = 9733650;
        constexpr auto sulfur4 = 3504119;
        constexpr auto stone = 6791370;
        constexpr auto stone2 = 3247502;
        constexpr auto stone3 = 4089862;
        constexpr auto stone4 = 7027513;
    } // namespace ore

    namespace collectable {
        constexpr auto hemp = 8290178;
        constexpr auto mushroom1 = 8040905;
        constexpr auto mushroom2 = 9968514;
        constexpr auto pumpkin = 2811960;
        constexpr auto corn = 8249442;
        constexpr auto berry_white = 7466964;
        constexpr auto berry_black = 9365420;
        constexpr auto berry_blue = 9693784;
        constexpr auto berry_yellow = 6200936;
        constexpr auto berry_red = 9607264;
        constexpr auto berry_green = 104780;
        constexpr auto potato = 8052672;
        constexpr auto collectSulfur = 2741544;
        constexpr auto collectStone = 9568124;
        constexpr auto collectWood = 3546912;
        constexpr auto collectMetal = 5193178;
    } // namespace collectable

    namespace radtown {
        constexpr auto barrel1 = 8174514;
        constexpr auto barrel2 = 1529721;
        constexpr auto barrel_1 = 2614929;
        constexpr auto barrel_2 = 6425290;
        constexpr auto barrel_oil = 7745331;
        constexpr auto crate_basic = 3774094;
        constexpr auto crate_elite = 1620957;
        constexpr auto crate_mine = 5114029;
        constexpr auto crate_normal = 5937021;
        constexpr auto crate_normal2 = 9888602;
        constexpr auto crate_normal_food = 4753;
        constexpr auto crate_normal_medical = 78590;
        constexpr auto crate_tools = 9560045;
        constexpr auto crate_underwater_advanced = 6517124;
        constexpr auto crate_underwater_basic = 9423572;
        constexpr auto crate_bradley = 4134119;
        constexpr auto crate_heli = 7731627;
        constexpr auto crate_food = 4841991;
        constexpr auto airdrop = 5873424;
    } // namespace radtown

    namespace animals {
        constexpr auto bear = 3663454;
        constexpr auto polarBear = 7893722;
        constexpr auto boar = 3206034;
        constexpr auto chicken = 9994912;
        constexpr auto stag = 2893348;
        constexpr auto zombie = 2335393;
    } // namespace animals

    namespace halloween {
        constexpr auto metalcross = 4295468;
        constexpr auto woodcross = 2321498;
        constexpr auto stonegrave = 5629114;
        constexpr auto spideregg = 188602;
        constexpr auto easteregg = 5169970;
    } // namespace halloween

    namespace traps {
        constexpr auto autoturret = 3941965;
        constexpr auto flameturret = 4947252;
        constexpr auto guntrap = 5471082;
        constexpr auto samStatic = 8259752;
        constexpr auto samDeployed = 8013689;
        constexpr auto landdmine = 4094992;
        constexpr auto beartrap = 5463932;
    } // namespace traps


}

namespace prefabs
{
    // NOTE: Make shure all text is in lowercase
    constexpr uint32_t ToInt32(md5::Digest const& num)
    {
        return (uint32_t)((int)(num[0]) | ((int)num[1] << 8) | ((int)num[2] << 16) | ((int)num[3] << 24));
    }

    constexpr uint32_t STRHASH(const char* str)
    {
        return ToInt32(md5::compute(str));
    }

#define PREFABID(name, x) constexpr auto name = STRHASH(x)
#define BONEID(name)      constexpr auto name = STRHASH(#name)
    //#define CLASSNAME(name)      constexpr auto name = STRHASH(#name)

    namespace other
    {
        PREFABID(treeMarker1, "assets/content/nature/treesprefabs/trees/effects/tree_marking_nospherecast.prefab");
        PREFABID(treeMarker2, "assets/content/nature/treesprefabs/trees/effects/tree_marking.prefab");
        PREFABID(workbench1, "assets/prefabs/deployable/tier 1 workbench/workbench1.deployed.prefab");
        PREFABID(workbench2, "assets/prefabs/deployable/tier 2 workbench/workbench2.deployed.prefab");
        PREFABID(workbench3, "assets/prefabs/deployable/tier 3 workbench/workbench3.deployed.prefab");
        PREFABID(toolcupboard, "assets/prefabs/deployable/tool cupboard/cupboard.tool.deployed.prefab");
        PREFABID(sleepingbag, "assets/prefabs/deployable/sleeping bag/sleepingbag_leather_deployed.prefab");

    } // namespace other

    namespace weapon
    {
        PREFABID(eoka, "assets/prefabs/weapons/eoka pistol/pistol_eoka.entity.prefab");
        PREFABID(ice_ak, "assets/prefabs/weapons/ak47u/iceskin/ak47u_ice.entity.prefab");
        PREFABID(hunting_bow, "assets/prefabs/weapons/bow/bow_hunting.entity.prefab");
        PREFABID(coumpound_bow, "assets/prefabs/weapons/compound bow/compound_bow.entity.prefab");
    } // namespace weapon
    namespace effects
    {
        // 4089790239, string: assets/prefabs/weapons/f1 grenade/effects/f1grenade_explosion.prefab
        // 3053816283, string: assets/prefabs/weapons/rocketlauncher/effects/rocket_explosion.prefab
        // 1437504946, string: assets/prefabs/weapons/rocketlauncher/effects/rocket_explosion_incendiary.prefab
        // 857997843, string: assets/prefabs/tools/c4/effects/c4_explosion.prefab
        // 1289728008, string: assets/prefabs/weapons/satchelcharge/effects/satchel-charge-explosion.prefab
        // 1161374517, string: assets/content/vehicles/mlrs/effects/pfx_mlrs_rocket_explosion_ground.prefab
        PREFABID(grenadeExplosion, "assets/prefabs/weapons/f1 grenade/effects/f1grenade_explosion.prefab");
        PREFABID(mlrsExplostion, "assets/content/vehicles/mlrs/effects/pfx_mlrs_rocket_explosion_ground.prefab");
        PREFABID(rocketExplosion, "assets/prefabs/weapons/rocketlauncher/effects/rocket_explosion.prefab");
        PREFABID(rocketIncendiaryExplosion,
            "assets/prefabs/weapons/rocketlauncher/effects/rocket_explosion_incendiary.prefab");
    } // namespace effects

    namespace underwater
    {
        PREFABID(crate, "assets/bundled/prefabs/radtown/crate_underwater_basic.prefab");
        PREFABID(crate_advanced, "assets/bundled/prefabs/radtown/crate_underwater_advanced.prefab");
    } // namespace underwater

    // namespace tools
    // {
    //     PREFABID(chainsaw, "assets/prefabs/weapons/chainsaw/chainsaw.entity.prefab");
    //     PREFABID(jackhammer, "assets/prefabs/tools/jackhammer/jackhammer.worldmodel.prefab");
    // }

    namespace vehicles
    {
        PREFABID(rhib, "assets/content/vehicles/boats/rhib/rhib.prefab");
        PREFABID(rowboat, "assets/content/vehicles/boats/rowboat/rowboat.prefab");
        PREFABID(tugboat, "assets/content/vehicles/boats/tugboat/tugboat.prefab");
        PREFABID(horse, "assets/rust.ai/nextai/testridablehorse.prefab");
        PREFABID(mini, "assets/content/vehicles/minicopter/minicopter.entity.prefab");
        PREFABID(scrap, "assets/content/vehicles/scrap heli carrier/scraptransporthelicopter.prefab");
        PREFABID(airballoon, "assets/prefabs/deployable/hot air balloon/hotairballoon.prefab");
        PREFABID(submarinesolo, "assets/content/vehicles/submarine/submarinesolo.entity.prefab");
        PREFABID(submarineduo, "assets/content/vehicles/submarine/submarineduo.entity.prefab");
        PREFABID(bradleyapc, "assets/prefabs/npc/m2bradley/bradleyapc.prefab");
        PREFABID(patrolheli, "assets/prefabs/npc/patrol helicopter/patrolhelicopter.prefab");
        PREFABID(chinook, "assets/prefabs/npc/ch47/ch47scientists.entity.prefab");
    } // namespace vehicles

    namespace player
    {
        PREFABID(player_model, "assets/prefabs/player/player_model.prefab");
        PREFABID(player, "assets/prefabs/player/player.prefab");
        PREFABID(bottest, "assets/rust.ai/agents/bottest/bottest.prefab");
        PREFABID(scarecrow, "assets/prefabs/npc/scarecrow/scarecrow.prefab");
        PREFABID(scientistnpc_arena, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_arena.prefab");
        PREFABID(scientistnpc_bradley, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_bradley.prefab");
        PREFABID(scientistnpc_bradley_heavy, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_bradley_heavy.prefab");
        PREFABID(scientistnpc_outbreak, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_outbreak.prefab");
        PREFABID(scientistnpc_patrol_arctic, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_patrol_arctic.prefab");

        PREFABID(scientistnpc_cargo, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_cargo.prefab");
        PREFABID(scientistnpc_cargo_turret_any, "assets/rust.ai/agents/npcplayer/humannpc/"
            "scientist/scientistnpc_cargo_turret_any.prefab");
        PREFABID(scientistnpc_cargo_turret_lr300, "assets/rust.ai/agents/npcplayer/humannpc/scientist/"
            "scientistnpc_cargo_turret_lr300.prefab");
        PREFABID(scientistnpc_ch47_gunner,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_ch47_gunner.prefab");
        PREFABID(scientistnpc_excavator,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_excavator.prefab");
        PREFABID(scientistnpc_full_any,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_full_any.prefab");
        PREFABID(scientistnpc_full_lr300,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_full_lr300.prefab");
        PREFABID(scientistnpc_full_mp5,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_full_mp5.prefab");
        PREFABID(scientistnpc_full_pistol,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_full_pistol.prefab");
        PREFABID(scientistnpc_heavy2,
            "assets/rust.ai/agents/npcplayer/humannpc/heavyscientist/heavyscientist.prefab");
        PREFABID(scientistnpc_full_shotgun,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_full_shotgun.prefab");
        PREFABID(scientistnpc_heavy, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_heavy.prefab");
        PREFABID(scientistnpc_junkpile_pistol, "assets/rust.ai/agents/npcplayer/humannpc/scientist/"
            "scientistnpc_junkpile_pistol.prefab");
        PREFABID(scientistnpc_oilrig, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_oilrig.prefab");
        PREFABID(scientistnpc_patrol, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_patrol.prefab");
        PREFABID(scientistnpc_peacekeeper,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_peacekeeper.prefab");
        PREFABID(scientistnpc_roam, "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_roam.prefab");
        PREFABID(scientistnpc_roam_nvg_variant, "assets/rust.ai/agents/npcplayer/humannpc/"
            "scientist/scientistnpc_roam_nvg_variant.prefab");
        PREFABID(scientistnpc_roamtethered,
            "assets/rust.ai/agents/npcplayer/humannpc/scientist/scientistnpc_roamtethered.prefab");
        PREFABID(npc_tunneldweller, "assets/rust.ai/agents/npcplayer/humannpc/tunneldweller/npc_tunneldweller.prefab");
        PREFABID(npc_bandit_guard, "assets/rust.ai/agents/npcplayer/humannpc/banditguard/npc_bandit_guard.prefab");
        PREFABID(npc_underwaterdweller, "assets/rust.ai/agents/npcplayer/humannpc/"
            "underwaterdweller/npc_underwaterdweller.prefab");
    } // namespace player

    namespace ore
    {
        PREFABID(metal, "assets/bundled/prefabs/autospawn/resource/ores/metal-ore.prefab");
        PREFABID(metal2, "assets/bundled/prefabs/autospawn/resource/ores_snow/metal-ore.prefab");
        PREFABID(metal3, "assets/bundled/prefabs/autospawn/resource/ores_sand/metal-ore.prefab");
        PREFABID(metal4, "assets/bundled/prefabs/radtown/ore_metal.prefab");
        PREFABID(sulfur, "assets/bundled/prefabs/autospawn/resource/ores/sulfur-ore.prefab");
        PREFABID(sulfur2, "assets/bundled/prefabs/radtown/ore_sulfur.prefab");
        PREFABID(sulfur3, "assets/bundled/prefabs/autospawn/resource/ores_snow/sulfur-ore.prefab");
        PREFABID(sulfur4, "assets/bundled/prefabs/autospawn/resource/ores_sand/sulfur-ore.prefab");
        PREFABID(stone, "assets/bundled/prefabs/autospawn/resource/ores/stone-ore.prefab");
        PREFABID(stone2, "assets/bundled/prefabs/radtown/ore_stone.prefab");
        PREFABID(stone3, "assets/bundled/prefabs/autospawn/resource/ores_snow/stone-ore.prefab");
        PREFABID(stone4, "assets/bundled/prefabs/autospawn/resource/ores_sand/stone-ore.prefab");
    } // namespace ore

    /* COLLECTABLES*/
    namespace collectable
    {
        PREFABID(hemp, "assets/bundled/prefabs/autospawn/collectable/hemp/hemp-collectable.prefab");
        PREFABID(mushroom1, "assets/bundled/prefabs/autospawn/collectable/mushrooms/mushroom-cluster-5.prefab");
        PREFABID(mushroom2, "assets/bundled/prefabs/autospawn/collectable/mushrooms/mushroom-cluster-6.prefab");
        PREFABID(pumpkin, "assets/bundled/prefabs/autospawn/collectable/pumpkin/pumpkin-collectable.prefab");

        PREFABID(corn, "assets/bundled/prefabs/autospawn/collectable/corn/corn-collectable.prefab");
        PREFABID(berry_white, "assets/bundled/prefabs/autospawn/collectable/berry-white/"
            "berry-white-collectable.prefab");
        PREFABID(berry_black, "assets/bundled/prefabs/autospawn/collectable/berry-black/"
            "berry-black-collectable.prefab");
        PREFABID(berry_blue, "assets/bundled/prefabs/autospawn/collectable/berry-blue/"
            "berry-blue-collectable.prefab");
        PREFABID(berry_yellow, "assets/bundled/prefabs/autospawn/collectable/berry-yellow/"
            "berry-yellow-collectable.prefab");
        PREFABID(berry_red, "assets/bundled/prefabs/autospawn/collectable/berry-red/berry-red-collectable.prefab");
        PREFABID(berry_green, "assets/bundled/prefabs/autospawn/collectable/berry-green/"
            "berry-green-collectable.prefab");
        PREFABID(potato, "assets/bundled/prefabs/autospawn/collectable/potato/potato-collectable.prefab");
        PREFABID(collectSulfur, "assets/bundled/prefabs/autospawn/collectable/stone/sulfur-collectable.prefab");
        PREFABID(collectStone, "assets/bundled/prefabs/autospawn/collectable/stone/stone-collectable.prefab");
        PREFABID(collectWood, "assets/bundled/prefabs/autospawn/collectable/wood/wood-collectable.prefab");
        PREFABID(collectMetal, "assets/bundled/prefabs/autospawn/collectable/stone/metal-collectable.prefab");
    } // namespace collectable

    /* RADTOWN */
    namespace radtown
    {
        PREFABID(barrel1, "assets/bundled/prefabs/autospawn/resource/loot/loot-barrel-1.prefab");
        PREFABID(barrel2, "assets/bundled/prefabs/autospawn/resource/loot/loot-barrel-2.prefab");
        PREFABID(barrel_1, "assets/bundled/prefabs/radtown/loot_barrel_1.prefab");
        PREFABID(barrel_2, "assets/bundled/prefabs/radtown/loot_barrel_2.prefab");
        PREFABID(barrel_oil, "assets/bundled/prefabs/radtown/oil_barrel.prefab");
        PREFABID(crate_basic, "assets/bundled/prefabs/radtown/crate_basic.prefab");
        PREFABID(crate_elite, "assets/bundled/prefabs/radtown/crate_elite.prefab");
        PREFABID(crate_mine, "assets/bundled/prefabs/radtown/crate_mine.prefab");
        //PREFABID(crate_mili, "assets/bundled/prefabs/radtown/crate_normal.prefab");
        // PREFABID(crate_bradley, "assets/bundled/prefabs/radtown/crate_normal.prefab");
        PREFABID(crate_normal, "assets/bundled/prefabs/radtown/crate_normal.prefab");
        PREFABID(crate_normal2, "assets/bundled/prefabs/radtown/crate_normal_2.prefab");
        PREFABID(crate_normal_food, "assets/bundled/prefabs/radtown/crate_normal_2_food.prefab");
        PREFABID(crate_normal_medical, "assets/bundled/prefabs/radtown/crate_normal_2_medical.prefab");
        PREFABID(crate_tools, "assets/bundled/prefabs/radtown/crate_tools.prefab");
        PREFABID(crate_underwater_advanced, "assets/bundled/prefabs/radtown/crate_underwater_advanced.prefab");
        PREFABID(crate_underwater_basic, "assets/bundled/prefabs/radtown/crate_underwater_basic.prefab");
        PREFABID(crate_bradley, "assets/prefabs/npc/m2bradley/bradley_crate.prefab");
        PREFABID(crate_heli, "assets/prefabs/npc/patrol helicopter/heli_crate.prefab");
        PREFABID(crate_food, "assets/bundled/prefabs/radtown/foodbox.prefab");
        PREFABID(airdrop, "assets/prefabs/misc/supply drop/supply_drop.prefab");
    } // namespace radtown

    namespace animals
    {
        PREFABID(bear, "assets/rust.ai/agents/bear/bear.prefab");
        PREFABID(polarBear, "assets/rust.ai/agents/bear/polarbear.prefab");
        PREFABID(boar, "assets/rust.ai/agents/boar/boar.prefab");
        PREFABID(chicken, "assets/rust.ai/agents/chicken/chicken.prefab");
        PREFABID(stag, "assets/rust.ai/agents/stag/stag.prefab");
        // PREFABID(wolf, "assets/rust.ai/agents/wolf/wolf.prefab");
        PREFABID(zombie, "assets/rust.ai/agents/fish/simpleshark.prefab");

        //CLASSNAME(wolf, "Wolf");
    } // namespace animals

    namespace halloween
    {
        PREFABID(metalcross, "assets/bundled/prefabs/autospawn/collectable/stone/halloween/halloween-metal-collectable.prefab");
        //3406326145
        PREFABID(woodcross, "assets/bundled/prefabs/autospawn/collectable/stone/halloween/halloween-wood-collectable.prefab");
        PREFABID(stonegrave, "assets/bundled/prefabs/autospawn/collectable/stone/halloween/halloween-stone-collectable.prefab");
        PREFABID(spideregg, "assets/bundled/prefabs/autospawn/collectable/stone/halloween/halloween-sulfur-collectible.prefab");
        PREFABID(easteregg, "assets/prefabs/misc/easter/painted eggs/collectableegg.prefab");

    } // namespace animals

    namespace traps
    {
        PREFABID(autoturret, "assets/prefabs/npc/autoturret/autoturret_deployed.prefab");
        PREFABID(flameturret, "assets/prefabs/npc/flame turret/flameturret.deployed.prefab");
        PREFABID(guntrap, "assets/prefabs/deployable/single shot trap/guntrap.deployed.prefab");
        PREFABID(samStatic, "assets/prefabs/npc/sam_site_turret/sam_static.prefab");
        PREFABID(samDeployed, "assets/prefabs/npc/sam_site_turret/sam_site_turret_deployed.prefab");
        PREFABID(landdmine, "assets/prefabs/deployable/landmine/landmine.prefab");
        PREFABID(beartrap, "assets/prefabs/deployable/bear trap/beartrap.prefab");
    } // namespace traps

    namespace bones
    {
        BONEID(spine1);
        BONEID(spine2);
        BONEID(spine3);
        BONEID(spine4);
        BONEID(head);
        BONEID(neck);
        BONEID(pelvis);
        BONEID(l_hip);
        BONEID(r_hip);
    } // namespace bones

} // namespace prefabs
