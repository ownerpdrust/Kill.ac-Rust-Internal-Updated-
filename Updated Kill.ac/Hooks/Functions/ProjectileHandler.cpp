#include "pch.h"

struct Randomak
{
    rng::rng128 gen;

    Randomak( uint64_t seed )
    {
        rng::tsc_seedEx seedGen;
        gen = rng::rng128( seedGen( seed ) );
    }

    uint64_t GetUInt( uint64_t min, uint64_t max )
    {
        return min + gen( ) / ( UINT64_MAX / ( max - min + 1U ) + 1U );
    }

};

inline float Max3( float a1, float a2, float a3 )
{
    return std::max( std::max( a1, a2 ), a3 );
}

float GetHitDistHeli( Projectile* instance ) {

    Vector3 ParentVel = Vector3( );
    float num = 1.f + 0.5f;
    float magnitude2 = ParentVel.Magnitude( );
    float melee_clientframes = 2.f;
    float melee_serverframes = 2.f;

    float num2 = melee_clientframes / 60.f;
    float num3 = melee_serverframes + Max3( Time::GetDeltaTime( ), Time::GetSmoothDeltaTime( ), Time::GetFixedDeltaTime( ) );
    float num4 = ( Core::MagicBulletTimer + num2 + num3 ) * num;
    float num11 = 0.1 + num4 * magnitude2 + num;

    float maxDistance = 0.1 + ( Core::MagicBulletTimer + 2.f / 60.f ) * 1.5f * 40.f;

    //float travel = instance->traveledTime();

//	float num6 = (travel + 2.f / 60 + 0.03125f) * 1.5f * 50.f;
//	float maxdist = 0.1f + num6 * 5.5f * ParentVel.Magnitude();
    return maxDistance;
}

bool ProjectileHandler::HeliHit( Projectile* pr, Vector3 point )
{
    if ( !Memory::IsValidCheck( pr ) )
        return false;

    if ( !Core::TargetPatrol.IsValid( ) )
        return false;

    if ( !Memory::IsValidCheck( pr ) )
        return false;

    if ( !Settings::Combat::PatrolMagic )
        return false;

    float maxdist = GetHitDistHeli( pr );

    if ( point.Distance( Core::TargetPatrol.WorldPosition ) > maxdist )
        return false;

    if ( !GamePhysics::PLOS( Core::TargetPatrol.WorldPosition, point, 1075904512 ) ) {
        return false;
    }

    HitTest* hitTest = HitTest::New( );

    Ray ray = Ray( pr->get_currentPosition( ), ( point - pr->get_currentPosition( ) ).UnityNormalize( ) );
    hitTest->set_maxDistance( 1000.f );
    hitTest->set_attackRay( ray );
    hitTest->set_didHit( true );


    int bone = BoneList::head;

    Transform* hitTransform = reinterpret_cast< BasePlayer* >( Core::TargetPatrol.TargetPlayer )->GetBoneTransform( BoneList::spine1 );
    if ( !Memory::IsValidCheck( hitTransform ) )
        return false;

    hitTest->set_hitTransform( hitTransform );
    hitTest->set_hitEntity( Core::TargetPatrol.TargetPlayer );

    hitTest->set_hitPoint( hitTransform->InverseTransformPoint( point ) );
    hitTest->set_hitNormal( Vector3( ) );
    hitTest->set_damageProperties( ( DamageProperties* )pr->get_damageProperties( ) );

    pr->DoHit( hitTest, hitTest->get_hitPoint( ), hitTest->get_hitNormal( ) );
    return true;
}

