#include "pch.h"

void DrawInventory::Draw()
{
    static ImVec2 pos = ImVec2(50.0f, 50.0f);
    static bool dragging = false;
    static ImVec2 dragOffset = ImVec2(0, 0);

    if (!Core::IsConnected)
        return;

    if (!Settings::Players::PlayerInventory)
        return;

    if (!Core::HotbarTarget.IsValid())
        return;

    auto inventory = Core::HotbarTarget.TargetPlayer->GetInventory();
    if (!Memory::IsValidCheck(inventory))
        return;

    auto belt = Memory::read<uintptr_t>(inventory + Offsets::PlayerInventory::ContainerBelt);
    if (!Memory::IsValidCheck(belt))
        return;

    uintptr_t itemList2 = Memory::read<uintptr_t>(belt + Offsets::ItemContainer::ItemList);
    if (!Memory::IsValidCheck(itemList2))
        return;

    auto itemList = UnityList(itemList2);
    auto drawList = ImGui::GetBackgroundDrawList();

    if (Settings::Players::HotbarStyle == 0)
    {
        // new style: six slots with the name above, items in the slot they're really in
        constexpr float slot = 40.f, pitch = 46.f, row = pitch * 5.f + slot, top = 16.f;
        static ImVec2 at = ImVec2((ImGui::GetIO().DisplaySize.x - row) * 0.5f, 40.f);
        static bool held = false;
        static ImVec2 grab = ImVec2(0, 0);

        const ImVec2 cursor = ImGui::GetMousePos();
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && cursor.x >= at.x && cursor.x <= at.x + row &&
            cursor.y >= at.y && cursor.y <= at.y + top + slot)
        {
            held = true;
            grab = ImVec2(cursor.x - at.x, cursor.y - at.y);
        }
        if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
            held = false;
        if (held)
            at = ImVec2(cursor.x - grab.x, cursor.y - grab.y);

        const ImU32 white = IM_COL32(235, 235, 235, 255), black = IM_COL32(0, 0, 0, 200);
        const std::string name = to_ansi(Core::HotbarTarget.TargetPlayer->get_displayName()->m_buffer);
        // the small smooth font of the reference, not the menu's pixel one
        constexpr float text = 10.f;
        auto width_of = [&](const char* s) { return defaultFont->CalcTextSizeA(text, FLT_MAX, 0.f, s).x; };
        const float nameX = floorf(at.x + (row - width_of(name.c_str())) * 0.5f);
        drawList->AddText(defaultFont, text, ImVec2(nameX + 1.f, at.y + 4.f), black, name.c_str());
        drawList->AddText(defaultFont, text, ImVec2(nameX, at.y + 3.f), white, name.c_str());

        for (int i = 0; i < 6; ++i)
        {
            const ImVec2 min(at.x + i * pitch, at.y + top);
            drawList->AddRectFilled(min, ImVec2(min.x + slot, min.y + slot), IM_COL32(30, 33, 38, 190), 4.f);
        }

        for (int i = 0; i < itemList.GetCount(); ++i)
        {
            auto item = (PlayerItem*)itemList.Get(i);
            if (!Memory::IsValidCheck(item))
                continue;

            const int position = Memory::read<int>((uintptr_t)item + Offsets::Item::position);
            if (position < 0 || position > 5)
                continue;
            const ImVec2 min(at.x + position * pitch, at.y + top);

            auto sprite = item->GetIconSprite();
            if (Memory::IsValidCheck(sprite))
            {
                auto texture = sprite->GetTexture();
                if (Memory::IsValidCheck(texture))
                    drawList->AddImage(texture, ImVec2(min.x + 4.f, min.y + 4.f), ImVec2(min.x + 36.f, min.y + 36.f));
            }

            const int amount = Memory::read<int>((uintptr_t)item + Offsets::Item::Amount);
            if (amount > 1)
            {
                char count[16];
                sprintf_s(count, _("%d"), amount);
                const ImVec2 corner(floorf(min.x + slot - 4.f - width_of(count)), min.y + slot - 12.f);
                drawList->AddText(defaultFont, text, ImVec2(corner.x + 1.f, corner.y + 1.f), black, count);
                drawList->AddText(defaultFont, text, corner, white, count);
            }
        }
        return;
    }

    float width = 150.0f;
    float height = 20.0f + (itemList.GetCount() * 18.0f);

    ImVec2 mouse = ImGui::GetMousePos();
    bool hovered = (mouse.x >= pos.x && mouse.x <= pos.x + width &&
        mouse.y >= pos.y && mouse.y <= pos.y + height);

    // --- Dragging ---
    if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        dragging = true;
        dragOffset = ImVec2(mouse.x - pos.x, mouse.y - pos.y);
    }
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
        dragging = false;

    if (dragging)
        pos = ImVec2(mouse.x - dragOffset.x, mouse.y - dragOffset.y);

    // --- Background ---
    drawList->AddRectFilled(
        pos,
        ImVec2(pos.x + width, pos.y + height),
        IM_COL32(25, 25, 25, 180),
        5.0f
    );

    // --- Player name ---
    std::string playerName = to_ansi(Core::HotbarTarget.TargetPlayer->get_displayName()->m_buffer);
    ImVec2 nameSize = ImGui::CalcTextSize(playerName.c_str());
    float textX = pos.x + (width - nameSize.x) * 0.5f;
    drawList->AddText(ImVec2(textX, pos.y + 2.0f), IM_COL32(255, 255, 255, 255), playerName.c_str());

    // --- Separator ---
    ImU32 colorStart = IM_COL32(255, 0, 0, 255);
    ImU32 colorEnd = IM_COL32(201, 0, 84, 255);
    float lineY = pos.y + 15.0f;
    drawList->AddRectFilledMultiColor(
        ImVec2(pos.x + 5, lineY),
        ImVec2(pos.x + width - 5, lineY + 1.0f),
        colorStart, colorEnd, colorEnd, colorStart
    );

    // --- Items ---
    float itemY = lineY + 6.0f;
    const float iconSize = 14.0f; // small icon size

    for (int i = 0; i < itemList.GetCount(); ++i)
    {
        auto item = (PlayerItem*)itemList.Get(i);
        if (!Memory::IsValidCheck(item))
            continue;

        ItemDefinition* def = Memory::read<ItemDefinition*>((uintptr_t)item + Offsets::Item::definition);
        if (!Memory::IsValidCheck(def))
            continue;

        int amount = Memory::read<int>((uintptr_t)item + Offsets::Item::Amount);
        std::string itemName = def->GetDisplayName()->read_string();
        if (itemName.empty())
            continue;

        // Get icon sprite
        auto sprite = item->GetIconSprite();
        if (Memory::IsValidCheck(sprite))
        {
            auto texture = sprite->GetTexture();
            if (Memory::IsValidCheck(texture))
            {
                ImVec2 iconPos(pos.x + 6.0f, itemY - 1.0f);
                drawList->AddImage(
                    texture,
                    iconPos,
                    ImVec2(iconPos.x + iconSize, iconPos.y + iconSize),
                    ImVec2(0, 0),
                    ImVec2(1, 1),
                    IM_COL32(255, 255, 255, 255)
                );
            }
        }

        // Draw text
        char buf[64];
        sprintf_s(buf, _("%s x%d"), itemName.c_str(), amount);

        ImVec2 textSize = ImGui::CalcTextSize(buf);
        float itemX = pos.x + iconSize + 10.0f; // offset text after icon
        drawList->AddText(ImVec2(itemX, itemY + 1.0f), IM_COL32(220, 220, 220, 255), buf);

        itemY += 16.0f;
    }
}