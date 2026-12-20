#include "pch.h"

bool Projectile::isAuthoritative()
{
    if (!Memory::IsValidCheck(this))
        return false;

    // every client bullet claims authority on this build; ours are the ones we own
    return Memory::read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + Offsets::Field::Projectile_owner) == reinterpret_cast<uintptr_t>(Core::LocalPlayer);

    //static const auto ActiveSelf = *reinterpret_cast<uintptr_t(**)(BaseEntity*)>(il2cpp::method(_("Projectile"), _("%2201816b653c3264b368bc097ca03a49e78f8424"), _("")));
    //return safe.call<bool>(ActiveSelf, this);
}


bool Projectile::DoHit(HitTest* test, Vector3 point, Vector3 normal)
{
    if (!Memory::IsValidCheck(this))
        return false;

    if (!Memory::IsValidCheck(test))
        return false;

    //if (point.Empty() || normal.Empty())
    //	return false;
    static float last_tick = 0;
    static int totalCallThisTick = 0;

    if (Time::GetRealtimeSinceStartup() - last_tick < 0.0625f)
    {
        ++totalCallThisTick;
    }
    else
    {
        totalCallThisTick = 1;
        last_tick = Time::GetRealtimeSinceStartup();
    }


    if (totalCallThisTick < 20)
    {
        using FunctionPointer = bool(*)(void*, HitTest*, Vector3, Vector3);
        static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::Projectile::DoHit);
        static auto func_info = detail::g_uwd_caller->generate(functionPointer);

        int aaaaa = detail::g_uwd_caller->call<int>(&func_info, this, test, &point, &normal);

        unsigned char result = (unsigned char)(aaaaa & 0xFF);

        return result;
    }

    return false;
}

void Projectile::DoVelocityUpdate(float deltaTime)
{
    if (!Memory::IsValidCheck(this))
        return;

    using FunctionPointer = void(*)(void*, bool);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::Projectile::DoVelocityUpdate);
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
    return detail::g_uwd_caller->call<void>(&func_info, this, deltaTime);
}

void Projectile::Retire()
{
    if (!Memory::IsValidCheck(this))
        return;

    using FunctionPointer = void(*)(void*);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::Projectile::Retire);
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
    return detail::g_uwd_caller->call<void>(&func_info, this);
}

void Projectile::DoMovement(float pos)
{
    if (!Memory::IsValidCheck(this))
        return;

    using FunctionPointer = void(*)(void*, bool);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::Projectile::DoMovement);
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
    return detail::g_uwd_caller->call<void>(&func_info, this, pos);
}

void Projectile::UpdateVelocity( Projectile* instance, float updateTime)
{
    auto a = instance->get_currentVelocity( ) * 0.03125f;
    float magnitude = a.length( );
    float num2 = 1 / magnitude;
    auto vec2 = a * num2;
    auto vec3 = instance->get_currentPosition( ) + vec2 * magnitude;

    //UpdateVelocity
    using FunctionPointer = void(*)(void*, float);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::Projectile::UpdateVelocity);
    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
    return detail::g_uwd_caller->call<void>(&func_info, this, updateTime);
}

bool Projectile::isAlive()
{
    if (!Memory::IsValidCheck(this))
        return false;

    // auto teg = *(float*)(reinterpret_cast<UINT_PTR>(this) + 0x104);

    // printf("\n integ - %f", teg);

    return this->get_integrity() > 0.001f && this->get_maxDistance() > this->get_traveledDistance() && this->get_traveledTime() < 8.f;
}

HitTest* HitTest::New()
{
    HitTest* hitTest = nullptr;
    if (!Memory::IsValidCheck(hitTest))
    {
        auto g_hit_test_class = il2cpp::FindClass(HITTEST_CLASSNAME, _(""));
        hitTest = (HitTest*)detail::object_new(g_hit_test_class);
    }

    return hitTest;
}