// one more point on this bullet's path
void ProjectileHandler::Trace( Projectile* pr, Vector3 point )
{
    if ( !Settings::Combat::BulletTracers || !Memory::IsValidCheck( pr ) || point.Empty( ) )
        return;

    const float now = Time::GetRealtimeSinceStartup( );
    const float travelled = pr->get_traveledDistance( );

    ShotTracer* tracer = nullptr;
    for ( ShotTracer& shot : Core::Tracers )
        if ( shot.projectile == pr )
            tracer = &shot; // the newest one for this object

    // bullets are pooled: one that has gone less far than before, or sat idle, is the next shot
    if ( !tracer || travelled < tracer->travelled - 0.01f || now - tracer->updated > 1.f )
    {
        if ( Core::Tracers.size( ) >= 64 )
            Core::Tracers.erase( Core::Tracers.begin( ) );
        Core::Tracers.push_back( { pr, travelled, now, { } } );
        tracer = &Core::Tracers.back( );

        // starts just in front of and below the eyes, or the line is seen end on
        PlayerEyes* eyes = Core::LocalPlayer->GetEyes( );
        tracer->points.push_back( eyes->GetPosition( ) + eyes->BodyForward( ) * 1.5f - Vector3( 0.f, 0.15f, 0.f ) );
    }

    tracer->travelled = travelled;
    tracer->updated = now;
    // a bullet waiting to be flown sits at the eyes, behind where the line starts
    if ( tracer->points.size( ) == 1 && Core::LocalPlayer->GetEyes( )->GetPosition( ).Distance( point ) < 2.f )
        return;

    if ( tracer->points.back( ).Distance( point ) > 0.05f && tracer->points.size( ) < 256 )
        tracer->points.push_back( point );
}

void ProjectileLaunch( Projectile* instance )
{
    if ( !Core::Target.IsValid( ) )
        return;

    float deltaTime = 0.03125f;
    if ( instance->get_traveledDistance( ) < instance->get_initialDistance( ) || instance->get_traveledTime( ) < 0.1f )
    {
        instance->set_integrity( 1.f );

        while ( instance->isAlive( ) && ( instance->get_traveledDistance( ) < instance->get_initialDistance( ) || instance->get_traveledTime( ) < 0.1f ) )
        {
            ProjectileHandler::Trace( instance, instance->get_currentPosition( ) );

            if ( Settings::Combat::WaterReflect )
            {
                Vector3 a = instance->get_currentVelocity( ) * 0.03125f;
                float magnitude = a.Magnitude( );
                float num2 = 1.f / magnitude;
                Vector3 vector2 = a * num2;

                Ray ray = Ray( instance->get_currentPosition( ), vector2 );
                HitTest* hitTest = HitTest::New( );

                hitTest->set_attackRay( ray );
                hitTest->set_maxDistance( magnitude );
                // hitTest->set_bestHit( true ); // not written, as Novacaine: its offset is unconfirmed on this build

                if ( GameTrace::Trace( hitTest, 1270440721 ) && hitTest->get_didHit( ) )
                {
                    if ( DidHitWater( hitTest->get_hitMaterial( ) ) )
                    {
                        Core::CacheProjWater = instance;
                        // Global::ReflectProjectile[instance->projectileID()] = instance;
                    }
                }
            }

            ProjectileHandler::HeliHit( instance, instance->get_currentPosition( ) );
            ProjectileHandler::DoFatBulletHitMounted( instance, instance->get_currentPosition( ) );
            if ( ProjectileHandler::DoFatHit( instance, deltaTime ) )
                break;

            instance->UpdateVelocity( instance, 0.03125f );
        }

        if ( instance->get_integrity( ) < 0.01f || instance->get_maxDistance( ) <= instance->get_traveledDistance( ) || instance->get_traveledTime( ) > 8.f )
        {
            instance->Retire( );
        }
    }
}

