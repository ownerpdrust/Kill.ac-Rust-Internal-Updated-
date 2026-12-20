#include "pch.h"
#define SCREEN_CENTER Vector2(Screen::GetWidth() / 2.f, Screen::GetHeight() / 2.f)


bool Combat::IsValidTarget( BasePlayer* basePlayer, bool hotbar )
{
    if ( !Memory::IsValidCheck( basePlayer ) )
        return false;

    if ( basePlayer == Core::LocalPlayer )
        return false;

    bool isDead = basePlayer->IsDead( );

    if ( isDead )
        return false;

    if ( !hotbar )
    {
        bool isTeam = basePlayer->get_currentTeam( ) == Core::LocalTeamID && Core::LocalTeamID != 0;

        if ( IsIgnored( basePlayer->get_userIDString( )->read_string( ) ) )
            return false;

        if ( isTeam && Settings::Combat::IgnoreTeam )
            return false;
    }

    bool isScientist = basePlayer->prefabID( ) != 0xF4E1D514;//playerid

    if ( isScientist && Settings::Combat::IgnoreNPC )
        return false;

    bool isSleeping = basePlayer->IsSleeping( );

    if ( isSleeping && Settings::Combat::IgnoreSleepers )
        return false;

    bool inSafeZone = basePlayer->get_playerFlags( ) & PlayerFlags::SafeZone;

    if ( inSafeZone )//ignore safezone always
        return false;

    bool Wounded = basePlayer->IsWounded( );
    if ( Wounded && Settings::Combat::IgnoreWounded )
        return false;

    return true;
}

std::vector<Vector3> GeneratePointsAround( const Vector3& center, int count, float radius = 2.65f, float height = 2.0f ) {
    std::vector<Vector3> points;
    points.reserve( count ); // reserve space upfront

    const float phi = M_PI * ( 3.f - std::sqrt( 5.f ) ); // golden angle
    const float halfHeight = height * 0.5f;

    for ( int i = 0; i < count; ++i ) {
        float y = 1.f - ( i / float( count - 1 ) ) * 2.f;
        y *= halfHeight;

        float normalizedY = y / halfHeight;
        float r = std::sqrt( 1.f - normalizedY * normalizedY );

        float theta = phi * i;

        float x = std::cos( theta ) * r;
        float z = std::sin( theta ) * r;

        points.emplace_back( center + Vector3( x, y, z ) * radius );
    }

    return points;
}

bool Combat::TestNoClipping( Vector3 oldPos, Vector3 newPos, float radius, float backtracking, bool sphereCast, bool vehicleLayer, BaseEntity* ignoreEntity )
{
    int num = 1503731969;
    if ( !vehicleLayer )
    {
        num &= -8193;
    }

    Vector3 normalized = ( newPos - oldPos ).normalized( );
    Vector3 vector = oldPos - normalized * backtracking;
    float magnitude = ( newPos - vector ).Magnitude( );
    Ray ray = Ray( vector, normalized );
    RayCastHit hitInfo;
    bool flag = GamePhysics::Trace( &ray, 0.f, &hitInfo, magnitude + radius, num, QueryTriggerInteraction::Ignore, ignoreEntity );
    if ( !flag && sphereCast )
    {
        flag = GamePhysics::Trace( &ray, radius, &hitInfo, magnitude, num, QueryTriggerInteraction::Ignore, ignoreEntity );
    }

    return flag && GamePhysics::Verify( &ray, &hitInfo, 0 );
}

float Combat::MaxProjectileDistanceInstantHit( float projSpeed, float desyncTime, float dragAmount, float initialDistance,
    bool drag )
{
    if ( drag )
        projSpeed -= projSpeed * dragAmount * desyncTime;

    float maxDistance = initialDistance + ( ( desyncTime + ( 2.f / 60.f ) + ( 2.f * 0.03125f ) ) * 1.5f ) * projSpeed;

    return maxDistance;
}

