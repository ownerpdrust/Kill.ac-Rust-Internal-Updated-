#include "pch.h"

Camera* Camera::GetMain()
{
    ILCall(Camera*, Camera * (*)(), "Camera", "get_main", 0, "UnityEngine", );
}

float Camera::get_fov()
{
    ILCall(float, float(*)(void*), "Camera", "get_fieldOfView", 0, "UnityEngine", this);
}
float Camera::get_aspect()
{
    ILCall(float, float(*)(void*), "Camera", "get_aspect", 0, "UnityEngine", this);
}

void Camera::set_aspect(float value)
{
    ILCall(void, void(*)(void*, float), "Camera", "set_aspect", 1, "UnityEngine", this, value);
}

Rect Camera::GetPixelRect()
{
    //ILCall(Rect, "Camera", "get_pixelRect", "UnityEngine", "", this);
    using LOS = Rect(*)(Camera*);
    static  LOS addr = reinterpret_cast<LOS>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Camera"), _("get_pixelRect"), _("UnityEngine"), 0)));
    if (!Memory::IsValidCheck(addr))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(addr);
    Rect data;
    detail::g_uwd_caller->call<void>(&func_info, &data, this);
    return data;
}

Vector3 Camera::WorldToScreenPoint(Vector3 point)
{
    if (!Memory::IsValidCheck(this))
        return Vector3();

    using LOS = Vector3(*)(Camera*, Vector3);
    static LOS LineOfSightFunc = reinterpret_cast<LOS>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Camera"), _("WorldToScreenPoint"), _("UnityEngine"), 1)));
    if (!Memory::IsValidCheck(LineOfSightFunc))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(LineOfSightFunc);

    Vector3 data;
    detail::g_uwd_caller->call<void>(&func_info, &data, this, &point);
    return data;
}

bool Camera::WorldToScreenVec2Ex(std::array<Vector3, 8>& positions, std::array<Vector3, 8>& screenPos, Rect& screen)
{
    if (!Memory::IsValidCheck(this))
        return {};

    int        offCount = 0;

    for (int i = 0; i < positions.size(); i++)
    {
        auto       vec = this->WorldToScreenPoint(positions[i]);
        const bool isOff = (vec.z < (0.001f)) || (screen.Contains(vec) == false);

        if (isOff)
            offCount++;
        vec.y = screen.hei - vec.y;
        screenPos[i] = vec;
    }

    if (offCount == 8)
        return false;

    return true;
}


bool Camera::WorldToScreen(Vector3 position, Vector3& screen_point) {
    if (!Memory::IsValidCheck(this))
        return false;

    // through the game's own projection, as Novacaine does: the old matrix pointer chain is gone
    const Vector3 point = this->WorldToScreenPoint(position);
    if (point.z < 0.001f)
        return false;

    screen_point.x = std::floorf(point.x);
    screen_point.y = std::floorf(Screen::GetHeight() - point.y);
    screen_point.z = point.z;
    return true;
}

Vector2 Camera::WorldToScreen(Vector3 worldPosition)
{
    auto screenPosition = this->WorldToScreenPoint(worldPosition);
    screenPosition.y = ((float)Screen::GetHeight()) - screenPosition.y;

    if (screenPosition.z < 0.001f)
        return Vector2();

    return Vector2(screenPosition.x, screenPosition.y);
}

bool Camera::WorldToScreen(const Vector3& position, Vector2& screen_point)
{
    if (!Memory::IsValidCheck(this))
        return {};

    //   auto screen = this->GetPixelRect();

    auto vec = this->WorldToScreenPoint(position);

    if (vec.z < (0.001f))
        return false;

    // if (screen.Contains(vec) == false)
     //   return false;

    screen_point = { vec.x, Screen::GetHeight() - vec.y };
    return true;
}

