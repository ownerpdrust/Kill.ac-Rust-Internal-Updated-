#pragma once
inline void RenderTextCenter(Vector2 centerPos, const char* str, ImColor color = ImColor(255, 255, 255), bool background = false,
    ImColor outlineColor = ImColor(0, 0, 0))
{
    if (!str)
        return;

    ImVec2 textSize = ImGui::CalcTextSize(str);
    ImVec2 screenPos = ImVec2(centerPos.x - textSize.x / (2.f), centerPos.y);


    Renderer::RenderTextOutline(screenPos, color, outlineColor, str);
}
inline float Remap(float value, float inputStart, float inputEnd, float outputStart, float outputEnd)
{
    float result = (value - inputStart) / (inputEnd - inputStart) * (outputEnd - outputStart) + outputStart;
    return result;
}
inline float RenderGetTextWidth(const char* text)
{
    ImFont* font = ImGui::GetFont(); // Use currently active font
    if (!font || !text)
        return 0.f;
    return font->CalcTextSizeA(font->FontSize, FLT_MAX, 0.0f, text).x;
}
inline bool DrawDefault(const char* str, const Vector3& pos, const ImColor& clr, const float& distance, bool hpBar = false, float xp = 100.f, float maxxp = 200.f)
{
    if (!Memory::IsValidCheck(Core::MainCamera))
        return false;

    Vector2 screenPos;
    if (Core::MainCamera->WorldToScreen(pos, screenPos))
    {
        char distBuff[8];
        sprintf_s(distBuff, _("%dm"), (int)distance);

        // Draw name
        RenderTextCenter(screenPos, str, clr);

        // Move down by text height + small gap
        float textHeight = ImGui::CalcTextSize(str).y;
        screenPos.y += textHeight + 2.0f; // padding

        if (hpBar)
        {
            // Calculate width based on name text
            float textWidth = RenderGetTextWidth(str);

            float barHeight = 4.f;
            float barX = screenPos.x - (textWidth / 2.f);
            float barY = screenPos.y;

            // Background bar
            ImGui::GetBackgroundDrawList()->AddRectFilled(
                ImVec2(barX, barY),
                ImVec2(barX + textWidth, barY + barHeight),
                ImColor(50, 50, 50, 200)
            );

            // Filled HP bar
            float barWidth = (xp / maxxp) * textWidth;
            ImGui::GetBackgroundDrawList()->AddRectFilled(
                ImVec2(barX, barY),
                ImVec2(barX + barWidth, barY + barHeight),
                ImColor(100, 255, 100, 255)
            );

            // Move below health bar for distance text
            screenPos.y += barHeight + 3;
        }

        // Draw distance text after health bar
        RenderTextCenter(screenPos, distBuff, clr);

        return true;
    }
    return false;
}
class ChamHandler : public Singleton<ChamHandler> {
public:
    Shader* DiffuseShader;
    Material* DiffuseMat;

    Shader* RainbowShader;
    Material* RainbowMat;

    Shader* PinkShader;
    Material* PinkMat;

    Shader* PinkOrangeShader;
    Material* PinkOrangeMat;

    Shader* RedPinkShader;
    Material* RedPinkMat;
public:
    void SetIfNotExist();
    // the chams in the order the menu lists them
    void Pick(int type, Shader*& shader, Material*& material);
    void Clear();
} inline* m_chamHandler;

struct CachedRecoilProperties
{
    float recoilYawMin = 0.f;
    float recoilYawMax = 0.f;
    float recoilPitchMin = 0.f;
    float recoilPitchMax = 0.f;

    bool automatic = false;
    float fireRate = 0.f;

    bool Filled = false;
};

inline std::unordered_map<uintptr_t, CachedRecoilProperties> RecoilMap{};
//class BaseViewModel {
//public:
//    static BaseViewModel* GetActiveModel();
//};


class DrawChams {
public:
    void DrawPlayers(BasePlayer* player);
    void DrawHandChams();
};
inline bool isMapOpen = false;
namespace Drawing
{
	void DrawPlayers();
    void DrawRaid();
    void DrawDroppedItems();
}