AimbotTargetHeli Combat::FindAimbotTargetPatrol( Vector3 From )
{
    if ( !Core::IsConnected ||
        !Memory::IsValidCheck( Core::LocalPlayer ) ||
        !Memory::IsValidCheck( Core::MainCamera ) )
        return AimbotTargetHeli( );

    if ( !Settings::Combat::TargetPatrol )
        return AimbotTargetHeli( );

    AimbotTargetHeli ClosestTarget;

    float scaledRadius = Settings::Combat::AimbotFOV;
    int layerMask = 1075904512 | 8388608 | 134217728;

    float closestDistance = FLT_MAX;

    for ( const auto& player : Cache::vehicles )
    {
        if ( !Memory::IsValidCheck( player.entity ) )
            continue;

        auto entHash = player.entity->GetClassName_( );
        if ( HASH_RUNTIME( entHash ) != HASH_CTIME( "PatrolHelicopter" ) )
            continue;

        // if (player.prefabHsh != HASH_CTIME("PatrolHelicopter"))
           //  continue;
        Vector3 bonePosition;

        int layermask = 1218519041;
        {
            bonePosition = reinterpret_cast< BasePlayer* >( player.entity )->GetBoneTransform( BoneList::spine1 )->GetPosition( );
        }

        if ( !bonePosition.IsValid( ) )
            continue;

        Vector2 ScreenPos = Core::MainCamera->WorldToScreen( bonePosition );
        bool isOnScreen = ScreenPos.IsValid( );
        float distanceToCenter = isOnScreen ? ScreenPos.Distance( SCREEN_CENTER ) : FLT_MAX;
        float worldDistance = ( bonePosition - From ).length( );

        if ( ScreenPos.IsValid( ) )
        {
            if ( isOnScreen && ( int )distanceToCenter < scaledRadius )
            {
                scaledRadius = ( int )distanceToCenter;
                ClosestTarget.TargetPlayer = ( BasePlayer* )player.entity;
                ClosestTarget.WorldPosition = bonePosition;
            }
        }
    }

    if ( ClosestTarget.IsValid( ) )
    {
        if ( GamePhysics::PLOS( From, ClosestTarget.WorldPosition, layerMask ) && GamePhysics::PLOS( ClosestTarget.WorldPosition, From, layerMask ) )
        {
            return ClosestTarget;
        }
    }

    return ClosestTarget;
}
inline float Max33( float a1, float a2, float a3 )
{
    return std::max( std::max( a1, a2 ), a3 );
}
AimbotTarget Combat::FindAimbotTarget( Vector3 From )
{
    if ( !Core::IsConnected ||
        !Memory::IsValidCheck( Core::LocalPlayer ) ||
        !Memory::IsValidCheck( Core::MainCamera ) )
        return AimbotTarget( );

    AimbotTarget ClosestTarget;

    float scaledRadius = Settings::Combat::AimbotFOV;

    int layerMask = 1075904512 | 8388608 | 134217728;
    if ( Settings::Combat::Pierce )
    {
        layerMask &= ~256;     // Deployed
        layerMask &= ~1;       // Default
        layerMask &= ~16;      // Water
        layerMask &= ~32768;   // Vehicle_World
        layerMask &= ~8192;    // Vehicle_Detailed
    }
    float closestDistance = FLT_MAX;

    if ( !Core::AimbotPrioritySteamID.empty( ) )
    {
        auto it = std::find_if( Cache::players.begin( ), Cache::players.end( ),
            [ ]( const auto& player ) { return player.steamID == Core::AimbotPrioritySteamID; } );

        if ( it != Cache::players.end( ) && Memory::IsValidCheck( it->entity ) && Combat::IsValidTarget( it->entity ) )
        {
            Vector3 bonePos = it->entity->GetBoneTransform( BoneList::head )->GetPosition( );
            if ( bonePos.IsValid( ) )
            {
                ClosestTarget.TargetPlayer = it->entity;
                ClosestTarget.WorldPosition = bonePos;

                // Check visibility
                ClosestTarget.Visible = GamePhysics::PLOS( From, bonePos, layerMask );

                if ( GamePhysics::PLOS( From, ClosestTarget.WorldPosition, layerMask ) )
                {
                    return ClosestTarget;
                }



                // Bullet teleport logic
                if ( Settings::Combat::BulletTeleport && Memory::IsValidCheck( Core::LocalPlayer->GetHeldEntity( ) ) )
                {
                    static float send_time = Time::GetRealtimeSinceStartup( );
                    float current_time = Time::GetRealtimeSinceStartup( );

                    bool HasDownloaded = false;
                    float delay = ClosestTarget.Visible ? 0.1f : 0.05f;

                    if ( current_time - send_time > delay )
                    {
                        bool MountedMagic = Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::MountedMagic && ClosestTarget.TargetPlayer->get_modelState( )->HasFlag( ModelStateFlag::Mounted );

                        if ( MountedMagic )
                        {
                            float maxDistance;

                            Vector3 ParentVel = Vector3( );
                            float num = 1.f + 0.5f;
                            float magnitude2 = ParentVel.Magnitude( );
                            float melee_clientframes = 2.f;
                            float melee_serverframes = 2.f;

                            float num2 = melee_clientframes / 60.f;
                            float num3 = melee_serverframes + Max33( Time::GetDeltaTime( ), Time::GetSmoothDeltaTime( ), Time::GetFixedDeltaTime( ) );
                            float num4 = ( Core::MagicBulletTimer + num2 + num3 ) * num;
                            float num11 = 0.1 + num4 * magnitude2 + num;

                            maxDistance = 0.1 + ( Core::MagicBulletTimer + 2.f / 60.f ) * 1.5f * ClosestTarget.TargetPlayer->GetParentVelocityFloat( );
                            //  Log("\n maxDistance - %f : %f", maxDistance, ClosestTarget.TargetPlayer->GetParentVelocityFloat());
                            float maxDIstt = maxDistance;
                            float maxDIstyt = maxDistance;

                            Vector3 targetCenterPoint = ClosestTarget.TargetPlayer->GetTransform( )->GetPosition( ) + Vector3( 0.f, 0.9f, 0.f );
                            const Vector3 headPos = ClosestTarget.TargetPlayer->GetBoneTransform( BoneList::head )->GetPosition( );

                            for ( const Vector3& point : Core::CachedAngles2 )
                            {
                                Vector3 FakeProjectileStartPosition = targetCenterPoint + point;
                                if ( !FakeProjectileStartPosition.IsValid( ) )
                                    continue;

                                float dist = ( FakeProjectileStartPosition - targetCenterPoint ).length( );
                                float yDist = fabsf( FakeProjectileStartPosition.y - targetCenterPoint.y );

                                if ( dist > maxDIstt )
                                    continue;

                                if ( yDist > maxDIstyt )
                                    continue;

                                if ( !GamePhysics::PLOS( headPos, FakeProjectileStartPosition, layerMask ) ) continue;
                                if ( !GamePhysics::PLOS( targetCenterPoint, FakeProjectileStartPosition, layerMask ) ) continue;
                                if ( !GamePhysics::PLOS( FakeProjectileStartPosition, From, layerMask ) ) continue;
                                if ( !GamePhysics::PLOS( From, FakeProjectileStartPosition, layerMask ) ) continue;

                                ClosestTarget.WorldPosition = FakeProjectileStartPosition;
                                ClosestTarget.Visible = true;
                                return ClosestTarget;
                            }
                        }
                        else
                        {

                            float maxDIstt = 2.3f;
                            float maxDIstyt = 2.2f;

                            if ( Memory::IsValidCheck( Core::LocalPlayer->GetHeldEntity( ) ) )
                            {
                                auto entHash = HASH_RUNTIME( reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) )->GetClassName_( ) );
                                if ( entHash == HASH_RUNTIME( _( "BowWeapon" ) ) || entHash == HASH_RUNTIME( _( "CrossbowWeapon" ) ) || entHash == HASH_RUNTIME( _( "CompoundBowWeapon" ) ) )
                                {
                                    maxDIstt = 1.8f;
                                    maxDIstyt = 1.8f;
                                }
                                else
                                {
                                    maxDIstt = 2.6f;//2.3f;
                                    maxDIstyt = 2.6f;
                                }
                            }

                            Vector3 targetCenterPoint = ClosestTarget.TargetPlayer->GetTransform( )->GetPosition( ) + Vector3( 0.f, 0.9f, 0.f );
                            const Vector3 headPos = ClosestTarget.TargetPlayer->GetBoneTransform( BoneList::head )->GetPosition( );

                            std::vector<Vector3> CachedAngles;
                            for ( const Vector3& point : Core::CachedAngles )
                            {
                                Vector3 FakeProjectileStartPosition = targetCenterPoint + point;
                                if ( !FakeProjectileStartPosition.IsValid( ) )
                                    continue;

                                float dist = ( FakeProjectileStartPosition - targetCenterPoint ).length( );
                                float yDist = fabsf( FakeProjectileStartPosition.y - targetCenterPoint.y );

                                if ( dist > maxDIstt )
                                    continue;

                                if ( yDist > maxDIstyt )
                                    continue;

                                if ( !GamePhysics::PLOS( headPos, FakeProjectileStartPosition, layerMask ) ) continue;
                                if ( !GamePhysics::PLOS( targetCenterPoint, FakeProjectileStartPosition, layerMask ) ) continue;
                                if ( !GamePhysics::PLOS( FakeProjectileStartPosition, From, layerMask ) ) continue;

                                ClosestTarget.WorldPosition = FakeProjectileStartPosition;
                                ClosestTarget.Visible = true;
                                return ClosestTarget;
                            }
                        }

                        send_time = current_time;
                    }
                }

                return ClosestTarget; // return prioritized player after checks
            }
        }
        else
            goto normal;
    }
