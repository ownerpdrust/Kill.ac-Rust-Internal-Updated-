#include "pch.h"

bool GamePhysics::LineOfSight(Vector3 a1, Vector3 a2, int a3, float a4, float a5, float a6, BasePlayer* a7)
{
    // Projectile::Update->UpdateVel->DoVelocityUpdate
    //         return {};

    using LOS = bool(*)(Vector3, Vector3, int, float, float, float, void*);
    static LOS LineOfSightFunc = reinterpret_cast<LOS>(m_game_assembly + Offsets::GamePhysics::LineOfSightInternal);
    if (!Memory::IsValidCheck(LineOfSightFunc))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(LineOfSightFunc);

    // Call the function and get an integer result
    auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, &a1, &a2, a3, a4, a5, a6);
    unsigned char result = (unsigned char)(aaaaa & 0xFF);

    return result;      // Return true if shifted value is non-zero, otherwise false
}

bool GamePhysics::LineOfSightInternal(Vector3 a, Vector3 b, int layerMask, float radius, float padding0, float padding1)
{
    return GamePhysics::LineOfSight(a, b, layerMask, radius, padding0, padding1, nullptr);
}

bool GamePhysics::PLOS( Vector3 p0, Vector3 p1, int layerMask, float padding0, float padding1 )
{
    return LineOfSightInternal( p0, p1, layerMask, 0.f, padding0, padding1 );
}

bool GamePhysics::Trace(Ray* _Ray, float Radius, RayCastHit* OutHitInfo, float maxDistance, int layerMask, QueryTriggerInteraction TriggerInteraction, BaseEntity* IgnoreEntity)
{
    //private static RaycastHit[] 
    //90 60 9F 81 01 00 00 00 
    //"E8 ?? ?? ?? ?? 0F 28 B4 24 80 01 00 00 84 C0"
    //E8 ?? ?? ?? ?? 84 C0 0F 84 A8 01 00 00 0F 10 45 98B

    using LocalP = bool(*)(Vector3, Vector3, int, float, float, float, void*);
    static LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::GamePhysics::Trace);
    if (!Memory::IsValidCheck(localPlayerFunc))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

    auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, _Ray, Radius,
        &OutHitInfo, maxDistance, layerMask, &TriggerInteraction, IgnoreEntity);
    unsigned char result = (unsigned char)(aaaaa & 0xFF);

    return result;

    // return detail::g_uwd_caller->call<bool>(&func_info, _Ray, Radius,
    //     &OutHitInfo, maxDistance, layerMask, &TriggerInteraction, IgnoreEntity);

     //auto getheight = reinterpret_cast<bool(*)(RayCastHit*, Vector3, BaseEntity*)>(m_game_assembly + Functions::GamePhysics_Trace);
    // return safe.call<bool>(getheight, _Ray, Radius,
     //    OutHitInfo, maxDistance, layerMask, TriggerInteraction, IgnoreEntity);

     /* static const auto ActiveSelf = *reinterpret_cast<uintptr_t(**)(BaseEntity*)>(il2cpp::method(_("%878d2d1807c6e52c43e9129f4f7abc8da39880b1"), _("%be86823c19b6582413359c42046640b7270b52a8"), _(""), 7));
      return safe.call<bool>(ActiveSelf, _Ray, Radius,
          OutHitInfo, maxDistance, layerMask, TriggerInteraction, IgnoreEntity);*/
}

bool GamePhysics::Verify(Ray* ray, RayCastHit* hitInfo, BaseEntity* ignoreEntity)
{
    if (!Memory::IsValidCheck(hitInfo))
        return false;
    //E8 ?? ?? ?? ?? 84 C0 74 2A 4D 85 F6 74 6B 4C 8B 05 ?? ?? ?? ?? 48 8D 55 87

    //E8 ?? ?? ?? ?? 84 C0 74 2A 4D 85 F6 74 6B 4C 8B 05 ?? ?? ?? ?? 48 8D 55 87
    //    // Projectile::Update->UpdateVel->DoVelocityUpdate
    using LocalP = bool(*)(RayCastHit*, Vector3, void*);
    static  LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::GamePhysics::Verify);
    if (!Memory::IsValidCheck(localPlayerFunc))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

    auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, &hitInfo, &ray->origin, ignoreEntity);
    unsigned char result = (unsigned char)(aaaaa & 0xFF);

    return result;

    return detail::g_uwd_caller->call<bool>(&func_info, &hitInfo, &ray->origin, ignoreEntity);


    // auto getheight = reinterpret_cast<bool(*)(RayCastHit*, Vector3, BaseEntity*)>(m_game_assembly + Functions::GamePhysics_Verify);
    // return safe.call<bool>(getheight, hitInfo, ray->origin, ignoreEntity);
}

