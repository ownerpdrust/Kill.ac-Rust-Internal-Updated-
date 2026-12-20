#include "pch.h"



void Hooks::ProjectileUpdate( Projectile* _This )
{
#ifndef DEBUG
    auto CurrentThreadId = GetCurrentThreadIdRemake( );
    TidMap_Enter( &GTidMap, CurrentThreadId );
#endif

    if ( !_This->isAuthoritative( ) )
        return CallOriginalSafeCached<void>( Hooks::ProjectileUpdatehk.get_original( ), _This );

    ProjectileHandler::Trace( _This, _This->get_currentPosition( ) );

    if ( Settings::Combat::AimbotType != 1 )
        return CallOriginalSafeCached<void>( Hooks::ProjectileUpdatehk.get_original( ), _This );

    if ( Settings::Combat::MemoryAimbot )
        return CallOriginalSafeCached<void>( Hooks::ProjectileUpdatehk.get_original( ), _This );

    HeldEntity* heldEntity = Core::LocalPlayer->GetHeldEntity( );
    if ( !Memory::IsValidCheck( heldEntity ) )
        return CallOriginalSafeCached<void>( Hooks::ProjectileUpdatehk.get_original( ), _This );

    BaseProjectile* baseProjectile = reinterpret_cast< BaseProjectile* >( heldEntity );
    if ( !Memory::IsValidCheck( baseProjectile ) )
        return CallOriginalSafeCached<void>( Hooks::ProjectileUpdatehk.get_original( ), _This );

    const auto className = baseProjectile->GetClassName_( );
    const auto i_snow = HASH_RUNTIME( className ) == HASH_RUNTIME( _( "SnowballGun" ) );
    const auto is_gun = HASH_RUNTIME( className ) == HASH_RUNTIME( _( "BaseProjectile" ) );
    const auto is_bow = HASH_RUNTIME( className ) == HASH_RUNTIME( _( "BowWeapon" ) );
    const auto is_launcher = HASH_RUNTIME( className ) == HASH_RUNTIME( _( "BaseLauncher" ) );
    const auto is_flint = HASH_RUNTIME( className ) == HASH_RUNTIME( _( "FlintStrikeWeapon" ) );
    const auto is_melee = HASH_RUNTIME( className ) == HASH_RUNTIME( _( "BaseMelee" ) );

    ItemModProjectile* modProjectile = Combat::GetModProjectile( );
    if ( !Memory::IsValidCheck( modProjectile ) )
        return CallOriginalSafeCached<void>( Hooks::ProjectileUpdatehk.get_original( ), _This );

    Projectile* proj = modProjectile->projectile( );
    if ( !Memory::IsValidCheck( proj ) )
        return CallOriginalSafeCached<void>( Hooks::ProjectileUpdatehk.get_original( ), _This );

    float modifier = 1.f;
    if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit )
        modifier = 1.495f;
    else if ( Settings::Combat::IncreaseVelocity )
        modifier = std::min( Settings::Combat::projectilespeed.value, 1.495f );

    float bulletSpeed = ( modProjectile->get_projectileVelocity( ) + modProjectile->get_projectileVelocitySpread( ) ) * modifier;

    Vector3 targetPos = Core::Target.TargetPlayer->GetBoneTransform( BoneList::penis )->GetPosition( ) + Vector3( 0.f, -0.9f, 0.f );
    float distance = Core::LocalPlayer->GetEyes( )->GetPosition( ).Distance( targetPos );

    float num10 = 0.1f + ( Core::MagicBulletTimer + 2.f / 60.f ) * 1.5f;
    float instantHitMaxDist = proj->get_initialDistance( ) + num10 * bulletSpeed;

    bool withinInstantHitRange = distance <= instantHitMaxDist;

    if ( Settings::Combat::BulletTeleport )
        _This->set_integrity( 1.f ); // the shot hook parks it at 0

    // --- Main decision ---
    if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit && withinInstantHitRange )
    {
        // Perform instant hit
        if ( Settings::Combat::BulletTeleport )
        {
            while ( _This->isAlive( ) && distance <= instantHitMaxDist )
            {
                _This->UpdateVelocity( _This, 0.03125f );

                if ( Settings::Combat::WaterReflect )
                {
                    Vector3 a = _This->get_currentVelocity( ) * 0.03125f;
                    float magnitude = a.Magnitude( );
                    float num2 = 1.f / magnitude;
                    Vector3 vector2 = a * num2;

                    Ray ray = Ray( _This->get_currentPosition( ), vector2 );
                    HitTest* hitTest = HitTest::New( );

                    hitTest->set_attackRay( ray );
                    hitTest->set_maxDistance( magnitude );
                    // hitTest->set_bestHit( true ); // not written, as Novacaine: its offset is unconfirmed on this build

                    if ( GameTrace::Trace( hitTest, 1270440721 ) && hitTest->get_didHit( ) )
                    {
                        if ( DidHitWater( hitTest->get_hitMaterial( ) ) )
                        {
                            Core::CacheProjWater = _This;
                        }
                    }
                }

                ProjectileHandler::DoFatHit( _This, 0.03125f );
            }
        }
    }
    else if ( Settings::Combat::BulletTeleport )
    {
        float deltaTime = 0.03125f;

        for ( ; _This->isAlive( ); _This->UpdateVelocity( _This, deltaTime ) )
        {
            ProjectileHandler::Trace( _This, _This->get_currentPosition( ) );

            if ( Settings::Combat::WaterReflect )
            {
                Vector3 a = _This->get_currentVelocity( ) * deltaTime;
                float magnitude = a.Magnitude( );
                Vector3 dir = a / magnitude;

                Ray ray( _This->get_currentPosition( ), dir );
                HitTest* hitTest = HitTest::New( );
                hitTest->set_attackRay( ray );
                hitTest->set_maxDistance( magnitude );
                // hitTest->set_bestHit( true ); // not written, as Novacaine: its offset is unconfirmed on this build

                if ( GameTrace::Trace( hitTest, 1270440721 ) && hitTest->get_didHit( ) )
                {
                    if ( DidHitWater( hitTest->get_hitMaterial( ) ) )
                        Core::CacheProjWater = _This;
                }
            }

            if ( Core::TargetPatrol.IsValid( ) && Settings::Combat::PatrolMagic )
            {
                if ( ProjectileHandler::HeliHit( _This, _This->get_currentPosition( ) ) )
                    break;
            }
            else if ( Core::Target.IsValid( ) )
            {
                if ( ProjectileHandler::DoFatBulletHitMounted( _This, _This->get_currentPosition( ) ) )
                    break;

                if ( ProjectileHandler::DoFatHit( _This, deltaTime ) )
                    break;
            }

            if ( _This->get_launchTime( ) <= 0 )
                break;

            float time = Time::GetTime( );
            if ( time - _This->get_launchTime( ) < _This->get_traveledTime( ) + deltaTime )
                break;
        }
    }

#ifndef DEBUG
    TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
}