normal:

    for ( const auto& player : Cache::players )
    {
        if ( !Memory::IsValidCheck( player.entity ) )
            continue;

        if ( !Combat::IsValidTarget( player.entity ) )
            continue;

        if ( IsIgnored( player.steamID ) )
            continue;

        Vector3 bonePosition;
        switch ( Settings::Combat::AimBone )
        {
        case 0:
            bonePosition = player.entity->GetBoneTransform( BoneList::head )->GetPosition( ); break;
        case 1:
            bonePosition = player.entity->GetBoneTransform( BoneList::neck )->GetPosition( ); break;
        case 2:
            bonePosition = player.entity->GetBoneTransform( BoneList::spine1 )->GetPosition( ); break;
        case 3:
            bonePosition = player.entity->GetBoneTransform( BoneList::pelvis )->GetPosition( ); break;
        }

        if ( !bonePosition.IsValid( ) )
            continue;

        Vector2 screenPos = Core::MainCamera->WorldToScreen( bonePosition );
        bool isOnScreen = screenPos.IsValid( );
        float distanceToCenter = isOnScreen ? screenPos.Distance( SCREEN_CENTER ) : FLT_MAX;
        float worldDistance = ( bonePosition - From ).length( );

        if ( !Settings::Combat::Target360 )
        {
            if ( isOnScreen && ( int )distanceToCenter < scaledRadius )
            {
                scaledRadius = ( int )distanceToCenter;
                ClosestTarget.TargetPlayer = player.entity;
                ClosestTarget.WorldPosition = bonePosition;
            }
        }
        else
        {
            if ( isOnScreen && ( int )distanceToCenter < scaledRadius )
            {
                scaledRadius = ( int )distanceToCenter;
                closestDistance = worldDistance;
                ClosestTarget.TargetPlayer = player.entity;
                ClosestTarget.WorldPosition = bonePosition;
            }
            else if ( worldDistance < closestDistance )
            {
                closestDistance = worldDistance;
                ClosestTarget.TargetPlayer = player.entity;
                ClosestTarget.WorldPosition = bonePosition;
            }
        }
    }

    if ( ClosestTarget.IsValid( ) )
    {

        if ( Settings::Combat::VisibleCheck )
        {
            if ( GamePhysics::PLOS( From, ClosestTarget.WorldPosition, layerMask ) )
            {
                ClosestTarget.Visible = true;
                return ClosestTarget;
            }
            else
            {
                ClosestTarget.Visible = false;
            }
        }

        if ( Settings::Combat::BulletTeleport && Memory::IsValidCheck( Core::LocalPlayer->GetHeldEntity( ) ) )
        {
            static float send_time = Time::GetRealtimeSinceStartup( );
            float current_time = Time::GetRealtimeSinceStartup( );

            bool HasDownloaded = false;
            float delay = ClosestTarget.Visible ? 0.1f : 0.05f;

            if ( current_time - send_time > delay )
            {
                bool MountedMagic = Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::MountedMagic && ClosestTarget.TargetPlayer->get_modelState( )->HasFlag( ModelStateFlag::Mounted );

                if ( MountedMagic )
                {
                    float maxDistance;

                    Vector3 ParentVel = Vector3( );
                    float num = 1.f + 0.5f;
                    float magnitude2 = ParentVel.Magnitude( );
                    float melee_clientframes = 2.f;
                    float melee_serverframes = 2.f;

                    float num2 = melee_clientframes / 60.f;
                    float num3 = melee_serverframes + Max33( Time::GetDeltaTime( ), Time::GetSmoothDeltaTime( ), Time::GetFixedDeltaTime( ) );
                    float num4 = ( Core::MagicBulletTimer + num2 + num3 ) * num;
                    float num11 = 0.1 + num4 * magnitude2 + num;

                    maxDistance = 0.1 + ( Core::MagicBulletTimer + 2.f / 60.f ) * 1.5f * ClosestTarget.TargetPlayer->GetParentVelocityFloat( );
                    //  Log("\n maxDistance - %f : %f", maxDistance, ClosestTarget.TargetPlayer->GetParentVelocityFloat());
                    float maxDIstt = maxDistance;
                    float maxDIstyt = maxDistance;

                    Vector3 targetCenterPoint = ClosestTarget.TargetPlayer->GetTransform( )->GetPosition( ) + Vector3( 0.f, 0.9f, 0.f );
                    const Vector3 headPos = ClosestTarget.TargetPlayer->GetBoneTransform( BoneList::head )->GetPosition( );

                    for ( const Vector3& point : Core::CachedAngles2 )
                    {
                        Vector3 FakeProjectileStartPosition = targetCenterPoint + point;
                        if ( !FakeProjectileStartPosition.IsValid( ) )
                            continue;

                        float dist = ( FakeProjectileStartPosition - targetCenterPoint ).length( );
                        float yDist = fabsf( FakeProjectileStartPosition.y - targetCenterPoint.y );

                        if ( dist > maxDIstt )
                            continue;

                        if ( yDist > maxDIstyt )
                            continue;

                        if ( !GamePhysics::PLOS( headPos, FakeProjectileStartPosition, layerMask ) ) continue;
                        if ( !GamePhysics::PLOS( targetCenterPoint, FakeProjectileStartPosition, layerMask ) ) continue;
                        if ( !GamePhysics::PLOS( FakeProjectileStartPosition, From, layerMask ) ) continue;
                        if ( !GamePhysics::PLOS( From, FakeProjectileStartPosition, layerMask ) ) continue;

                        ClosestTarget.WorldPosition = FakeProjectileStartPosition;
                        ClosestTarget.Visible = true;
                        return ClosestTarget;
                    }
                }
                else
                {

                    float maxDIstt = 2.3f;
                    float maxDIstyt = 2.2f;

                    if ( Memory::IsValidCheck( Core::LocalPlayer->GetHeldEntity( ) ) )
                    {
                        auto entHash = HASH_RUNTIME( reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) )->GetClassName_( ) );
                        if ( entHash == HASH_RUNTIME( _( "BowWeapon" ) ) || entHash == HASH_RUNTIME( _( "CrossbowWeapon" ) ) || entHash == HASH_RUNTIME( _( "CompoundBowWeapon" ) ) )
                        {
                            maxDIstt = 1.8f;
                            maxDIstyt = 1.8f;
                        }
                        else
                        {
                            maxDIstt = 2.6f;//2.3f;
                            maxDIstyt = 2.6f;
                        }
                    }

                    Vector3 targetCenterPoint = ClosestTarget.TargetPlayer->GetTransform( )->GetPosition( ) + Vector3( 0.f, 0.9f, 0.f );
                    const Vector3 headPos = ClosestTarget.TargetPlayer->GetBoneTransform( BoneList::head )->GetPosition( );

                    std::vector<Vector3> CachedAngles;
                    for ( const Vector3& point : Core::CachedAngles )
                    {
                        Vector3 FakeProjectileStartPosition = targetCenterPoint + point;
                        if ( !FakeProjectileStartPosition.IsValid( ) )
                            continue;

                        float dist = ( FakeProjectileStartPosition - targetCenterPoint ).length( );
                        float yDist = fabsf( FakeProjectileStartPosition.y - targetCenterPoint.y );

                        if ( dist > maxDIstt )
                            continue;

                        if ( yDist > maxDIstyt )
                            continue;

                        if ( !GamePhysics::PLOS( headPos, FakeProjectileStartPosition, layerMask ) ) continue;
                        if ( !GamePhysics::PLOS( targetCenterPoint, FakeProjectileStartPosition, layerMask ) ) continue;
                        if ( !GamePhysics::PLOS( FakeProjectileStartPosition, From, layerMask ) ) continue;

                        ClosestTarget.WorldPosition = FakeProjectileStartPosition;
                        ClosestTarget.Visible = true;
                        return ClosestTarget;
                    }
                }

                send_time = current_time;
            }
        }
    }
    return ClosestTarget;
    // return Settings::Combat::UKNMagic ? ClosestTarget : AimbotTarget();
}

