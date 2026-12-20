#include "pch.h"

bool Hooks::IsConnected( uintptr_t _This )
{
    using FunctionPointer = bool ( * )( uintptr_t );
    static auto functionPointer = reinterpret_cast< FunctionPointer >( Hooks::IsConnectedhk.get_original( ) );

    static auto func_info = detail::g_uwd_caller->generate( functionPointer );
    static bool first_time{ };

    auto aaaaa = detail::g_uwd_caller->call<int>( &func_info, _This );

    unsigned char result = ( unsigned char )( aaaaa & 0xFF );

    if ( !Core::IsConnected )
    {
        return result;
    }

	// only the tick loop's question: it calls BasePlayer.SendClientTick just after a yes
	const uint8_t* after = reinterpret_cast<const uint8_t*>(_ReturnAddress());
	const uintptr_t sendClientTick = m_game_assembly + Offsets::Field::BasePlayer_SendClientTick;
	bool fromTickLoop = false;
	for (int i = 0; i < 0x60 && !fromTickLoop; i++)
	{
		if (after[i] != 0xE8)
			continue;
		int32_t relative;
		memcpy(&relative, after + i + 1, sizeof(relative));
		fromTickLoop = reinterpret_cast<uintptr_t>(after + i + 5) + relative == sendClientTick;
	}
	if (!fromTickLoop)
		return result;

    float time = Time::GetRealtimeSinceStartup( );
    float delta = time - Core::LastSentTickTime;

    if ( delta > 0.74f )
    {
        Core::LastSentTickTime = time - 0.74f;
        delta = 0.74f;
    }

    Core::MagicBulletTimer = delta;

    BasePlayer* local = Core::LocalPlayer;

    if ( local && !local->IsSleeping( ) && !local->IsWounded( ) )
    {
        Vector3 currentPos = local->GetTransform( )->GetPosition( );

        if ( first_time ) {
            Core::lastSentTickPosition = currentPos;
            first_time = false;
        }

        float movedDistance =
            ( currentPos - Core::lastSentTickPosition ).length( );

        constexpr float kMaxTickDist = 1.1f;
        constexpr float kSafety = 0.92f;

        if ( movedDistance >= ( kMaxTickDist * kSafety ) )
        {
            Core::lastSentTickPosition = currentPos;
            Core::LastSentTickTime = Time::GetRealtimeSinceStartup( );
            return result;
        }
    }

    if ( Settings::Combat::Desync )
    {
        if ( Settings::Combat::DesyncKey.value.Active( ) )
        {
            if ( delta < 0.74f )
            {
                return false;
            }
        }
    }

    return true;
}