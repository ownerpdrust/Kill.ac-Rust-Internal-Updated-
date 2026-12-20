#include "pch.h"

uintptr_t Cache::GetEntityList()
{
    // BaseNetworkable statics -> clientEntities (EntityRealm) -> entityList -> its BufferList
    const uint64_t klass = Memory::read<uint64_t>(m_game_assembly + Offsets::BaseNetworkable::BaseNetworkable_C);
    if (!Memory::IsValidCheck((void*)klass))
        return 0;

    const uint64_t statics = Memory::read<uint64_t>(klass + Offsets::BaseNetworkable::staticFields);
    if (!Memory::IsValidCheck((void*)statics))
        return 0;

    const uint64_t realm = Hidden::Resolve(Memory::read<uint64_t>(statics + Offsets::BaseNetworkable::clientEntities), Hidden::ClientEntities);
    if (!Memory::IsValidCheck((void*)realm))
        return 0;

    const uint64_t dictionary = Hidden::Resolve(Memory::read<uint64_t>(realm + Offsets::BaseNetworkable::entityList), Hidden::EntityList);
    if (!Memory::IsValidCheck((void*)dictionary))
        return 0;

    return Memory::read<uint64_t>(dictionary + Offsets::BaseNetworkable::entity);
}

char* to_ansi(const wchar_t* unicode)
{
    static char output[512] = { };
    ImTextStrToUtf8(
        output, sizeof(output), (const ImWchar*)unicode, (const ImWchar*)&unicode[wcslen(unicode)]);
    return output;
}

const char* Cache::GetCorpseName(PlayerCorpse_o* corpse)
{
    if (!Memory::IsValidCheck(corpse))
        return {};

    auto f = steamPlayerNames.find(corpse->steamID());

    if (f == steamPlayerNames.end())
    {
        auto wName = corpse->playername();
        if (!Memory::IsValidCheck(wName))
            return _("");

        // Safely copy the Unicode string to a local buffer
        wchar_t buffer[256] = { 0 };
        safe_memcpy(buffer, wName->m_buffer, std::min(static_cast<size_t>(wcslen(wName->m_buffer) + 1) * sizeof(wchar_t), sizeof(buffer)));

        auto str = to_ansi(buffer);

        auto stringID = stringPool.AddString(str);

        if (stringID == nullptr)
            return nullptr;

        steamPlayerNames[corpse->steamID()] = stringID;

        return stringID;
    }

    return f->second;
}

const char* Cache::GetPlayerName(BasePlayer* player, bool isNpc)
{
    if (!Memory::IsValidCheck(player))
        return {};

    if (isNpc)
    {
        using namespace prefabs;

        auto f = entityName.find(player->prefabID());

        if (f == entityName.end())
        {
            std::string name{};
            switch (player->prefabID())
            {
            case player::scientistnpc_arena:
            case player::scientistnpc_cargo:
            case player::scientistnpc_cargo_turret_any:
            case player::scientistnpc_cargo_turret_lr300:
            case player::bottest:
            case player::scientistnpc_ch47_gunner:
            case player::scientistnpc_excavator:
            case player::scientistnpc_full_any:
            case player::scientistnpc_full_lr300:
            case player::scientistnpc_full_mp5:
            case player::scientistnpc_full_pistol:
            case player::scientistnpc_full_shotgun:
            case player::scientistnpc_heavy:
            case player::scientistnpc_junkpile_pistol:
            case player::scientistnpc_oilrig:
            case player::scientistnpc_patrol:
            case player::scientistnpc_peacekeeper:
            case player::scientistnpc_roam:
            case player::scientistnpc_roam_nvg_variant:
            case player::scientistnpc_patrol_arctic:
            case player::scientistnpc_outbreak:
            case player::scientistnpc_roamtethered:
            {
                name = _("Scientist");
                break;
            }
            case player::npc_tunneldweller:
            {
                name = _("Tunnel Dweller");
                break;
            }
            case player::npc_bandit_guard:
            {
                name = _("Bandit Guard");
                break;
            }
            case player::npc_underwaterdweller:
            {
                name = _("Underwater Dweller");
                break;
            }
            case player::scarecrow:
            {
                name = _("Scarecrow");
                break;
            }
            case player::scientistnpc_bradley:
            {
                name = _("Scientist");
                break;
            }
            case player::scientistnpc_bradley_heavy:
            {
                name = _("Heavy Scientist");
                break;
            }
            default:
                name = _("unknown");
                break;
            }

            auto stringID = stringPool.AddString(name);

            if (stringID == nullptr)
                return nullptr;

            entityName[player->get_userID()] = stringID;

            return stringID;
        }

        return f->second;
    }

    auto f = playerNames.find(player->get_userID());

    if (f == playerNames.end())
    {
        auto wName = reinterpret_cast<UnityString*>(player->get_displayName());
        if (!wName)
            return nullptr;

        // Safely copy the Unicode string to a local buffer
        wchar_t buffer[256] = { 0 };
        safe_memcpy(buffer, wName->m_buffer, std::min(static_cast<size_t>(wcslen(wName->m_buffer) + 1) * sizeof(wchar_t), sizeof(buffer)));

        auto str = to_ansi(buffer);

        // Add to string pool
        auto stringID = stringPool.AddString(str);
        if (!stringID)
            return nullptr;

        playerNames[player->get_userID()] = stringID;
        return stringID;
    }
    return f->second;
}