ItemModProjectile* Combat::GetModProjectile( )
{
    const auto& baseProjectile = reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) );
    if ( !Memory::IsValidCheck( baseProjectile ) )
        return nullptr;


    bool IsMelee = HASH_RUNTIME( baseProjectile->GetClassName_( ) ) == HASH_RUNTIME( _( "BaseMelee" ) );

    if ( !IsMelee )
    {
        const auto& mag = baseProjectile->primaryMagazine( );
        if ( !Memory::IsValidCheck( mag ) )
            return nullptr;

        const auto& ammoType = mag->ammoType( );
        if ( !Memory::IsValidCheck( ammoType ) )
            return nullptr;

        const auto& itemMod = mag->GetItemModProjectile( );
        if ( !Memory::IsValidCheck( itemMod ) )
            return nullptr;

        return itemMod;
    }
    else
    {
        ItemModProjectile* ModProjectile = ( ItemModProjectile* )Component::GetComponent( ( uintptr_t )reinterpret_cast< HeldEntity* >( baseProjectile )->GetOwnerItemDefinition( ), _( "ItemModProjectile, Assembly-CSharp" ) );

        if ( !Memory::IsValidCheck( ModProjectile ) )
            return nullptr;

        return ModProjectile;
    }
}
double ToRad1( double degrees ) {
    return degrees * ( PI / 180.0 );
}

