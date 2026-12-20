#include "pch.h"

void Hooks::BaseProjectile__LaunchProjectile( BaseProjectile* _This )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif

	if ( Settings::Weapon::Automatic )
		_This->set_automatic( true );

	if ( Settings::Combat::DoubleTap )
	{

		if ( Core::Target.IsValid( ) && Core::Target.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
		{
			const auto primaryMagazine = _This->primaryMagazine( );
			if ( Memory::IsValidCheck( primaryMagazine ) && !_This->HasAttackCooldown( ) && !_This->HasReloadCooldown( ) && _This )
			{
				const auto magazine_contents = primaryMagazine->get_contents( );

				if ( magazine_contents > 0 )
				{
					static float last_tick = 0;
					static int totalCallThisTick = 0;

					if ( Time::GetRealtimeSinceStartup( ) - last_tick < 0.0625f )
					{
						++totalCallThisTick;
					}
					else
					{
						totalCallThisTick = 1;
						last_tick = Time::GetRealtimeSinceStartup( );
					}


					if ( totalCallThisTick < 20 )
					{
						auto m = _This->GetRepeatDelay( ) * .75f;

						int r = Core::MagicBulletTimer / m;
						if ( r > 1 )
						{
							for ( size_t i = 0; i < r; i++ )
							{
								CallOriginalSafeCached<void>( Hooks::BaseProjectile__LaunchProjectilehk.get_original( ), _This );

								int new_contents = magazine_contents - 1;
								_This->SetAmmoCount( new_contents );

								//_This->UpdateAmmoDisplay( );
								_This->ShotFired( );
								_This->DidAttackClientside( );
							}
							return;
						}
					}
				}
			}

		}
	}

	if ( Manual )
	{
		auto vm = BaseViewModel::Get( );;
		if ( Memory::IsValidCheck( vm ) )
		{
			vm->Play( UnityString::New( _( "attack" ) ) );
			Manual = false;
		}
	}
	const auto primaryMagazine = _This->primaryMagazine( );
	const auto magazine_contents = primaryMagazine->get_contents( );

	if ( magazine_contents <= 0 )
	{
		return;
	}

	auto ret = CallOriginalSafeCached<uintptr_t>( Hooks::BaseProjectile__LaunchProjectilehk.get_original( ), _This );

#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
	//g_projectiles.clear();
	return ( void )ret;
}