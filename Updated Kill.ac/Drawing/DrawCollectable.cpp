#include "pch.h"

void DrawCollectable::Draw()
{
	if (!Core::IsConnected)
		return;

	if (!Memory::IsValidCheck(Core::LocalPlayer))
		return;

	if (!Memory::IsValidCheck(Core::MainCamera))
		return;


	int clutterIdx = 0;
	auto drawCollectible = [&](const char* name, Collectible& item, bool option, ImColor clr) -> void {
		if (!option)
			return;

		if (!item.position.IsValid())
			return;

		if (item.distance > Settings::Collectibles::Distance)
			return;

		auto col = clr;
		if (Settings::Collectibles::Fade)
		{
			col.Value.w = Remap(item.distance, 0.f, Settings::Collectibles::Distance, 1.f, 0.f);
		}

		DrawDefault(name, item.position, col, item.distance, false, 100.f, 200.f);
		clutterIdx++;
		};


	if (Settings::DroppedItems::Enabled)
	{
		char buf[64];
		for (const auto& item : Cache::items)
		{
			if (!Memory::IsValidCheck(item.entity))
				continue;

			if (!Memory::IsValidCheck(item.namePool))
				continue;


			auto category = item.category;

			if (category == ItemCategory::Weapon && !Settings::DroppedItems::ShowWeapons)
				continue;

			if (category == ItemCategory::Ammunition && !Settings::DroppedItems::ShowAmmo)
				continue;

			if (category == ItemCategory::Attire && !Settings::DroppedItems::ShowAttire)
				continue;

			if (category == ItemCategory::Common && !Settings::DroppedItems::ShowCommon)
				continue;

			if (category == ItemCategory::Food && !Settings::DroppedItems::ShowFood)
				continue;

			if (category == ItemCategory::Items && !Settings::DroppedItems::ShowItems)
				continue;

			if (category == ItemCategory::Medical && !Settings::DroppedItems::ShowMedical)
				continue;

			if (category == ItemCategory::Misc && !Settings::DroppedItems::ShowMisc)
				continue;

			if (category == ItemCategory::Resources && !Settings::DroppedItems::ShowResource)
				continue;

			if (category == ItemCategory::Tool && !Settings::DroppedItems::ShowTool)
				continue;

			if (category == ItemCategory::Traps && !Settings::DroppedItems::ShowTraps)
				continue;

			if (category == ItemCategory::_Component && !Settings::DroppedItems::ShowComps)
				continue;


			using namespace prefabs;


			// auto name = g_cache.GetString(item.namePoolID);

			if (item.amount > 1)
			{
				sprintf_s(buf, _("%s (%dx)"), item.namePool->c_str().c_str(), item.amount);
				drawCollectible(buf, (Collectible)item, Settings::DroppedItems::Enabled, (item.category == ItemCategory::Weapon ? *Settings::DroppedItems::WeaponColor.value.ToImColor() : *Settings::DroppedItems::OtherColor.value.ToImColor()));

			}
			else
			{
				drawCollectible(item.namePool->c_str().c_str(), (Collectible)item, Settings::DroppedItems::Enabled, (item.category == ItemCategory::Weapon ? *Settings::DroppedItems::WeaponColor.value.ToImColor() : *Settings::DroppedItems::OtherColor.value.ToImColor()));
			}
		}
	}


	if (!Settings::Collectibles::Enabled)
		return;

	for (auto& collectible : Cache::collectibles)
	{
		using namespace prefabs;

		switch (collectible.prefabId)
		{
		case -1039821371:
			drawCollectible(_("Basic Blueprint Fragment"), collectible, Settings::Collectibles::BasicBlueprint, *Settings::Collectibles::BasicBlueprintColor.value.ToImColor());
			break;
		case 120188964:
			drawCollectible(_("Advanced Blueprint Fragment"), collectible, Settings::Collectibles::AdvancedBlueprint, *Settings::Collectibles::AdvancedBlueprintColor.value.ToImColor());
			break;
		case collectable::berry_black:
			drawCollectible(_("Black Berry"), collectible, Settings::Collectibles::BlackBerry, *Settings::Collectibles::BlackBerryColor.value.ToImColor());
			break;
		case collectable::berry_blue:
			drawCollectible(_("Blue Berry"), collectible, Settings::Collectibles::BlueBerry, *Settings::Collectibles::BlueBerryColor.value.ToImColor());
			break;
		case collectable::berry_green:
			drawCollectible(_("Green Berry"), collectible, Settings::Collectibles::GreenBerry, *Settings::Collectibles::GreenBerryColor.value.ToImColor());
			break;
		case collectable::berry_red:
			drawCollectible(_("Red Berry"), collectible, Settings::Collectibles::RedBerry, *Settings::Collectibles::RedBerryColor.value.ToImColor());
			break;
		case collectable::berry_white:
			drawCollectible(_("White Berry"), collectible, Settings::Collectibles::WhiteBerry, *Settings::Collectibles::WhiteBerryColor.value.ToImColor());
			break;
		case collectable::berry_yellow:
			drawCollectible(_("Yellow Berry"), collectible, Settings::Collectibles::YellowBerry, *Settings::Collectibles::YellowBerryColor.value.ToImColor());
			break;
		case collectable::collectMetal:
			//drawCollectible(_("Metal"), collectible, vis.colors.metal);
			break;
		case collectable::collectStone:
			//drawCollectible(_("Stone"), collectible, vis.colors.stone);
			break;
		case collectable::collectSulfur:
			//drawCollectible(_("Sulfur"), collectible, vis.colors.sulfur);
			break;
		case halloween::easteregg:
		{
			//drawCollectible(_("Easter Egg"), collectible, vis.colors.easterEgg);
			/*if (vis.general.CollectEasterEgg)
			{
				auto distance = collectible.distance;

				if (distance <= 4.f)
				{
					auto weapon = Global::LocalPlayer->GetHeldEntity();
					if (Memory::IsValidCheck(weapon))
					{
						auto uid = weapon->prefabID();

						if (uid == 557749706)
						{
							weapon->ServerRPC(string_t::make(_("RPC_Pickup")));
						}
					}

				}
			}*/
			break;
		}

		case collectable::collectWood:
			//drawCollectible(_("Wood"), collectible, vis.colors.wood);
			break;
		case collectable::corn:
			drawCollectible(_("Corn"), collectible, Settings::Collectibles::Corn, *Settings::Collectibles::CornColor.value.ToImColor());
			break;
		case collectable::potato:
			drawCollectible(_("Potato"), collectible, Settings::Collectibles::Potato, *Settings::Collectibles::PotatoColor.value.ToImColor());
			break;
		case collectable::pumpkin:
			drawCollectible(_("Pumpkin"), collectible, Settings::Collectibles::Pumpkin, *Settings::Collectibles::PumpkinColor.value.ToImColor());
			break;
		case collectable::hemp:
			drawCollectible(_("Hemp"), collectible, Settings::Collectibles::Hemp, *Settings::Collectibles::HempColor.value.ToImColor());
			break;
		case collectable::mushroom1:
		case collectable::mushroom2:
			drawCollectible(_("Mushroom"), collectible, Settings::Collectibles::Mushroom, *Settings::Collectibles::MushroomColor.value.ToImColor());
			break;
		default:
			break;
		}
	}
}