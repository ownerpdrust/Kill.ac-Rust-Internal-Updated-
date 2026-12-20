#include "pch.h"

void DrawOres::Draw()
{
	using namespace prefabs;

	if (!Memory::IsValidCheck(Core::LocalPlayer))
		return;

	if (!Memory::IsValidCheck(Core::MainCamera))
		return;

	int  clutterIdx = 0;
	auto drawOre = [&](const char* name, OreResource& item, bool enabled, ImColor clr) -> void {

		if (!enabled)
			return;

		if (!item.position.IsValid())
			return;

		if (item.distance > Settings::Ores::Distance.value)
			return;

		DrawDefault(name, item.position, clr, item.distance, false, 100.f, 200.f);
		clutterIdx++;
		};


	for (auto& ore : Cache::ores)
	{
		switch (ore.prefabId)
		{
		case 960501790:  // stone
		case 4124824587: // stone
		case 266547145:  // stone
		case 723721358:  // stone
			drawOre(_("Stone Ore"), ore, Settings::Ores::StoneEnabled.value, *Settings::Ores::StoneColor.value.ToImColor());
			break;
		case 152562243:  // sulfur
		case 3058967796: // sulfur
		case 1227527004: // sulfur
		case 2204178116: // sulfur
			drawOre(_("Sulfur Ore"), ore, Settings::Ores::SulfurEnabled.value, *Settings::Ores::SulfurColor.value.ToImColor());
			break;
		case 3327726152: // metal
		case 3774647716: // metal
		case 4225479497: // metal
		case 3345228353: // metal
			drawOre(_("Metal Ore"), ore, Settings::Ores::MetalEnabled.value, *Settings::Ores::MetalColor.value.ToImColor());
			break;
		default:
			break;
		}
	}
}