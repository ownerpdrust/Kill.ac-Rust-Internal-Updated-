#include "pch.h"
struct nigger {
    unsigned long Value;
};


float flyhackDelayTime{};
static constexpr float flyhack_extrusion = 2.f;
static constexpr float flyhack_margin = 0.05f;
static constexpr float flyhack_stepsize = 0.1f;
static constexpr float flyhack_maxsteps = 15.f;
static constexpr float flyhack_forgiveness_vertical = 1.5f;
static constexpr float flyhack_forgiveness_vertical_inertia = 10.f;
static constexpr float flyhack_forgiveness_horizontal = 1.5f;
static constexpr float flyhack_forgiveness_horizontal_inertia = 10.f;

float GetHeight( bool ducked )
{
    //48 83 EC 28 48 8B 89 78 09 00 00
    if ( ducked )
    {
        return 1.1f;
    }
    return 1.8f;
}

class WaterLevel {
public:

    static bool Test( Vector3 a1, bool a2, bool a3, BasePlayer* a4 )
    {
        using FunctionPointer = int( * )( Vector3, bool, bool, BasePlayer* );
        static auto functionPointer = reinterpret_cast< FunctionPointer >( m_game_assembly + Offsets::WaterLevel::Test );
        static auto func_info = detail::g_uwd_caller->generate( functionPointer );

        auto aaaaa = detail::g_uwd_caller->call<int>( &func_info, &a1, a2, a3, a4 );
        unsigned char result = ( unsigned char )( aaaaa & 0xFF );

        return result;
    }
};
int spin = 0;
int jitter = 0;

bool TestFlying2( BasePlayer* player, const Vector3& oldPos, const Vector3& newPos, bool verifyGrounded,
    bool changeValues )
{
    float lastInAirTime = 0.f;
    float flyhackPauseTime = std::max( 0.f, flyhackPauseTime - Time::GetDeltaTime( ) );
    bool isInAir = false;

    if ( verifyGrounded )
    {
        float flyhack_extrusion = 2.f;
        Vector3 vector = ( oldPos + newPos ) * 0.5f;
        if ( !player->OnLadder( ) )
        {
            if ( !WaterLevel::Test( vector - Vector3( 0.f, flyhack_extrusion, 0.f ), true, true, player ) )
            {

                if ( ( CEnvironmentManager( ).Get( vector ) & EnvironmentType::Elevator ) == ( EnvironmentType )0 )
                {
                    float flyhack_margin = 0.1f;
                    float radius = 0.5f;
                    float height = GetHeight( player->get_modelState( )->HasFlag( ModelStateFlag::Ducked ) );
                    Vector3 vector2 = vector + Vector3( 0.f, radius - flyhack_extrusion, 0.f );
                    Vector3 vector3 = vector + Vector3( 0.f, height - radius, 0.f );
                    float radius2 = radius - flyhack_margin;
                    isInAir = !Physics::CheckCapsule( vector2, vector3, radius2, 1503731969, QueryTriggerInteraction::Ignore );
                    //Log("\n CheckCapsule: %d", UnityEngine::CheckCapsule(vector2, vector3, radius2, 1503731969, QueryTriggerInteraction::Ignore));
                }
                // return false;
            }
            /* else if ((global::EnvironmentManager.Get(vector, 0.01f) & global::EnvironmentType.Elevator) == (global::EnvironmentType)0)
             {

             }*/
        }
    }
    else
    {
        isInAir = ( !player->OnLadder( ) && !player->IsSwimming( ) && !player->IsOnGround( ) );
    }

    // Log("\n isInAir - %d", isInAir);

    if ( isInAir )
    {
        bool flag = false;
        Vector3 vector4 = newPos - oldPos;
        float num2 = abs( vector4.y );
        float num3 = vector4.Magnitude2D( );
        if ( vector4.y >= 0.f )
        {
            flyhackDistanceVertical += vector4.y;
            flag = true;
        }
        if ( num2 < num3 )
        {
            flyhackDistanceHorizontal += num3;
            flag = true;
        }
        if ( flag )
        {
            float num4 = std::max( ( flyhackPauseTime > 0.f ) ? 7.f : 1.f, 0.f );
            float num5 = 1.5f + num4;
            if ( flyhackDistanceVertical > num5 )
            {
                return true;
            }
            float num6 = std::max( ( flyhackPauseTime > 0.f ) ? 10.f : 1.5f, 0.f );
            float num7 = 5.f + num6;
            if ( flyhackDistanceHorizontal > num7 )
            {
                return true;
            }
        }

        //if (changeValues)
        //{
        //    flyhackDistanceVertical = _flyhackDistanceVertical;
        //    flyhackDistanceHorizontal = flyhackDistanceHorizontal;
        //}
    }
    else
    {
        if ( isInAir )
        {
            lastInAirTime = Time::GetRealtimeSinceStartup( );
        }
        flyhackDistanceVertical = 0.f;
        flyhackDistanceHorizontal = 0.f;
    }
    return false;
}