void ProjectileHandler::LaunchProjectileRecreationShotguns( )
{
    if ( !Core::IsConnected )
        return;

    bool IsShotgun = false;

    auto LocalWeapon = Core::LocalPlayer->GetHeldEntity( );
    if ( Memory::IsValidCheck( LocalWeapon ) )
    {
        auto def = LocalWeapon->GetOwnerItemDefinition( );
        if ( Memory::IsValidCheck( def ) )
        {
            int itemid = def->itemid( );

            IsShotgun = ( itemid == -880412831 ) || ( itemid == -765183617 )
                || ( itemid == 678698219 ) || ( itemid == 795371088 )
                || ( itemid == -41440462 ) || ( itemid == -1367281941 )
                || ( itemid == -75944661 );
            //if(def->itemid() )
        }
    }

    if ( !IsShotgun )
        return;

    if ( !Core::Target.IsValid( ) )
        return;

    for ( auto it = g_projectiles.begin( ); it != g_projectiles.end( ); ++it )
    {
        int id = it->first;
        Projectile* projectile = it->second;

        if ( !Memory::IsValidCheck( projectile ) )
            continue;

        if ( !projectile->isAuthoritative( ) || !Object( ).IsNativeObjectAlive( projectile ) )
            continue;

        ProjectileLaunch( projectile );
    }
}

void ProjectileHandler::LaunchProjectileRecreation( )
{
    if ( !Core::IsConnected )
        return;

    if ( !Core::Target.IsValid( ) )
        return;

    if ( !Memory::IsValidCheck( Core::CachedProjectile ) )
        return;

    if ( !Core::CachedProjectile->isAuthoritative( ) || !Object( ).IsNativeObjectAlive( Core::CachedProjectile ) )
        return;

    ProjectileLaunch( Core::CachedProjectile );
}

float DistanceToPlayer( BasePlayer* player, Vector3 position )
{
    if ( !Memory::IsValidCheck( player ) )
        return 0.f;

    return ( player->ClosestPoint( position ) - position ).UnityMagnitude( );
}

void FinishHit( Projectile* self, Vector3 point, BaseEntity* ent, Transform* trans ) {
    const auto hit_test = HitTest::New( );
    if ( hit_test ) {
        // hit_test->set_Radius( 0.f ); // not written, as Novacaine: its offset is unconfirmed on this build
        hit_test->set_maxDistance( 0.f );
    }

    auto a = self->get_currentPosition( ) * Time::GetDeltaTime( );
    float magnitude = a.length( );
    float num2 = 1 / magnitude;
    auto v2 = a * num2;
    Ray ray( point, v2 );
    hit_test->set_attackRay( ray );
    hit_test->set_hitTransform( trans );
    hit_test->set_hitEntity( ( BasePlayer* )ent );
    hit_test->set_hitPoint( trans->InverseTransformPoint( point ) );
    hit_test->set_didHit( true );

    //if (vars->combat.glasshit)
    //    hit_test->HitMaterial() = System::String::a(_("Glass"));
    //if (vars->combat.waterhit)
    //    hit_test->HitMaterial() = System::String::a(_("Water"));

    //if (vars->visual.tracers)
        //Unity::DDraw::Line(point, trans->position(), col(12, 150, 100, 50), 10.f, 0, 1);

    self->DoHit( hit_test, point, Vector3( 0, 0, 0 ) );
    //  il2::_DoHit((uintptr_t)self, (uintptr_t)hit_test, point, Vector3(0, 0, 0));
}