void Cache::ClearEntities()
{
    //Core::CachedInvisiblePlayers.clear();
    PlayerCount = 0;
    NPCCount = 0;
    //PlayerInfo.clear();
    players.clear();
    ores.clear();
    collectibles.clear();
    corpses.clear();
    backpacks.clear();
    bases.clear();
    treeMarker.clear();
    oreHotSpots.clear();
    vehicles.clear();
    items.clear();
}

void Cache::Init()
{
    if (!Core::IsConnected)
        return;

    if (!Memory::IsValidCheck(Core::MainCamera))
        return;

    using namespace prefabs;

    Vector3 currentLocalPosition = Core::MainCamera->GetTransform()->GetPosition();

    Cache::ClearEntities();

	uintptr_t entityList = GetEntityList(); 
    if (!entityList)
        return;


    uintptr_t firstval = Memory::read<uint64_t>(entityList + 0x10);
    uintptr_t secondval = Memory::read<uint64_t>(entityList + 0x18);

    auto entity_size = firstval < secondval ? firstval : secondval;
    auto entity_array = firstval < secondval ? secondval : firstval;

    for (int i = 0; i < entity_size; i++)
    {
        BaseEntity* networkable = Memory::read<BaseEntity*>((uint64_t)entity_array + (0x20 + (i * 0x8)));
        if (!Memory::IsValidCheck(networkable))
            continue;
        //constexpr uint64_t TestHash = HASH_CTIME("LegacyShelter");

        /*if (Input::GetKey(f))
        {
            Log("\n %ls", networkable->get_name()->m_buffer);
        }*/
        //Log("\n %ls", networkable->get_name()->m_buffer);
        Vector3 pos{};
        bool posFetched = false;
        auto getPositionOnce = [&]() -> Vector3& {
            if (!posFetched) {
                pos = networkable->GetTransform()->GetPosition();
                posFetched = true;
            }
            return pos;
        };


        //if (hash == TestHash)
        //{
        //    uintptr_t priv = Memory::read<uintptr_t>(networkable + 0x2B0);
        //    if (Memory::IsValidCheck(priv)) {
        //        auto test = get(priv);

        //        Log("\n test - 0x%X", test);
        //    }

        //    continue;
        //}
        auto prefabID = networkable->prefabID();
       // auto entHash = networkable->GetClassName_();

        //if (Input::GetKey(KeyCode::h))
        //{
        //    auto test = networkable->get_name()->read_string();
        //    if (strcmp(test.c_str(), _("advancedblueprintfragment (world)")) == 0)
        //    {
        //        Log("\n advancedblueprintfragment prefabID %d", networkable->prefabID());
        //    }

        //    if (strcmp(test.c_str(), _("basicblueprintfragment (world)")) == 0)
        //    {
        //        Log("\n basicblueprintfragment prefabID %d", networkable->prefabID());
        //    }

        //    /*if (strcmp(test.c_str(), _("basicblueprintfragment (world)")) == 0)
        //    {
        //        Log("\n basicblueprintfragment prefabID", networkable->prefabID());
        //    }*/
        //}

        //auto entHash = networkable->GetClassName_();
        //if (HASH_RUNTIME(entHash) == HASH_CTIME("BuildingPrivlidge"))
        //{
        //    if (Input::GetKey(KeyCode::c))
        //    {
        //       // Material::New
        //        auto kl = il2cpp::FindClass("LootPanelToolCupboard", "");
        //        auto kl2 = detail::object_new(kl);

        //        using LocalP = void(*)(uintptr_t);
        //        LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("LootPanelToolCupboard"), _(".ctor"), 0, _(""), _("UnityEngine"), 0)));
        //        if (!Memory::IsValidCheck(localPlayerFunc))
        //            continue;

        //        static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

        //        detail::g_uwd_caller->call<void>(&func_info, kl2);

        //        using LocalP2 = void(*)(uintptr_t);
        //        LocalP2 localPlayerFunc2 = reinterpret_cast<LocalP2>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("LootPanelToolCupboard"), _("UpdateCosts"), 0, _(""), _("UnityEngine"), 0)));
        //        if (!Memory::IsValidCheck(localPlayerFunc2))
        //            continue;

        //        static auto func_info2 = detail::g_uwd_caller->generate(localPlayerFunc2);

        //        detail::g_uwd_caller->call<void>(&func_info2, kl2);

        //    }

        //    if (Input::GetKey(KeyCode::f)) {
        //        using il2cpp_initmethod = void(*)(uintptr_t list_wrapper);

        //        using EnsureListPopulated_t = void(*)(uintptr_t list_wrapper);
        //        using GetElementFunc_t = uintptr_t(*)(uintptr_t list_item_ptr);
        //        using ListMethodCall_t = uintptr_t(*)(uintptr_t obj, void* method_info);
        //        using CalculateUpkeep_t = void(*)(uintptr_t buildingPriv, uintptr_t list, uintptr_t zero);
        //        //LootPanelToolCupboard__UpdateCosts
        //        auto GameAssembly = m_game_assembly;

        //        uintptr_t il2cpp_init_method = GameAssembly + 0x7E5BD0;   // sub_18035BE70


        //        uintptr_t ensure_list_populated_addr = GameAssembly + 0x81EA10;   // sub_18081EA10
        //        uintptr_t get_element_func_addr = GameAssembly + 0x35BE70;   // sub_18035BE70
        //        uintptr_t list_method_call_addr = GameAssembly + 0x6D560B0;      // v17 = call(v13, methodInfo)
        //        uintptr_t calculate_upkeep_addr = GameAssembly + 0x2521EF0;      // BuildingPrivlidge__CalculateUpkeepCostAmounts

        //        static auto EnsureListPopulated = reinterpret_cast<EnsureListPopulated_t>(ensure_list_populated_addr);
        //        static auto GetElementFunc = reinterpret_cast<GetElementFunc_t>(get_element_func_addr);
        //        static auto ListMethodCall = reinterpret_cast<ListMethodCall_t>(list_method_call_addr);
        //        static auto CalculateUpkeep = reinterpret_cast<CalculateUpkeep_t>(calculate_upkeep_addr);
        //        static auto init_method = reinterpret_cast<il2cpp_initmethod>(il2cpp_init_method);


        //
        //        //48 8B 1D ?? ?? ?? ?? 48 83 7B 38 00 75 08 48 8B CB E8 ?? ?? ?? ?? 48 8B 43 38 48 8B 08 E8 ?? ?? ?? ?? 48 85 C0 0F 84 DE 0D 00 00
        //        uintptr_t list_wrapper = Memory::read<uintptr_t>(m_game_assembly + 0xD2651D0);
        //        //init_method(list_wrapper);

        //   /*     auto test = Memory::read<uintptr_t>(GameAssembly + 0xD53EFE0);
        //        if (!Memory::IsValidCheck(test))
        //        {
        //            init_method(list_wrapper);
        //            Memory::write<uintptr_t>(GameAssembly + 0xD53EFE0, 1);
        //            continue;
        //        }*/


        //        if (!Memory::IsValidCheck(list_wrapper))
        //        {
        //            continue;
        //        }
        //        Log("\n list_wrapper - 0x%X", list_wrapper);

        //        //48 8B 1D ?? ?? ?? ?? 48 83 7B 38 00 75 08 48 8B CB E8 ?? ?? ?? ?? 48 8B 43 38 48 8B 08 E8 ?? ?? ?? ?? 48 85 C0 0F 84 DE 0D 00 00
        //        // 
        //        // Step 1: Check if list_wrapper->items (offset 0x38 / 56) is populated
        //        uintptr_t internal_ptr = Memory::read<uintptr_t>(list_wrapper + 0x38);
        //        if (!Memory::IsValidCheck(internal_ptr))
        //        {
        //            EnsureListPopulated(list_wrapper);
        //            internal_ptr = Memory::read<uintptr_t>(list_wrapper + 0x38); // <- re-read after populating
        //            continue;
        //        }

        //        // Now check again
        //        if (!Memory::IsValidCheck(internal_ptr))
        //        {
        //            Log("\n internal_ptr nullptr");
        //            // still invalid, cannot proceed safely
        //            continue; // or handle error
        //        }

        //        // Step 2: Grab first element from the list
        //        uintptr_t list_item_ptr = Memory::read<uintptr_t>(
        //            Memory::read<uintptr_t>(list_wrapper + 0x38) // deref list_wrapper->0x38
        //        );

        //        if (!Memory::IsValidCheck(list_item_ptr))
        //            continue;

        //        uintptr_t v13 = GetElementFunc(list_item_ptr);
        //        if (!Memory::IsValidCheck(v13))
        //            continue;

        //        // if (!v13)
        //        //     goto LABEL_183;

        //        // Step 3: Resolve MethodInfo stored at (internal_ptr + 0x10)
        //        uintptr_t method_info = Memory::read<uintptr_t>(
        //            Memory::read<uintptr_t>(list_wrapper + 0x38) + 0x10
        //        );
        //        if (!Memory::IsValidCheck(method_info))
        //            continue;
        //        // Step 4: Call the object method to get usable list
        //        uintptr_t v17 = ListMethodCall(v13, (void*)method_info);
        //        if (!Memory::IsValidCheck(v17))
        //            continue;
        //        // Step 5: Call CalculateUpkeepCostAmounts
        //            ((uintptr_t)networkable, v17, 0);


        //        UnityList upkeep = UnityList(v17);

        //        for (int i = 0; i < upkeep.GetCount(); i++)
        //        {
        //            auto ent = upkeep.Get(i);
        //            if (!ent)
        //                continue;

        //            float amount = Memory::read<float>((uintptr_t)ent + 0x18);

        //            Log("\n amount - %f", amount);
        //        }

        //   }

        //    continue;
        //}

        if (Settings::DroppedItems::Enabled)
        {
            auto entHash = networkable->GetClassName_();

            if (HASH_RUNTIME(entHash) == HASH_CTIME("DroppedItem"))
            {
                PlayerItem* item_ = networkable->worldItem();
                if (!Memory::IsValidCheck(item_))
                    continue;

                auto pos = networkable->GetTransform()->GetPosition();
                if (!pos.IsValid())
                    continue;

                ItemDefinition* info = item_->get_definition();
                if (!Memory::IsValidCheck(info))
                    continue;

                auto category = info->category();

                Item item{};
                item.amount = Memory::read<int>(item_ + Offsets::Item::Amount);
                item.namePool = info->GetDisplayName();
                item.category = (ItemCategory)category;
                item.entity = (BaseEntity*)networkable;
                item.prefabId = networkable->prefabID();
                item.position = item.entity->GetTransform()->GetPosition();
                item.distance = currentLocalPosition.Distance(item.position);

                items.emplace_back(item);
            }
        }

        if (Settings::Vehicles::PatrolHelicopter)
        {
            auto entHash = networkable->GetClassName_();
            if (HASH_RUNTIME(entHash) == HASH_CTIME("PatrolHelicopter"))
            {

                Vehicle vehicle{};
                vehicle.entity = (BaseEntity*)networkable;
                vehicle.prefabId = networkable->prefabID();
                vehicle.position = vehicle.entity->GetTransform()->GetPosition();
                vehicle.distance = currentLocalPosition.Distance(vehicle.position);
                vehicles.emplace_back(vehicle);
                continue;
            }
        }

      /*  if (hash == ItemContainerHash)
        {
            if (Settings::Backpacks::Enabled == false)
                continue;

            Backpack backpack{};
            backpack.entity = (BaseEntity*)networkable;
            backpack.prefabId = networkable->prefabID();
            Log("\n ItemContainerid : %d", backpack.prefabId);
            backpack.position = getPositionOnce();
            backpack.distance = currentLocalPosition.Distance(backpack.position);

            if (backpack.distance > Settings::Backpacks::Distance)
                continue;

            backpacks.emplace_back(backpack);

            continue;
        }*/

        if (prefabID == 1519640547 || prefabID == 545786656)
        {
            if (Settings::Backpacks::Enabled == false)
                continue;

            Backpack backpack{};
            backpack.entity = (BaseEntity*)networkable;
            backpack.prefabId = networkable->prefabID();
           // Log("\n DroppedItemContainerid : %d", backpack.prefabId);

            backpack.position = getPositionOnce();
            backpack.distance = currentLocalPosition.Distance(backpack.position);

            if (backpack.distance > Settings::Backpacks::Distance)
                continue;

            backpacks.emplace_back(backpack);

            continue;
        }
       /* auto entHash = networkable->GetClassName_();
        if (HASH_RUNTIME(entHash) == HASH_CTIME("PlayerCorpse"))
        {
            Log("\n corpseid : %d", networkable->prefabID());
            continue;
        }*/
        if (Settings::Corpse::Enabled)
        {
            auto entHash = networkable->GetClassName_();
            if (HASH_RUNTIME(entHash) == HASH_CTIME("PlayerCorpse"))
            {
                if (Settings::Corpse::Enabled == false)
                    continue;

                Corpse corpse{};
                corpse.entity = (BaseEntity*)networkable;
                corpse.prefabId = networkable->prefabID();
                //  Log("\n corpseid : %d", corpse.prefabId);

                corpse.position = getPositionOnce();
                corpse.distance = currentLocalPosition.Distance(corpse.position);

                if (corpse.distance > Settings::Corpse::Distance)
                    continue;

                corpses.emplace_back(corpse);
                continue;
            }
       }


        switch (prefabID)
        {
        case -1039821371:// prefabID -1039821371
        {
            if (!Settings::Collectibles::Enabled)
                continue;

            Collectible collectible{};
            collectible.entity = (BaseEntity*)networkable;
            collectible.prefabId = networkable->prefabID();
            collectible.position = getPositionOnce();
            collectible.distance = currentLocalPosition.Distance(collectible.position);
            collectibles.emplace_back(collectible);
            continue;
        }
        case 120188964: // case -120188964:
        {
            if (!Settings::Collectibles::Enabled)
                continue;

            Collectible collectible{};
            collectible.entity = (BaseEntity*)networkable;
            collectible.prefabId = networkable->prefabID();
            collectible.position = getPositionOnce();
            collectible.distance = currentLocalPosition.Distance(collectible.position);
            collectibles.emplace_back(collectible);
            continue;
        }
        case player::player:
        case player::scientistnpc_arena:
        case player::scientistnpc_cargo:
        case player::scientistnpc_cargo_turret_any:
        case player::scientistnpc_cargo_turret_lr300:
        case player::scientistnpc_ch47_gunner:
        case player::scientistnpc_excavator:
        case player::scientistnpc_full_any:
        case player::scientistnpc_full_lr300:
        case player::scientistnpc_full_mp5:
        case player::scientistnpc_full_pistol:
        case player::scientistnpc_full_shotgun:
        case player::scientistnpc_heavy:
        case player::scientistnpc_heavy2:
        case player::scientistnpc_junkpile_pistol:
        case player::scientistnpc_oilrig:
        case player::scientistnpc_bradley:
        case player::scientistnpc_bradley_heavy:
        case player::scientistnpc_outbreak:
        case player::scientistnpc_patrol_arctic:
        case player::scientistnpc_patrol:
        case player::scientistnpc_peacekeeper:
        case player::scientistnpc_roam:
        case player::scientistnpc_roam_nvg_variant:
        case player::scientistnpc_roamtethered:
        case player::npc_tunneldweller:
        case player::npc_bandit_guard:
        case player::npc_underwaterdweller:
        case player::bottest:
        case player::scarecrow:
        {
            auto entity = (BasePlayer*)networkable;

            if (entity == Core::LocalPlayer)
                continue;

            auto isNpc = prefabID != 0xF4E1D514;

            // every real player the client has been sent goes in the menu's list, drawn or not
            if (!isNpc)
            {
                const std::string steamId = entity->get_userIDString()->read_string();
                auto it = std::find_if(Core::PlayerList.begin(), Core::PlayerList.end(),
                    [&](const PlayerListStruct& p) { return p.steamId == steamId; });
                const std::string grid = TerrainMeta::GetGridFromPosTest(entity->GetTransform()->GetPosition()).c_str();

                if (it != Core::PlayerList.end())
                    it->lastSeenGrid = grid;
                else if (const char* name = GetPlayerName(entity, isNpc))
                {
                    PlayerListStruct list;
                    list.name = name;
                    list.steamId = steamId;
                    list.lastSeenGrid = grid;
                    list.isFriend = IsIgnored(steamId);
                    Core::PlayerList.emplace_back(std::move(list));
                }
            }

            if (isNpc && !Settings::Players::DrawScientist)
                continue;

            if (entity->IsSleeping() && !Settings::Players::DrawSleepers)
            {
                continue;
            }

            bool inSafeZone = entity->get_playerFlags() & PlayerFlags::SafeZone;
            if (inSafeZone && !Settings::Players::DrawSafeZone)
                continue;


            if (entity->IsWounded() && !Settings::Players::DrawWounded)
                continue;

            if (entity->IsDead())
            {
                //Core::AimbotPrioritySteamID.clear();
                continue;
            }


            Player player{};


            if (player.namePool == nullptr)
                player.namePool = GetPlayerName(entity, isNpc);

            if (player.steamID.empty())
                player.steamID = entity->get_userIDString()->read_string();

            if (player.namePool == nullptr)
                continue;

            if (isNpc)
            {
                NPCCount++;
            }
            else
            {
                PlayerCount++;
            }

            player.entity = (BasePlayer*)networkable;
            player.position = player.entity->GetTransform()->GetPosition();
            player.distance = currentLocalPosition.Distance(player.position);


            if (Settings::Players::LimitPlayerDistance && player.distance > Settings::Players::PlayerDistance)
            {
                continue;
            }

            players.emplace_back(player);
            continue;
        }
        case ore::metal:
        case ore::metal2:
        case ore::metal3:
        case ore::metal4:
        case ore::sulfur:
        case ore::sulfur2:
        case ore::sulfur3:
        case ore::sulfur4:
        case ore::stone:
        case ore::stone2:
        case ore::stone3:
        case ore::stone4:
        {
            if (!Settings::Ores::Enabled)
                continue;

            if (Settings::Ores::ShowOnTool)
            {
                if (const auto test = Core::LocalPlayer->GetHeldEntity())
                {
                    bool Skip = false;

                    switch (test->GetOwnerItemDefinition()->itemid())
                    {
                    case -1506397857: //salvaged hammer
                    case -1780802565: //icepick
                    case 171931394: //stone pickaxe
                    case 236677901: //lumberjack pickaxe
                    case -1302129395: //pickaxe
                    case -1360171080: //concrete pickaxe
                    case 1561022037: //abyss pickaxe
                    case 1488979457: //jackhammer
                    case 963906841: //rock
                    {
                        Skip = true;
                        break;
                    }
                    default:
                    {
                        Skip = false;
                    }
                    }

                    if (!Skip)
                    {
                        continue;
                    }
                }
                else
                {
                    continue;
                }
            }

            OreResource ore{};

            ore.entity = (BaseEntity*)networkable;
            ore.prefabId = networkable->prefabID();
            ore.position = getPositionOnce();
            ore.distance = currentLocalPosition.Distance(ore.position);
            ores.emplace_back(ore);
            continue;
        }
        case collectable::pumpkin:
        case collectable::berry_black:
        case collectable::berry_blue:
        case collectable::berry_green:
        case collectable::berry_red:
        case collectable::berry_white:
        case collectable::berry_yellow:
        case collectable::corn:
        case collectable::hemp:
        case collectable::mushroom1:
        case collectable::mushroom2:
        case collectable::potato:
        case collectable::collectMetal:
        case collectable::collectStone:
        case collectable::collectSulfur:
        case collectable::collectWood:
        case halloween::woodcross:
        case halloween::metalcross:
        case halloween::stonegrave:
        case halloween::easteregg:
        case halloween::spideregg:
        {
            if (!Settings::Collectibles::Enabled)
                continue;

            Collectible collectible{};
            collectible.entity = (BaseEntity*)networkable;
            collectible.prefabId = networkable->prefabID();
            collectible.position = getPositionOnce();
            collectible.distance = currentLocalPosition.Distance(collectible.position);
            collectibles.emplace_back(collectible);
            continue;
        }
        }
    }

    std::ranges::sort(players, {}, &Player::distance);
    std::ranges::sort(oreHotSpots, {}, & OreResource::distance);
    std::ranges::sort(treeMarker, {}, & OreResource::distance);
    std::ranges::sort(vehicles, {}, & Vehicle::distance);

    std::ranges::sort(ores, {}, &OreResource::distance);
    std::ranges::sort(collectibles, {}, &Collectible::distance);
    std::ranges::sort(corpses, {}, &Corpse::distance);
    std::ranges::sort(backpacks, {}, &Backpack::distance);
    std::ranges::sort(items, {}, & Item::distance);

   // std::ranges::sort(bases, {}, &Base::distance);
}