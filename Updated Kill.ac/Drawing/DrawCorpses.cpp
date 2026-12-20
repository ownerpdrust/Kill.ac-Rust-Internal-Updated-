#include "pch.h"

void DrawCorpses::Draw()
{
    if (!Core::IsConnected)
        return;

    char buf[48];

    for (const auto& backpack : Cache::backpacks)
    {
        using namespace prefabs;
        ImColor color = *Settings::Backpacks::BackpackColor.value.ToImColor();

        DrawDefault(_("Backpack"), backpack.position, color, backpack.distance);
    }


    for (const auto& corpse : Cache::corpses)
    {
        using namespace prefabs;

        if (Settings::Corpse::Name)
        {
            // TODO: CACHE THOSE NAMES!! ALL NEEDED INFO IN PLAYER CORPSE
            auto cc = (PlayerCorpse_o*)corpse.entity;
            auto strr = Cache::GetCorpseName(cc);

            sprintf_s(buf, _("Corpse [%s]"), strr);
            ImColor color = *Settings::Corpse::CorpseColor.value.ToImColor();

            DrawDefault(buf, corpse.position, color, corpse.distance);
        }
        else
        {
            ImColor color = *Settings::Corpse::CorpseColor.value.ToImColor();

            DrawDefault(_("Corpse"), corpse.position, color, corpse.distance);
        }
    }
}