//bool ProjectileHandler::DoFatHit(Projectile* instance, float deltaTime)
//{
//    if (!Core::IsConnected)
//        return false;
//
//    if (!Settings::Combat::BulletTeleport)
//        return false;
//
//    if (!Memory::IsValidCheck(instance))
//        return false;
//
//    for (auto players : Cache::players)
//    {
//        auto Player = players.entity;
//        if (!Memory::IsValidCheck(Player))
//            continue;
//
//        if (!Combat::IsValidTarget(Player))
//            continue;
//
//        int num15 = 1075904512 | 8388608 | 134217728;
//
//        auto heldEntity = reinterpret_cast<BaseProjectile*>(Core::LocalPlayer->GetHeldEntity());
//        if (!Memory::IsValidCheck(heldEntity))
//            continue;
//
//        auto traveledThisUpdate = (instance->get_currentVelocity() * heldEntity->get_projectileVelocityScale()) * Time::GetDeltaTime();
//        auto orig = instance->get_currentPosition();
//        Vector3 prev = instance->get_previousPosition();
//        Vector3 vel = instance->get_previousVelocity();
//        Vector3 pos = prev + vel * (Time::GetDeltaTime() * Time::GetTimeScale());
//
//        Bounds bnds = Player->GetBoundsz(Player->get_modelState()->HasFlag(ModelStateFlag::Ducked));
//        Vector3 CenterPosition = bnds.m_Center;
//
//        auto distanceTraveled = traveledThisUpdate.length();
//
//        Vector3 OriginalClosestPointOnLine = Vector3::GetClosestPointOnFiniteLine(CenterPosition, orig, pos);
//        auto bone = Player->GetBoneTransform(BoneList::head);
//
//        if (!Memory::IsValidCheck(bone))
//            continue;
//
//        Vector3 HitPointWorld = bone->GetPosition();
//
//        // Primary LOS check before proceeding
//        if (!GamePhysics::PLOS(OriginalClosestPointOnLine, HitPointWorld, num15))
//            continue;
//
//        Vector3 ClosestPointOnLine = OriginalClosestPointOnLine;
//
//        if (GamePhysics::PLOS(ClosestPointOnLine, HitPointWorld, num15))
//        {
//            if (ClosestPointOnLine.Distance(HitPointWorld) < 3.f)
//            {
//                // Add strong multi-directional LOS validation like your reference
//                if (!GamePhysics::PLOS(ClosestPointOnLine, HitPointWorld, num15) ||
//                    !GamePhysics::PLOS(instance->get_currentPosition(), OriginalClosestPointOnLine, num15) ||
//                    !GamePhysics::PLOS(OriginalClosestPointOnLine, ClosestPointOnLine, num15) ||
//                    !GamePhysics::PLOS(CenterPosition, HitPointWorld, num15))
//                {
//                    //Log("\n LOS FAILED!");
//                    continue;
//                }
//
//                auto bestpos = ClosestPointOnLine;
//                auto distToNewpos = ClosestPointOnLine.Distance(orig);
//                auto newTraveledTime = (Time::GetDeltaTime() * Time::GetTimeScale()) * (distToNewpos / distanceTraveled);
//
//                float td = instance->get_traveledDistance();
//                td += distToNewpos;
//                instance->set_traveledDistance(td);
//
//                float tt = instance->get_traveledTime();
//                tt += newTraveledTime;
//                instance->set_traveledTime(tt);
//
//                instance->set_previousPosition(ClosestPointOnLine);
//                instance->set_currentPosition(ClosestPointOnLine);
//                instance->GetTransform()->SetPosition(ClosestPointOnLine);
//                instance->set_sentPosition(ClosestPointOnLine);
//
//                float newdist = ClosestPointOnLine.Distance(HitPointWorld);
//                if (newdist > 1.f)
//                {
//                    bestpos = ClosestPointOnLine + ((HitPointWorld - ClosestPointOnLine).Normalized() *
//                        (.98f > newdist ? newdist : .98f - .199f));
//
//                    instance->set_previousPosition(bestpos);
//                    instance->set_currentPosition(bestpos);
//
//                    auto zdistToNewpos = ClosestPointOnLine.Distance(bestpos);
//                    auto znewTraveledTime = (Time::GetDeltaTime() * Time::GetTimeScale()) * (zdistToNewpos / distanceTraveled);
//
//                    float td2 = instance->get_traveledDistance();
//                    td2 += zdistToNewpos;
//                    instance->set_traveledDistance(td2);
//
//                    instance->GetTransform()->SetPosition(bestpos);
//                    instance->set_sentPosition(bestpos);
//                }
//
//                Vector3 closest = Player->ClosestPoint(bestpos);
//                Vector3 hitpos = closest - ((closest - bestpos).Normalized() * .199f);
//
//                // Final safety LOS verification before registering hit
//                if (!GamePhysics::PLOS(ClosestPointOnLine, hitpos, num15) ||
//                    !GamePhysics::PLOS(instance->get_currentPosition(), ClosestPointOnLine, num15) ||
//                    !GamePhysics::PLOS(ClosestPointOnLine, HitPointWorld, num15) ||
//                    !GamePhysics::PLOS(CenterPosition, hitpos, num15))
//                {
//                    //Log("\n LOS FAILED FINAL CHECK!");
//                    continue;
//                }
//
//                const float NoClipRadius = 0.41f;
//                if (Combat::TestNoClipping(ClosestPointOnLine, hitpos, 0.01f, true, true, Core::LocalPlayer)) {
//                    continue;
//                }
//
//                FinishHit(instance, hitpos, Player, bone);
//            }
//        }
//    }
//
//    return false;
//}