inline quat_t ToQuat( Vector3 Euler )
{
    double heading = ToRad1( Euler.x );
    double attitude = ToRad1( Euler.y );
    double bank = ToRad1( Euler.z );

    double c1 = cosf( heading / 2 );
    double s1 = sinf( heading / 2 );
    double c2 = cosf( attitude / 2 );
    double s2 = sinf( attitude / 2 );
    double c3 = cosf( bank / 2 );
    double s3 = sinf( bank / 2 );
    double c1c2 = c1 * c2;
    double s1s2 = s1 * s2;
    quat_t Quat;
    Quat.w = c1c2 * c3 - s1s2 * s3;
    Quat.x = c1c2 * s3 + s1s2 * c3;
    Quat.y = s1 * c2 * c3 + c1 * s2 * s3;
    Quat.z = c1 * s2 * c3 - s1 * c2 * s3;
    quat_t Quat2;
    Quat2 = { Quat.y, Quat.z, ( Quat.x * -1 ), Quat.w };
    return Quat2;
}

float Dotttt( const Vector3& Vec1, const Vector3& Vec2 )
{
    return Vec1.x * Vec2.x + Vec1.y * Vec2.y + Vec1.z * Vec2.z;
}


class Line1111 {
public:
    Vector3 start;
    Vector3 end;
    Line1111( Vector3 s, Vector3 e ) {
        start = s; end = e;
    }
    Line1111( ) {}
    Vector3 ClosestPoint( Vector3 pos )
    {
        Vector3 a = end - start;
        float magnitude = a.length( );
        if ( magnitude == 0.f ) return start;
        Vector3 vector = a / magnitude;
        return start + vector * Clamp( Dotttt( pos - start, vector ), 0.f, magnitude );
    }
};

TraceResult traceProjectile( Vector3 position, Vector3 velocity, float drag, Vector3 gravity, Vector3 targetPoint ) {
    constexpr float num = 0.03125f;
    Vector3 prevPosition = position;
    float prevDist = FLT_MAX;
    Line1111 resultLine = Line1111( position, position );
    float travelTime = 0.f;
    TraceResult result;
    Vector3 hitVelocity = velocity;
    const float NoClipRadius = 0.41f;

    bool shouldDraw = true;
    for ( ; travelTime < 8.f; )
    {
        prevPosition = position;
        position += velocity * num;
        //if (Combat::TestNoClipping(velocity, position, NoClipRadius, 0.01f, true, true, Global::LocalPlayer)) {
        //	result.didHit = false;
        //	return result; // Projectile hit something (clipping)
        //}

        Line1111 line = Line1111( prevPosition, position );
        Vector3 nearest = line.ClosestPoint( targetPoint );

        float dst = nearest.Distance( targetPoint );

        if ( dst > prevDist )
        {
            break;
        }
        prevDist = dst;
        resultLine = line;

        velocity += gravity * num;
        velocity -= velocity * drag * num;
        travelTime += num;
        hitVelocity = velocity;
    }

    Vector3 hitPos = resultLine.ClosestPoint( targetPoint );
    // Core::EndPos = hitPos;
    result.hitDist = hitPos.Distance( targetPoint );
    result.hitPosition = hitPos;
    result.hitVelocity = hitVelocity;
    result.outVelocity = velocity;
    result.hitTime = travelTime - num;
    result.didHit = true;
    return result;
};

inline bool GetLocalPlayerDragAndGravity( float* drag, Vector3* gravity, float* bulletSpeed )
{
    BasePlayer* LocalPlayer = Core::LocalPlayer;

    if ( !Memory::IsValidCheck( LocalPlayer ) )
        return false;

    BaseProjectile* held = ( BaseProjectile* )LocalPlayer->GetHeldEntity( );
    if ( !Memory::IsValidCheck( held ) )
        return false;

    if ( !Memory::IsValidCheck( held->primaryMagazine( ) ) )
        return false;

    //Log("\n held - %p", held);

    ItemModProjectile* ModProjectile = held->primaryMagazine( )->GetItemModProjectile( );

    if ( !Memory::IsValidCheck( ModProjectile ) )
        return false;
    //Log("\n ModProjectile - %p", ModProjectile);

    Projectile* ProjectileInstance = ModProjectile->projectile( );

    if ( !Memory::IsValidCheck( ProjectileInstance ) )
        return false;

    //Log("\n ProjectileInstance - %p", ProjectileInstance);

    float modifier = held->get_projectileVelocityScale( );

    const auto is_compound_bow = HASH_RUNTIME( held->GetClassName_( ) ) == HASH_RUNTIME( _( "CompoundBowWeapon" ) );

    if ( is_compound_bow )
    {
        modifier = GetCompoundBowWeaponVelocity( ( uintptr_t )held, false );
    }


    /*ItemDefinition* ItemDef = active->GetItemDefinition();

    if (!Memory::IsValidCheck(ItemDef))
        return false;

    int32_t ID = ItemDef->ItemID();

    if (ID == 884424049)
        modifier = held->CompoundBowDrawVelocity();*/

    if ( bulletSpeed )
    {
        float velocity = ModProjectile->get_projectileVelocity( );
        float spread = ModProjectile->get_projectileVelocitySpread( );

        float RealModifyer;

        float attachmentVelocity = held->GetAttachmentBulletVelocity( );

        if ( attachmentVelocity >= 1.300000f )
        {
            RealModifyer = std::min( 1.f, 1.495f );
        }
        /*else if (jsonsettings::LowVelocity)
        {
            RealModifyer = minn(Global::LowVelocitySpeed, 1.495f);
        }*/
        else if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit )
        {
            RealModifyer = std::min( 1.5f, 1.495f );
        }
        else
        {
            if ( Settings::Combat::AimbotType == 0 )
            {
                RealModifyer = 1.f;
            }
            else
            {
                RealModifyer = Settings::Combat::IncreaseVelocity ? std::min( Settings::Combat::projectilespeed.value, 1.495f ) : 1.f;
            }
        }

        if ( held->GetAttachmentBulletVelocity( ) != 0.f )
            RealModifyer *= held->GetAttachmentBulletVelocity( );

        *bulletSpeed = ( velocity + spread ) * modifier * RealModifyer;
    }

    if ( drag )
        *drag = ProjectileInstance->get_drag( );
    if ( gravity )
        *gravity = Vector3( 0, -9.81f * ProjectileInstance->get_gravityModifier( ), 0 );
    return true;
}