void Hooks::PlayerTickWriteToStreamDelta( uintptr_t _This, uintptr_t Stream, uintptr_t Previous )
{
    //Log("\n gg");
#ifndef DEBUG
    auto CurrentThreadId = GetCurrentThreadIdRemake( );
    TidMap_Enter( &GTidMap, CurrentThreadId );
#endif
    // Log("\n hooked!");
     /*static bool gg = false;
     if (!gg)
     {
         Log("\n gg!");
         gg = true;
     }*/
    Core::LastSentTickTime = Time::GetRealtimeSinceStartup( );

    //Log("\n called from - 0x%X", (uintptr_t)_ReturnAddress() - m_game_assembly);

   // DrawSpheree(*(Vector3*)((uintptr_t)_This + 0x28), 0.2f, CColor::orange(), 1.f, false, false);

    if ( Settings::Local::AntiFlyKick && Core::LocalPlayer != nullptr && !Core::LocalPlayer->IsDead( ) )
    {
        if ( Memory::IsValidCheck( Previous ) || Memory::IsValidCheck( _This ) )
        {
            auto prevPos = Memory::read<Vector3>( ( uintptr_t )Previous + Offsets::PlayerTick::position );
            auto newPos = Memory::read<Vector3>( ( uintptr_t )_This + Offsets::PlayerTick::position );
            auto relPrevPos = prevPos;
            auto relNewPos = newPos;

            auto parentId = Memory::read< uint64_t >( ( uintptr_t )_This + Offsets::Field::PlayerTick_parentID ); //or 0x10
            auto pparentId = Memory::read< uint64_t >( ( uintptr_t )Previous + Offsets::Field::PlayerTick_parentID ); // or 0x10

            auto parent_id = parentId;
            auto prev_parent_id = pparentId;
            bool flag = parent_id == 0 && prev_parent_id == 0;

            bool flyhackDetected = false;
            if ( flag )
            {
                //printf("\n flag - %d", flag);
                flyhackDetected = TestFlying2( Core::LocalPlayer, relPrevPos, relNewPos, true, true );
            }
            else
            {
                flyhackDistanceHorizontal = 0.f;
                flyhackDistanceVertical = 0.f;
            }

            if ( flyhackDetected && !PauseFlyhack )
            {
                Memory::write<Vector3>( ( uintptr_t )_This + Offsets::PlayerTick::position, prevPos );
                // *(Vector3*)((uintptr_t)current + Offsets::PlayerTick::position) = prevPos;
                Core::LocalPlayer->get_movement( )->TeleportTo( relPrevPos, Core::LocalPlayer );
                //  hk_TeleportTo((CPlayerWalkMovement*)player->movement, relPrevPos, player, nullptr);
            }
        }
    }
    /* if (Input::GetKey(KeyCode::f))
     {
         Memory::write<Vector3>((uintptr_t)_This + Offsets::PlayerTick::eyePos, Core::Target.WorldPosition);
         Memory::write<Vector3>((uintptr_t)_This + Offsets::PlayerTick::position, Core::Target.WorldPosition);
    }*/

    if ( DebugCamera::isDebugCameraEnabled )
    {
        Memory::write<Vector3>( ( uintptr_t )_This + Offsets::PlayerTick::eyePos, Core::LocalPlayer->GetEyes( )->GetPosition( ) );
        if ( Memory::IsValidCheck( Previous ) )
        {
            Memory::write<Vector3>( ( uintptr_t )Previous + Offsets::PlayerTick::eyePos, Core::LocalPlayer->GetEyes( )->GetPosition( ) );
            //*(Vector3*)((uintptr_t)Previous + Offsets::PlayerTick::eyePos) = Core::LocalPlayer->GetEyes()->GetPosition();
        }
    }


    // DrawSpheree(*(Vector3*)((uintptr_t)_This + Offsets::PlayerTick::position), 0.2f, CColor::red(), 1.f, false, false);

    // DrawSpheree(*(Vector3*)((uintptr_t)_This + Offsets::PlayerTick::eyePos), 0.2f, CColor::yellow(), 1.f, false, false);
     //if (Input::GetKey(KeyCode::f))
     //{
     //    auto input = Core::LocalPlayer->get_input();
     //    if (Memory::IsValidCheck(input)) {
     //        auto state = Memory::read<uintptr_t>(input + Offsets::PlayerInput::State);
     //        if (Memory::IsValidCheck(state)) {
     //            auto current = Memory::read<uintptr_t>(state + Offsets::PlayerInput::CurrentState);
     //            if (Memory::IsValidCheck(current)) {

     //                int buttons = Memory::read<int>(current + Offsets::PlayerInput::CurrentStateButtons); // likely 0x18
     //                buttons |= (int)1024;
     //                Memory::write<int>(current + Offsets::PlayerInput::CurrentStateButtons, buttons);

     //                // also un-swallow
     //               /* int swallowed = Memory::read<int>(state + 0x20);
     //                swallowed &= ~(int)1024;
     //                Memory::write<int>(state + 0x20, swallowed);*/
     //            }
     //        }
     //    }
     //}



    if ( Settings::Local::SpinBot )
    {
        PlayerInput* input = Core::LocalPlayer->get_input( );
        if ( Memory::IsValidCheck( input ) ) {
            uintptr_t state = Memory::read<uintptr_t>( input + Offsets::PlayerInput::State );
            if ( Memory::IsValidCheck( state ) )
            {
                uintptr_t current = Memory::read<uintptr_t>( state + Offsets::PlayerInput::CurrentState ); //  0x18
                if ( Memory::IsValidCheck( current ) )
                {
                    Vector3 real_angles = Memory::read< Vector3>( current + Offsets::Field::InputMessage_aimAngles ); // 0x10

                    int jitter_speed = 10;
                    int spin_speed = Settings::Local::SpinSpeed;

                    Vector3 spin_angles = Vector3( );
                    bool targeted = false;
                    switch ( Settings::Local::AAType )
                    {
                    case 0: //x = yaw (up/down), y = pitch (spin), z = roll?????;
                        //if (targeted)
                        //	spin_angles = Vector3(-999.f, (rand() % 999 + -999), (rand() % 999 + -999));
                        break;
                    case 1: //backwards
                        spin_angles.y = real_angles.y + ( targeted ? ( rand( ) % -180 + 1 ) : 180.f );
                        break;
                    case 2: //backwards (down)
                        spin_angles.x = ( targeted ? 999.f : -999.f );
                        spin_angles.z = 0.f;
                        spin_angles.y = real_angles.y + 180.f;
                        break;
                    case 3: //backwards (up)
                        spin_angles.x = ( targeted ? -999.f : 999.f );
                        spin_angles.z = ( targeted ? -999.f : 999.f );
                        spin_angles.y = real_angles.y + 180.f;
                        break;
                    case 4: //left
                        spin_angles.y = real_angles.y + ( targeted ? ( rand( ) % -90 + 1 ) : 90.f );
                        break;
                    case 5: //left (down)
                        spin_angles.x = ( targeted ? 999.f : -999.f );
                        spin_angles.z = 0.f;
                        spin_angles.y = real_angles.y + ( targeted ? ( rand( ) % -90 + 1 ) : 90.f );
                        break;
                    case 6: //left (up)
                        spin_angles.x = ( targeted ? -999.f : 999.f );
                        spin_angles.z = ( targeted ? -999.f : 999.f );
                        spin_angles.y = real_angles.y + ( targeted ? ( rand( ) % -90 + 1 ) : 90.f );
                        break;
                    case 7: //right
                        spin_angles.y = real_angles.y + ( targeted ? ( rand( ) % 90 + 1 ) : -90.f );
                        break;
                    case 8: //right (down)
                        spin_angles.x = ( targeted ? 999.f : -999.f );
                        spin_angles.z = 0.f;
                        spin_angles.y = real_angles.y + ( targeted ? ( rand( ) % 90 + 1 ) : -90.f );
                        break;
                    case 9: //right (up)
                        spin_angles.x = ( targeted ? -999.f : 999.f );
                        spin_angles.z = ( targeted ? -999.f : 999.f );
                        spin_angles.y = real_angles.y + ( targeted ? ( rand( ) % 90 + 1 ) : -90.f );
                        break;
                    case 10: //jitter
                        if ( jitter <= jitter_speed * 1 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % 45 + 1 ) );
                        }
                        else if ( jitter <= jitter_speed * 2 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % 45 + 1 ) );
                        }
                        else if ( jitter <= jitter_speed * 3 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % 180 + 1 ) );
                            jitter = 1;
                        }
                        jitter = jitter + 1;
                        spin_angles.y = real_angles.y;
                        break;
                    case 11: //jitter (down)
                        if ( jitter <= jitter_speed * 1 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % 45 + 1 ) );
                        }
                        else if ( jitter <= jitter_speed * 2 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % -45 + 1 ) );
                        }
                        else if ( jitter <= jitter_speed * 3 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % -180 + 1 ) );
                            jitter = 1;
                        }
                        jitter = jitter + 1;
                        spin_angles.x = ( ( rand( ) % 999 + 1 ) );
                        spin_angles.z = 0.f;
                        spin_angles.y = real_angles.y;
                        break;
                    case 12: //jitter (up)
                        if ( jitter <= jitter_speed * 1 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % -45 + 1 ) );
                        }
                        else if ( jitter <= jitter_speed * 2 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % 45 + 1 ) );
                        }
                        else if ( jitter <= jitter_speed * 3 )
                        {
                            spin_angles.y = real_angles.y + ( ( rand( ) % 180 + 1 ) );
                            jitter = 1;
                        }
                        jitter = jitter + 1;
                        spin_angles.x = ( targeted ? -999.f : 999.f );
                        spin_angles.z = ( targeted ? -999.f : 999.f );
                        spin_angles.y = real_angles.y;
                        break;
                    case 13: //spin
                        spin_angles.y = targeted ? -( real_angles.y + ( spin_speed * spin++ ) ) : real_angles.y + ( spin_speed * spin++ );
                        if ( spin > ( 360 / spin_speed ) )
                            spin = 1;
                        break;
                    case 14: //spin (down)
                        spin_angles.x = ( targeted ? 999.f : -999.f );
                        spin_angles.z = 0.f;
                        spin_angles.y = targeted ? -( real_angles.y + ( spin_speed * spin++ ) ) : real_angles.y + ( spin_speed * spin++ );
                        if ( spin > ( 360 / spin_speed ) )
                            spin = 1;
                        break;
                    case 15: //spin (up)
                        spin_angles.x = ( targeted ? -999.f : 999.f );
                        spin_angles.y = targeted ? -( real_angles.y + ( spin_speed * spin++ ) ) : real_angles.y + ( spin_speed * spin++ );
                        spin_angles.z = ( targeted ? -999.f : 999.f );
                        if ( spin > ( 360 / spin_speed ) )
                            spin = 1;
                        break;
                    case 16: //random
                        spin_angles = Vector3( ( rand( ) % 999 + -999 ), ( rand( ) % 999 + -999 ), ( rand( ) % 999 + -999 ) );
                        break;
                    }

                    if ( spin_angles.IsValid( ) )
                    {
                        Memory::write<Vector3>( current + Offsets::Field::InputMessage_aimAngles, spin_angles );
                    }
                }
            }
        }
    }

    CallOriginalSafeCached<void>( Hooks::PlayerTickWriteToStreamDeltahk.get_original( ), _This, Stream, Previous );
#ifndef DEBUG
    TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
}