bool ProjectileHandler::DoFatHit( Projectile* instance, float deltaTime )
{
    if ( !Core::IsConnected )
        return false;

    if ( !Settings::Combat::BulletTeleport )
        return false;

    if ( !Memory::IsValidCheck( instance ) )
        return false;

    for ( auto players : Cache::players )
    {
        auto Player = players.entity;
        if ( !Memory::IsValidCheck( Player ) )
            continue;

        if ( !Combat::IsValidTarget( Player ) )
            continue;

        int num15 = 1075904512 | 8388608 | 134217728; // original

        if ( Settings::Combat::Pierce )
        {
            num15 &= ~256;     // Deployed
            num15 &= ~1;       // Default
            num15 &= ~16;      // Water
            num15 &= ~32768;   // Vehicle_World
            num15 &= ~8192;    // Vehicle_Detailed
        }
        //int num15 = 1075904512;
        ////if (ConVar.AntiHack.projectile_terraincheck)
        //{
        //    num15 |= 8388608;
        //}
        ////if (ConVar.AntiHack.projectile_vehiclecheck)
        //{
        //    num15 |= 134217728;
        //}
        auto CurrentPosition = instance->get_currentPosition( );
        auto CurrentVelocity = instance->get_currentVelocity( );
        Vector3 a = instance->get_currentVelocity( ) * deltaTime;
        float magnitude = a.Magnitude( );
        float num2 = 1.f / magnitude;
        Vector3 vector2 = a * num2;
        bool flag = false;
        Vector3 vector3 = instance->get_currentPosition( ) + vector2 * magnitude;

        auto Line = vector3 - instance->get_currentPosition( );
        auto LineLength = Line.Magnitude( );
        Line.UnityNormalize( );

        auto CenterPosition = Player->GetTransform( )->GetPosition( ) + Vector3( 0.f, 0.9f, 0.f );
        auto v = CenterPosition - instance->get_currentPosition( );
        auto d = v.Dot( Line );

        if ( d < 0.0f )
        {
            d = 0.0f;
        }
        else if ( d > LineLength )
        {
            d = LineLength;
        }

        auto OriginalClosestPointOnLine = instance->get_currentPosition( ) + Line * d;
        auto ClosestPointOnLine = OriginalClosestPointOnLine;

        auto ClosestPoint = Player->ClosestPoint( ClosestPointOnLine );
        auto OriginalDistance = Player->Distance( ClosestPointOnLine );
        auto Distance = OriginalDistance;

        Vector3 HitPointWorld = ClosestPoint;
        if ( Distance > 3.5f )
        {
            continue;
        }

        Vector3 _vector2 = instance->get_currentVelocity( ) * 0.03125;
        float _magnitude = _vector2.Magnitude( );
        float _num2 = 1.f / _magnitude;
        Vector3 _vector3 = _vector2 * _num2;
        Vector3 _vector4 = instance->get_currentPosition( ) + _vector3 * _magnitude;
        RayLine _line = RayLine( instance->get_currentPosition( ), _vector4 );

        float num27 = std::max( _line.Distance( Core::LocalPlayer->GetEyes( )->GetPosition( ) ), 0.f );
        float num272 = std::max( _line.Distance( instance->get_currentPosition( ) ), 0.f );

        float num11 = ( Core::MagicBulletTimer + ( 2.f / 60.f ) + ( 2.f * Time::GetDeltaTime( ) ) ) * 1.5f;

        float MaxProjectileTP = 1.f + ( num11 * 0.05f ) + ( Player->get_modelState( )->HasFlag( ModelStateFlag::Sprinting ) ? num11 * 0.15f : 0.f );
        float num28 = DistanceToPlayer( Player, HitPointWorld );
        float projectile_trajectory = btp_reach;

        float deviation = std::max( _line.Distance( HitPointWorld ), 0.f );

        if ( deviation > projectile_trajectory )
        {
            Vector3 offsetDir = ( HitPointWorld - ClosestPointOnLine );
            float maxCorrection = std::min( projectile_trajectory, deviation );
            ////  Log("\n maxCorrection - %f", maxCorrection);

            //Vector3 newPosition = ClosestPointOnLine + offsetDir * maxCorrection;
            //float dist = ClosestPointOnLine.Distance(newPosition);

            //if (dist > 1.f)
            //{
            //    // Calculate how far to move closer
            //    float excess = dist - 0.8f;

            //    // Get the direction from newPosition toward ClosestPointOnLine
            //    Vector3 dir = (ClosestPointOnLine - newPosition).Normalized();

            //    // Move it back by the excess amount
            //    newPosition = newPosition + dir * excess;
            //}

            //// Also still check LOS after adjusting
            //if (!GamePhysics::PLOS(ClosestPointOnLine, newPosition, num15))
            //    continue;
            Vector3 direction = offsetDir.Normalized( );
            Vector3 newPosition = ClosestPointOnLine + direction * maxCorrection;
            //float dist = ClosestPointOnLine.Distance(newPosition);
            //if (dist > 1.f)
            //    newPosition = ClosestPointOnLine + direction * 1.f;
            if ( ClosestPointOnLine.Distance( newPosition ) > 1.f || !GamePhysics::PLOS( ClosestPointOnLine, newPosition, num15 ) )
                continue;
            //if (ClosestPointOnLine.Distance(newPosition) > 1.f || !GamePhysics::PLOS(ClosestPointOnLine, newPosition, num15))
            //{
            //    //  Log("\n ClosestPointOnLine > 1.f");

            //    continue;
            //}

            ClosestPointOnLine = newPosition;
            Distance = Core::Target.TargetPlayer->Distance( ClosestPointOnLine );
        }

        if ( num28 > MaxProjectileTP )
        {
            auto playerDistanceUsage = std::min( 0.19f, Distance - MaxProjectileTP );
            auto amountNeeded = MaxProjectileTP - playerDistanceUsage / Distance;
            auto direction = HitPointWorld - ClosestPointOnLine;
            auto newPosition = ClosestPointOnLine + ( direction * amountNeeded );

            if ( HitPointWorld.Distance( newPosition ) > 1.f )
                continue;

            HitPointWorld = newPosition;
        }

        if ( !GamePhysics::PLOS( ClosestPointOnLine, HitPointWorld, num15 ) || !GamePhysics::PLOS( instance->get_currentPosition( ), OriginalClosestPointOnLine, num15 ) ||
            !GamePhysics::PLOS( OriginalClosestPointOnLine, ClosestPointOnLine, num15 ) || !GamePhysics::PLOS( CenterPosition, HitPointWorld, num15 ) )
        {
            //Log("\n LOS FAILED!");
            continue;
        }

        instance->set_previousPosition( instance->get_currentPosition( ) );
        instance->set_currentPosition( OriginalClosestPointOnLine );
        float original_distance = instance->get_traveledDistance( );
        original_distance += instance->get_previousPosition( ).Distance( instance->get_currentPosition( ) );
        instance->set_traveledDistance( original_distance );

        float original_time = instance->get_traveledTime( );
        original_time += instance->get_previousPosition( ).Distance( instance->get_currentPosition( ) ) / CurrentVelocity.length( );
        instance->set_traveledTime( original_time );

        instance->GetTransform( )->SetPosition( OriginalClosestPointOnLine );
        instance->set_sentPosition( OriginalClosestPointOnLine );

        // DDraw::Arrow(instance->previousPosition(), instance->currentPosition(), 0.1f, CColor(0.f, 1.f, 0.f, 1.f), 30.f);

        instance->set_previousPosition( instance->get_currentPosition( ) );
        instance->set_currentPosition( ClosestPointOnLine );
        float traveledDist = instance->get_traveledDistance( );
        traveledDist += instance->get_previousPosition( ).Distance( instance->get_currentPosition( ) );
        instance->set_traveledDistance( traveledDist );

        float traveledTime = instance->get_traveledTime( );
        traveledTime += instance->get_previousPosition( ).Distance( instance->get_currentPosition( ) ) / CurrentVelocity.length( );

        instance->set_traveledTime( traveledTime );

        //  DDraw::Arrow(instance->previousPosition(), instance->currentPosition(), 0.1f, CColor(1.f, 0.f, 0.f, 1.f), 30.f);

        if ( HitPointWorld == instance->get_currentPosition( ) )
        {
            HitPointWorld.y += 0.01f;
        }

        HitTest* hitTest = HitTest::New( );
        if ( !Memory::IsValidCheck( hitTest ) )
            continue;

        Ray ray = Ray( instance->get_currentPosition( ), ( HitPointWorld - instance->get_currentPosition( ) ).Normalized( ) );

        hitTest->set_maxDistance( 1000.0f );
        hitTest->set_attackRay( ray );
        hitTest->set_didHit( true );

        Transform* hitTransform = Player->GetBoneTransform( BoneList::head );
        static Randomak rnd( Time::GetRealtimeSinceStartup( ) + Time::GetSmoothDeltaTime( ) );

        switch ( Settings::Combat::BulletTPHixBox )
        {
        case 0:
            hitTransform = Player->GetBoneTransform( BoneList::head );
            break;
        case 1:
            hitTransform = Player->GetBoneTransform( BoneList::neck );
            break;
        case 2:
            hitTransform = Player->GetBoneTransform( BoneList::pelvis );
            break;
        case 3:
            hitTransform = Player->GetBoneTransform( BoneList::spine1 );
            break;
        case 4:
        {
            static std::vector<uint32_t> bonePool{
                            head,   neck,   spine1, spine2, spine3,
                            spine4, pelvis, l_hip,  r_hip,

            };

            auto idIndex = rnd.GetUInt( 0, bonePool.size( ) - 1 );

            auto bone = bonePool[ idIndex ];

            hitTransform = Player->GetBoneTransform( bone );
            break;
        }
        }

        hitTest->set_hitTransform( hitTransform );

        if ( !Memory::IsValidCheck( hitTest->get_hitTransform( ) ) )
            continue;


        hitTest->set_hitEntity( Player );
        hitTest->set_hitPoint( hitTest->get_hitTransform( )->InverseTransformPoint( HitPointWorld ) );
        hitTest->set_hitNormal( Vector3( ) );
        hitTest->set_damageProperties( ( DamageProperties* )instance->get_damageProperties( ) );

        if ( Settings::Combat::GlassHitBox )
        {
            const auto& hit = UnityString::New( _( "glass" ) );
            hitTest->set_hitMaterial( hit );
        }

        ProjectileHandler::Trace( instance, HitPointWorld ); // the line ends where the hit is sent
        if ( instance->DoHit( hitTest, hitTest->get_hitPoint( ), hitTest->get_hitNormal( ) ) )
        {
            instance->Retire( ); // or the update hook would revive it and hit twice
            return true;
            //Core::lastHeadshotSoundTime = Time::GetRealtimeSinceStartup();
        }
    }

    return false;
}
float GetHitDist2( Projectile* instance ) {

    Vector3 ParentVel = Vector3( );
    float num = 1.f + 0.5f;
    float magnitude2 = ParentVel.Magnitude( );
    float melee_clientframes = 2.f;
    float melee_serverframes = 2.f;

    float num2 = melee_clientframes / 60.f;
    float num3 = melee_serverframes + Max3( Time::GetDeltaTime( ), Time::GetSmoothDeltaTime( ), Time::GetFixedDeltaTime( ) );
    float num4 = ( Core::MagicBulletTimer + num2 + num3 ) * num;
    float num11 = 0.1 + num4 * magnitude2 + num;

    float maxDistance = 0.1 + ( Core::MagicBulletTimer + 2.f / 60.f ) * 1.5f * Core::Target.TargetPlayer->GetParentVelocityFloat( );

    //float travel = instance->traveledTime();

//	float num6 = (travel + 2.f / 60 + 0.03125f) * 1.5f * 50.f;
//	float maxdist = 0.1f + num6 * 5.5f * ParentVel.Magnitude();
    return maxDistance;
}