inline bool GetLocalPlayerDragAndGravityMelee( float* drag, Vector3* gravity, float* bulletSpeed )
{
    BasePlayer* LocalPlayer = Core::LocalPlayer;

    if ( !Memory::IsValidCheck( LocalPlayer ) )
        return false;

    BaseProjectile* held = ( BaseProjectile* )LocalPlayer->GetHeldEntity( );
    if ( !Memory::IsValidCheck( held ) )
        return false;


    ItemModProjectile* ModProjectile = ( ItemModProjectile* )Component::GetComponent( ( uintptr_t )reinterpret_cast< HeldEntity* >( held )->GetOwnerItemDefinition( ), _( "ItemModProjectile, Assembly-CSharp" ) );

    if ( !Memory::IsValidCheck( ModProjectile ) )
        return false;

    Projectile* ProjectileInstance = ModProjectile->projectile( );

    if ( !Memory::IsValidCheck( ProjectileInstance ) )
        return false;

    float modifier = held->get_projectileVelocityScale( );

    if ( bulletSpeed )
    {
        float velocity = ModProjectile->get_projectileVelocity( );
        float spread = ModProjectile->get_projectileVelocitySpread( );

        float RealModifyer;
        if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit )
        {
            RealModifyer = std::min( 1.5f, 1.495f );
        }
        else
        {
            RealModifyer = Settings::Combat::IncreaseVelocity ? std::min( Settings::Combat::projectilespeed.value, 1.495f ) : 1.f;
        }
        //RealModifyer = Settings::Combat::IncreaseVelocity ? minn(Settings::Combat::projectilespeed, 1.495f) : 1.f;

        *bulletSpeed = ( velocity + spread ) * RealModifyer;
    }

    if ( drag )
        *drag = ProjectileInstance->get_drag( );
    if ( gravity )
        *gravity = Vector3( 0, -9.81f * ProjectileInstance->get_gravityModifier( ), 0 );
    return true;
}



PredictionData Combat::PredictionNewMelee( Vector3 startPosition, Vector3 target, Vector3 velocity, float predictionAccuracy )
{
    PredictionData result;
    result.outVelocity = ( target - startPosition );
    result.predictedPos = target;
    result.possible = false;

    BasePlayer* LocalPlayer = Core::LocalPlayer;

    if ( !Memory::IsValidCheck( LocalPlayer ) )
        return result;


    Vector3 gravity;
    float drag;
    float bulletSpeed;
    float gravityMod;
    float initialDistance;

    if ( !GetLocalPlayerDragAndGravityMelee( &drag, &gravity, &bulletSpeed ) ) {
        return result;
    }

    result.gravity = gravity;
    result.drag = drag;
    result.outVelocity = ( target - startPosition ).Normalize( ) * bulletSpeed;


    TraceResult best;
    TraceResult previous;
    Vector3 bestAngle;
    int iter = 0;

    float Time = Core::ProjectileTravelTime;

    target += velocity * Time;

    float stepSize = 30.f;
    Vector3 dir = ( target - startPosition ).Normalize( );
    quat_t dirRotation = GetLookRotation( dir );
    Vector3 basicEuler = GetEulerAngles( dirRotation );
    if ( basicEuler.x > 180.f ) {
        basicEuler.x -= 360.f;
    }

    int scanLimit = 100.f;
    float stepSizeMod = 3.67f;

    float left = -180.f;
    for ( float x = basicEuler.x; x < 180.f; ) {
        Vector3 euler = Vector3( x, basicEuler.y, 0 );
        Vector3 forward = ToQuat( euler ) * Vector3( 0, 0, 1 );
        Vector3 startVelocity = forward * bulletSpeed;
        auto result = traceProjectile( startPosition, startVelocity, drag, gravity, target );
        ++iter;

        bool isBetter = false;
        if ( result.didHit )
        {
            if ( !best.didHit || result.hitDist < best.hitDist )
            {
                result.outVelocity = startVelocity;
                best = result;
                bestAngle = euler;
            }

            if ( !previous.didHit || result.hitDist - 0.001f <= previous.hitDist )
            {
                isBetter = true;
            }
        }

        if ( iter >= scanLimit || ( best.didHit && best.hitDist <= predictionAccuracy ) ) {
            break;
        }

        if ( isBetter ) {
            left = x;
            x += stepSize;
            previous = result;
        }
        else {
            x = std::max( left - stepSize, -180.f ) + 0.05f;
            stepSize = std::max( stepSize / stepSizeMod, 0.05f );
            previous.didHit = false;
        }
    }

    if ( best.didHit )
    {
        if ( best.hitDist <= predictionAccuracy )
            Core::ProjectileTravelTime = best.hitTime;

        result.hitMismatch = best.hitDist;
        result.hitTime = best.hitTime;
        result.outVelocity = best.outVelocity;
        result.predictedPos = best.hitPosition;
        result.hitVelocity = best.hitVelocity;
        result.angle = bestAngle;
        result.difficulty = iter;
    }
    result.possible = ( result.hitMismatch <= predictionAccuracy );
    return result;
}