Vector3 GamePhysics::SimulateProjectile(Vector3& position, Vector3& velocity, float& outTravelTime, float travelTime, Vector3 gravity, float drag, int layer)
{
    const float num = 0.03125f;
    Vector3 origin = position;

    int num3 = (int)floorf((double)(travelTime / num));

    for (int i = 0; i < num3; i++)
    {
        RayCastHit hit;

        if (!GamePhysics::Raycast(origin, position - origin, origin.Distance(position), layer, &hit))
        {
            origin = position;
            position += velocity * num;
            velocity += gravity * num;
            velocity -= velocity * drag * num;
        }
        else if (hit.m_Distance != 0)
        {
            outTravelTime = i * num;

            return hit.m_Point;
        }
    }
    return origin;

}

bool GamePhysics::RaycastHT(Vector3 origin, Vector3 direction, RayCastHit* ray, float maxDistance, int LayerMask)
{
    using FunctionPointer = bool (*)(uintptr_t);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("Physics"), _("Raycast"), 5, _(""), _("UnityEngine"))));

    // Generate function information using the function pointer.
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
    auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, &origin, &direction, ray, maxDistance, LayerMask);
    unsigned char result = (unsigned char)(aaaaa & 0xFF);

    return result;

    // Call the function through the generated function information.
   // return detail::g_uwd_caller->call<Type*>(&func_info, &origin, &direction, ray, maxDistance, LayerMask, &intt);


   // static const auto ActiveSelf = *reinterpret_cast<uintptr_t(**)(BaseEntity*)>(il2cpp::method(_("Physics"), _("Raycast"), _("UnityEngine"), 6));
  //  return safe.call<bool>(ActiveSelf, origin, direction, ray, maxDistance, LayerMask, intt);

    // ILCallAC(bool(*)(Vector3, Vector3, RayCastHit, float, int, QueryTriggerInteraction), _("Physics"), _("Raycast"), _("UnityEngine"), 6, origin, direction, ray, maxDistance, LayerMask, intt);
}

Vector3 Physics::GetGravity()
{
    //ILCall(Vector3, Vector3(*)(void*), "Physics", "get_gravity", "UnityEngine", 0, nullptr);
    using LocalP = Vector3(*)();
    static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Physics"), _("get_gravity"), _("UnityEngine"), 0)));
    if (!Memory::IsValidCheck(localPlayerFunc))
        return {};


    static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
    Vector3 data;
    detail::g_uwd_caller->call<void>(&func_info, &data, nullptr);
    return data;
}

bool Physics::SphereCast(Ray ray, float radius, float maxDistance, int layerMask) 
{
    using LocalP = uintptr_t(*)(Ray, float, float, int);
    static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Physics"), _("SphereCast"), _("UnityEngine"), 4)));
    if (!Memory::IsValidCheck(localPlayerFunc))
        return false;
    // static const auto ActiveSelf = *reinterpret_cast<uintptr_t(**)(BaseEntity*)>(il2cpp::FindMethod_2(_("Physics"), _("CheckCapsule"), _("UnityEngine"), 5));


    static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

    auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, &ray, radius, maxDistance, layerMask);
    unsigned char result = (unsigned char)(aaaaa & 0xFF);

    return result;
}

bool Physics::CheckCapsule(Vector3 start, Vector3 end, float radius, int layerMask, int queryTriggerInteraction)
{
   //ILCall(bool, "Physics", "CheckCapsule", "UnityEngine", 5, &start, &end, radius, layerMask, queryTriggerInteraction);
    using LocalP = uintptr_t(*)(Vector3, Vector3, float,  int, int);
    static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Physics"), _("CheckCapsule"), _("UnityEngine"), 5)));
    if (!Memory::IsValidCheck(localPlayerFunc))
        return false;
   // static const auto ActiveSelf = *reinterpret_cast<uintptr_t(**)(BaseEntity*)>(il2cpp::FindMethod_2(_("Physics"), _("CheckCapsule"), _("UnityEngine"), 5));


    static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

    auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, &start, &end, radius, layerMask, queryTriggerInteraction);
    unsigned char result = (unsigned char)(aaaaa & 0xFF);

    return result;
}