bool ProjectileHandler::DoFatBulletHitMounted( Projectile* pr, Vector3 point )
{

    if ( !Core::Target.IsValid( ) )
        return false;

    if ( !Memory::IsValidCheck( Core::Target.TargetPlayer ) )
        return false;

    if ( !Memory::IsValidCheck( pr ) )
        return false;

    if ( !Settings::Combat::MountedMagic )
        return false;

    if ( !Core::Target.TargetPlayer->get_modelState( )->HasFlag( ModelStateFlag::Mounted ) )
        return false;


    float maxdist = GetHitDist2( pr );

    if ( point.Distance_to( Core::Target.WorldPosition ) > maxdist )
        return false;

    if ( !GamePhysics::PLOS( Core::Target.WorldPosition, point, 1075904512 ) ) {
        return false;
    }

    HitTest* hitTest = HitTest::New( );

    static Randomak rnd( Time::GetRealtimeSinceStartup( ) + Time::GetSmoothDeltaTime( ) );

    Ray ray = Ray( pr->get_currentPosition( ), ( point - pr->get_currentPosition( ) ).UnityNormalize( ) );

    hitTest->set_maxDistance( 1000.f );
    hitTest->set_attackRay( ray );
    hitTest->set_didHit( true );

    int bone = BoneList::head;

    Transform* hitTransform;

    switch ( Settings::Combat::BulletTPHixBox )
    {
    case 0: //head
    {
        hitTransform = Core::Target.TargetPlayer->GetBoneTransform( BoneList::head );
        break;
    }
    case 1: // neck
    {
        hitTransform = Core::Target.TargetPlayer->GetBoneTransform( BoneList::neck );
        break;
    }
    case 2: // chest
    {
        hitTransform = Core::Target.TargetPlayer->GetBoneTransform( BoneList::pelvis );
        break;
    }
    case 3: // random
    {
        static std::vector<uint32_t> bonePool{
                     head,   neck,   spine1, spine2, spine3,
                     spine4, pelvis, l_hip,  r_hip,

        };

        auto idIndex = rnd.GetUInt( 0, bonePool.size( ) - 1 );

        auto bone = bonePool[ idIndex ];

        hitTransform = Core::Target.TargetPlayer->GetBoneTransform( bone );

        break;
    }
    case 4: // closest
    {
        break;
    }
    }

    hitTest->set_hitTransform( hitTransform );
    hitTest->set_hitEntity( Core::Target.TargetPlayer );
    hitTest->set_hitPoint( hitTest->get_hitTransform( )->InverseTransformPoint( point ) );
    hitTest->set_hitNormal( Vector3( ) );
    hitTest->set_damageProperties( ( DamageProperties* )pr->get_damageProperties( ) );

    return pr->DoHit( ( HitTest* )hitTest, hitTest->get_hitPoint( ), hitTest->get_hitNormal( ) );
}