PredictionData Combat::PredictionNew( Vector3 startPosition, Vector3 target, Vector3 velocity, float predictionAccuracy, float Projectilespeed )
{

    PredictionData result;
    result.outVelocity = ( target - startPosition );
    result.predictedPos = target;
    result.possible = false;

    BasePlayer* LocalPlayer = Core::LocalPlayer;

    if ( !Memory::IsValidCheck( LocalPlayer ) )
        return result;

    Vector3 gravity;
    float drag;
    float bulletSpeed;

    if ( !GetLocalPlayerDragAndGravity( &drag, &gravity, &bulletSpeed ) ) {
        return result;
    }
    if ( Projectilespeed > 0.f )
        bulletSpeed = Projectilespeed;

    result.gravity = gravity;
    result.drag = drag;
    result.outVelocity = ( target - startPosition ).Normalize( ) * bulletSpeed;

    TraceResult best;
    TraceResult previous;
    Vector3 bestAngle;
    int iter = 0;

    bool Instant = false;

    if ( !Instant )
    {
        float timeToTravel2 = Core::ProjectileTravelTime; // TODO ADD BETTER SUPPORT FOR MOUNTED PLAYERS, ASWELL AS PLAYERS ON CARGO!
        if ( timeToTravel2 >= 0.135f )
        {
            timeToTravel2 -= 0.087571;
        }
        else
        {
            timeToTravel2 *= 0.35f;
        }
        target += velocity * timeToTravel2;
    }

    float stepSize = 30.f;
    Vector3 dir = ( target - startPosition ).Normalize( );
    quat_t dirRotation = GetLookRotation( dir );
    Vector3 basicEuler = GetEulerAngles( dirRotation );
    if ( basicEuler.x > 180.f ) {
        basicEuler.x -= 360.f;
    }

    int scanLimit = 100.f;
    float stepSizeMod = 3.67f;

    float left = -180.f;
    for ( float x = basicEuler.x; x < 180.f; )
    {
        Vector3 euler = Vector3( x, basicEuler.y, 0 );
        Vector3 forward = ToQuat( euler ) * Vector3( 0, 0, 1 );
        Vector3 startVelocity = forward * bulletSpeed;
        auto result = traceProjectile( startPosition, startVelocity, drag, gravity, target );
        ++iter;

        bool isBetter = false;
        if ( result.didHit )
        {
            if ( !best.didHit || result.hitDist < best.hitDist )
            {
                result.outVelocity = startVelocity;
                best = result;
                bestAngle = euler;
            }

            if ( !previous.didHit || result.hitDist - 0.001f <= previous.hitDist )
            {
                isBetter = true;
            }
        }

        if ( iter >= scanLimit || ( best.didHit && best.hitDist <= predictionAccuracy ) ) {
            break;
        }

        if ( isBetter ) {
            left = x;
            x += stepSize;
            previous = result;
        }
        else {
            x = std::max( left - stepSize, -180.f ) + 0.05f;
            stepSize = std::max( stepSize / stepSizeMod, 0.05f );
            previous.didHit = false;
        }
    }

    if ( best.didHit )
    {
        if ( best.hitDist <= predictionAccuracy )
            Core::ProjectileTravelTime = best.hitTime;

        result.hitMismatch = best.hitDist;
        result.hitTime = best.hitTime;
        result.outVelocity = best.outVelocity;
        result.predictedPos = best.hitPosition;
        result.hitVelocity = best.hitVelocity;
        result.angle = bestAngle;
        result.difficulty = iter;
    }
    result.possible = ( result.hitMismatch <= predictionAccuracy );
    return result;
}

bool Combat::CanSimulateTarget( )
{
    if ( !Settings::Combat::SimulateProjectile )
        return true;

    if ( !Core::IsConnected )
        return false;

    if ( !Memory::IsValidCheck( Core::LocalPlayer ) )
        return false;

    if ( !Core::Target.IsValid( ) )
        return false;

    BaseProjectile* Weapon = reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) );
    if ( !Memory::IsValidCheck( Weapon ) )
        return false;

    auto itemMod = Combat::GetModProjectile( );
    if ( !Memory::IsValidCheck( itemMod ) )
        return false;

    auto Projectile = itemMod->projectile( );
    if ( !Memory::IsValidCheck( Projectile ) )
        return false;

    auto hash = HASH_RUNTIME( Weapon->GetClassName_( ) );

    bool IsMelee = hash == HASH_RUNTIME( _( "BaseMelee" ) );
    bool BowWeapon = hash == HASH_RUNTIME( _( "BowWeapon" ) ) || hash == HASH_RUNTIME( _( "CrossbowWeapon" ) ) || hash == HASH_RUNTIME( _( "CompoundBowWeapon" ) );


    //  Vector3.Distance(firedProjectile.initialPosition, hitInfo.HitPositionWorld);

    static float send_time = Time::GetRealtimeSinceStartup( );
    float current_time = Time::GetRealtimeSinceStartup( );

    if ( current_time - send_time > 0.1f )
    {

        PredictionData res;

        if ( IsMelee )
        {
            res = Combat::PredictionNewMelee( Core::LocalPlayer->GetEyes( )->GetPosition( ), Core::Target.WorldPosition, PredictionDatas::avgVel, 0.125f );
        }
        else
        {
            res = Combat::PredictionNew( Core::LocalPlayer->GetEyes( )->GetPosition( ), Core::Target.WorldPosition, PredictionDatas::avgVel, 0.125f, 0.f );
        }

        // Check if the projectile can even hit
        if ( !res.possible )
        {
            // Projectile never gets close enough — guaranteed miss
            return false;
        }

        // Optional: add a stricter miss check based on hitMismatch distance
        if ( res.hitMismatch > 0.25f ) // tweak threshold (0.25m = miss)
        {
            return false;
        }

        int num15 = 1075904512 | 8388608 | 134217728; // original

        if ( Settings::Combat::Pierce )
        {
            num15 &= ~256;     // Deployed
            num15 &= ~1;       // Default
            num15 &= ~16;      // Water
            num15 &= ~32768;   // Vehicle_World
            num15 &= ~8192;    // Vehicle_Detailed
        }

        const auto& eyes = Core::LocalPlayer->GetEyes( )->GetPosition( );
        const auto& hitPos = res.predictedPos;

        if ( !GamePhysics::PLOS( eyes, hitPos, num15 ) ||
            !GamePhysics::PLOS( hitPos, eyes, num15 ) )
        {
            return false;
        }

        auto end_distance = hitPos.Distance( Core::Target.TargetPlayer->ClosestPoint( hitPos ) );
        if ( end_distance == 2.04f )
            return false;

        if ( Settings::Combat::InstantHit )
        {
            float modifier = 1.f;
            if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit )
                modifier = 1.495f;
            else if ( Settings::Combat::IncreaseVelocity )
                modifier = std::min( Settings::Combat::projectilespeed.value, 1.495f );

            float bulletSpeed = ( itemMod->get_projectileVelocity( ) + itemMod->get_projectileVelocitySpread( ) ) * modifier;
            float num10 = 0.1f + ( Core::MagicBulletTimer + 2.f / 60.f ) * 1.5f;
            float instantHitMaxDist = Projectile->get_initialDistance( ) + num10 * bulletSpeed;
            float num14 = Core::LocalPlayer->GetEyes( )->GetPosition( ).Distance( hitPos );

            if ( num14 > instantHitMaxDist )
            {
                return false;
            }
        }

        send_time = current_time;
        return true;
    }

    return false;
}

Vector3 EngineLerp( Vector3 a, Vector3 b, float c )
{
    using LocalP = Vector3( * )( Vector3, Vector3, float );
    static LocalP Lerpxd = reinterpret_cast< LocalP >( Memory::read<uintptr_t>( il2cpp::FindMethod_2( _( "Vector3" ), _( "Lerp" ), _( "UnityEngine" ), 3 ) ) );
    if ( !Memory::IsValidCheck( Lerpxd ) )
        return Vector3( );

    static auto func_info = detail::g_uwd_caller->generate( Lerpxd );

    Vector3 data;
    detail::g_uwd_caller->call<void>( &func_info, &data, &a, &b, c );
    return data;
}

void Combat::SimulateMovement( )
{
    if ( Settings::Combat::TargetPatrol && Core::TargetPatrol.IsValid( ) )
    {
        float deltaTime = Time::GetDeltaTime( );

        float lerpFactor = 10.f * deltaTime;

        float baseSmoothingFactor = 10.f;

        float smoothingFactor = baseSmoothingFactor * deltaTime;

        Vector3 newVelocity = Core::TargetPatrol.TargetPlayer->GetWorldVelocity( );

        PredictionDatas::smoothedVel1 = ( PredictionDatas::smoothedVel1 * ( 1.0f - smoothingFactor ) ) + ( newVelocity * smoothingFactor );
        PredictionDatas::avgVel1 = EngineLerp( PredictionDatas::prevVel1, PredictionDatas::smoothedVel1, lerpFactor );
        PredictionDatas::prevVel1 = PredictionDatas::avgVel1;
    }

    if ( Core::Target.IsValid( ) )
    {
        float deltaTime = std::clamp( Time::GetDeltaTime( ), 0.0001f, 0.05f ); // Avoid instability on low/high framerates
        float lerpFactor = std::clamp( 10.f * deltaTime, 0.f, 1.f );
        float baseSmoothingFactor = 12.f; // Slightly higher for better responsiveness
        float smoothingFactor = std::clamp( baseSmoothingFactor * deltaTime, 0.f, 1.f );

        Vector3 newVelocity = Core::Target.TargetPlayer->GetWorldVelocity( );

        PredictionDatas::smoothedVel = PredictionDatas::smoothedVel * ( 1.0f - smoothingFactor ) + newVelocity * smoothingFactor;
        PredictionDatas::avgVel = EngineLerp( PredictionDatas::prevVel, PredictionDatas::smoothedVel, lerpFactor );
        PredictionDatas::prevVel = PredictionDatas::avgVel;
    }
}

Vector3 GetModifiedAimConeDirection( float aimCone, Vector3 inputVec, bool anywhereInside )
{
    quat_t lhs = GetLookRotation( inputVec );
    aimCone = std::max( aimCone, 0.f );
    Vector2 vector = anywhereInside ? Random::insideUnitCircle( ) : Random::insideUnitCircle( ).Normalize( );
    return lhs * quat_t::EngineEuler( vector.x * aimCone * 0.5f, vector.y * aimCone * 0.5f, 0.f ) * Vector3( 0.f, 0.f, 1.f );
}

AimbotTarget Combat::FindHotbarTarget( Vector3 From, float fov )
{
    if ( !Settings::Players::PlayerInventory )
        return AimbotTarget( );

    if ( !From.IsValid( ) )
        return AimbotTarget( );

    if ( !Memory::IsValidCheck( Core::MainCamera ) )
        return AimbotTarget( );

    if ( !Memory::IsValidCheck( Core::LocalPlayer ) )
        return AimbotTarget( );

    AimbotTarget ClosestTarget;

    int layerMask = 1218519041;

    std::ranges::reverse_view rv{ Cache::players };
    for ( const auto& player : rv )
    {
        if ( !Memory::IsValidCheck( player.entity ) )
            continue;

        if ( Combat::IsValidTarget( player.entity ) )
        {
            Vector3 bonePosition;
            Vector3 closestBonePosition;
            bonePosition = player.entity->GetBoneTransform( BoneList::head )->GetPosition( );

            auto bestPointScreenPosition = Camera::GetMain( )->WorldToScreen( bonePosition );

            if ( bestPointScreenPosition.IsValid( ) )
            {
                float distance = bestPointScreenPosition.Distance( SCREEN_CENTER );

                if ( distance < fov )
                {
                    fov = distance;
                    ClosestTarget.TargetPlayer = player.entity;
                    ClosestTarget.WorldPosition = bonePosition;
                }
            }
        }
    }

    if ( ClosestTarget.IsValid( ) )
    {
        if ( GamePhysics::PLOS( From, ClosestTarget.WorldPosition, layerMask ) && GamePhysics::PLOS( ClosestTarget.WorldPosition, From, layerMask ) )
        {
            return ClosestTarget;
        }
    }

    return ClosestTarget;
}