#include "pch.h"


void OnMelee( uintptr_t projShoot )
{
	BaseProjectile* baseProjectile = ( BaseProjectile* )Core::LocalPlayer->GetHeldEntity( );
	if ( !Memory::IsValidCheck( baseProjectile ) )
		return;


	ItemModProjectile* ModProjectile = ( ItemModProjectile* )Component::GetComponent( ( uintptr_t )reinterpret_cast< HeldEntity* >( baseProjectile )->GetOwnerItemDefinition( ), _( "ItemModProjectile, Assembly-CSharp" ) );

	if ( !Memory::IsValidCheck( ModProjectile ) )
		return;

	uintptr_t ProjecitleShootList = Memory::read<uintptr_t>( projShoot + Offsets::ProjectileShoot::projectiles );
	if ( !Memory::IsValidCheck( ProjecitleShootList ) )
		return;

	auto ProjecitleShootList12 = UnityList( ProjecitleShootList );


	Vector3 BodyFoward = Core::LocalPlayer->GetEyes( )->BodyForward( );

	int NumProjectiles = Memory::read<int>( ModProjectile + Offsets::Field::ItemModProjectile_numProjectiles ); //numProjectiles

	float modifier = 0.f;

	//modifier = baseProjectile->GetGetProjectileVelocityScale();

	float RealModifyer;

	if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit )
	{
		RealModifyer = std::min( 1.5f, 1.495f );
	}
	else
	{
		RealModifyer = Settings::Combat::IncreaseVelocity ? std::min( Settings::Combat::projectilespeed.value, 1.495f ) : 1.f;
	}

	float bulletSpeed = ( ModProjectile->get_projectileVelocity( ) + ModProjectile->get_projectileVelocitySpread( ) ) * RealModifyer;
	//Log("\n bulletSpeed - %f", bulletSpeed);
	Vector3	SuckMyNutsNigga;

	if ( Settings::Combat::Aimbot && Settings::Combat::AimbotType.value == 1 && Settings::Combat::AimbotKey.value.Active( ) )
	{
		if ( BodyFoward.IsValid( ) )
		{
			int projectileID;
			for ( size_t i = 0; i < ProjecitleShootList12.GetCount( ); i++ )
			{
				if ( Core::Target.IsValid( ) && !Core::Target.TargetPlayer->IsFriend( ) )
				{
					PredictionData res = Combat::PredictionNewMelee( Core::LocalPlayer->GetEyes( )->GetPosition( ), Core::Target.WorldPosition, PredictionDatas::avgVel, 0.125f );

					if ( res.possible && Core::Target.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
						BodyFoward = res.outVelocity.Normalize( );
				}

				if ( auto projectile = ProjecitleShootList12.Get( i ) )
				{
					projectileID = Memory::read<int>( ( uintptr_t )projectile + Offsets::ProjectileShoot_Projectile::projectileID ); //0x14
					//L//og("\n projectileID - %d", projectileID);
					//Log("\n CacheProj:projectileID - %d", Core::CacheProj->projectileID());

					if ( BodyFoward.IsValid( ) )
					{
						SuckMyNutsNigga = GetModifiedAimConeDirection( 0.f, BodyFoward, NumProjectiles <= 1 );
					}

					//if (SuckMyNutsNigga.IsValid() && Core::Target.IsValid())
					//{
					//	Memory::write<Vector3>((uintptr_t)projectile + Offsets::ProjectileShoot_Projectile::StartVel, SuckMyNutsNigga * bulletSpeed);
					//}

					if ( SuckMyNutsNigga.IsValid( ) )
					{
						if ( !Memory::IsValidCheck( Core::CachedProjectile ) )
							continue;

						//if (Core::CachedProjectile->get_currentPosition().Distance(Core::Target.WorldPosition) <= 30.f)
						//{
//
						//}

						//projectile->StartVel() = (SuckMyNutsNigga * bulletSpeed);
						Memory::write<Vector3>( ( uintptr_t )projectile + Offsets::ProjectileShoot_Projectile::StartVel, SuckMyNutsNigga * bulletSpeed );
						//	Memory::write<Vector3>((uintptr_t)projectile + Offsets::ProjectileShoot_Projectile::StartPos, Core::LocalPlayer->GetEyes()->GetPosition());

							//if (Core::CachedProjectile->projectileID() != projectileID)
							//	continue;

						Core::CachedProjectile->set_currentVelocity( SuckMyNutsNigga * bulletSpeed );
						Core::CachedProjectile->set_initialVelocity( SuckMyNutsNigga * bulletSpeed );
						//Core::CachedProjectile->GetTransform()->SetPosition(Core::LocalPlayer->GetEyes()->GetPosition());
						if ( Settings::Combat::BulletTeleport && Core::Target.IsValid( ) && Core::ProjectileTravelTime <= 0.093750f )
						{
							Core::CachedProjectile->set_integrity( 0 );
						}
					}
				}
			}
		}
	}
}

void Hooks::ProjectileShootStream( void* _This, void* Stream )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif
	//Log("\n hooked");

	//Core::StartReload = true;
	//Core::DoneReload = false;
	//Core::fixed_time_since_shot = Time::GetFixedTime();
	Core::g_fLastShotTime = Time::GetFixedTime( );
	Core::reloadStarted = false;
	Core::justShot = true;

	if ( Settings::Combat::MemoryAimbot )
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );

	const auto& baseProjectile = reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) );
	if ( !Memory::IsValidCheck( baseProjectile ) )
	{
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}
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
		}
	}

	if ( !Settings::Combat::Aimbot || !Settings::Combat::AimbotKey.value.Active( ) )
	{
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}

	const auto is_melee = HASH_RUNTIME( baseProjectile->GetClassName_( ) ) == HASH_RUNTIME( _( "BaseMelee" ) );
	const auto is_compound_bow = HASH_RUNTIME( baseProjectile->GetClassName_( ) ) == HASH_RUNTIME( _( "CompoundBowWeapon" ) );

	if ( is_melee )
	{
		OnMelee( ( uintptr_t )_This );
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}

	const auto& mag = baseProjectile->primaryMagazine( );
	if ( !Memory::IsValidCheck( mag ) )
	{
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}

	const auto& ammoType = mag->ammoType( );
	if ( !Memory::IsValidCheck( ammoType ) )
	{
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}

	const auto& itemMod = mag->GetItemModProjectile( );
	if ( !Memory::IsValidCheck( itemMod ) )
	{
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}

	const auto& ProjecitleShootList = Memory::read<uintptr_t>( ( uintptr_t )_This + Offsets::ProjectileShoot::projectiles );
	if ( !Memory::IsValidCheck( ProjecitleShootList ) )
	{
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}

	auto ProjecitleShootList12 = UnityList( ProjecitleShootList );

	float GetAimCone = baseProjectile->GetAimCone( );


	ItemModProjectile* ModProjectile = Combat::GetModProjectile( );
	if ( !Memory::IsValidCheck( ModProjectile ) )
	{
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}

	float ProjectileSpread = ModProjectile->get_projectileSpread( );

	float GetSpreadScalar = ModProjectile->GetSpreadScalar( );

	uint64_t AimConeCurve = baseProjectile->aimconeCurve( ); //O::BaseProjectile::aimconeCurve
	if ( !Memory::IsValidCheck( AimConeCurve ) )
	{
		return CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );
	}

	using LocalP = float( * )( uint64_t, float );
	LocalP Evaluate = reinterpret_cast< LocalP >( Memory::read<uintptr_t>( il2cpp::FindMethod_2( _( "AnimationCurve" ), _( "Evaluate" ), _( "UnityEngine" ) ) ) );
	static auto func_infoEval = detail::g_uwd_caller->generate( Evaluate );
	float num3 = detail::g_uwd_caller->call<float>( &func_infoEval, AimConeCurve, randomRange( 0.0f, 1.0f ) );

	Vector3	SuckMyNutsNigga;

	int NumProjectiles = Memory::read<int>( ModProjectile + Offsets::Field::ItemModProjectile_numProjectiles ); //numProjectiles

	float modifier = 0.f;

	//DoLowVelocity((uintptr_t)_This);

	if ( is_compound_bow )
	{
		modifier = GetCompoundBowWeaponVelocity( ( uintptr_t )baseProjectile, false );
	}
	else
	{
		modifier = baseProjectile->get_projectileVelocityScale( );
	}

	float RealModifyer;

	float attachmentVelocity = baseProjectile->GetAttachmentBulletVelocity( );

	if ( attachmentVelocity >= 1.300000f )
	{
		RealModifyer = std::min( 1.f, 1.495f );
	}
	//else if (jsonsettings::LowVelocity && Core::::CanLowVelocity)
	//{
	//	RealModifyer = minn(Core::::LowVelocitySpeed, 1.495f);
	//}
	else if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit )
	{
		RealModifyer = std::min( 1.5f, 1.495f );
	}
	else
	{
		RealModifyer = Settings::Combat::IncreaseVelocity ? std::min( Settings::Combat::projectilespeed.value, 1.495f ) : 1.f;
	}

	if ( baseProjectile->GetAttachmentBulletVelocity( ) != 0.f )
		RealModifyer *= baseProjectile->GetAttachmentBulletVelocity( );
	//Log("\n 1");
	int aimbot_percentage = ( rand( ) % ( 100 - 1 + 1 ) ) + 1;

	float bulletSpeed = ( itemMod->get_projectileVelocity( ) + itemMod->get_projectileVelocitySpread( ) ) * modifier * RealModifyer;
	Vector3 BodyFoward = Core::LocalPlayer->GetEyes( )->BodyForward( );

	int projectileID;
	for ( size_t i = 0; i < ProjecitleShootList12.GetCount( ); i++ )
	{
		uintptr_t* projectileShootInstance = ProjecitleShootList12.Get<uintptr_t*>( i );

		if ( !Memory::IsValidCheck( projectileShootInstance ) )
			continue;

		if ( aimbot_percentage <= ( int )Settings::Combat::AimbotAccuracy )
		{
			if ( Core::Target.IsValid( ) && Core::Target.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
			{
				//Log("\n 2");

				//projectileID = Memory::read<int>(projectileShootInstance + Offsets::ProjectileShoot_Projectile::projectileID);
				PredictionData res = Combat::PredictionNew( Core::LocalPlayer->GetEyes( )->GetPosition( ), Core::Target.WorldPosition, PredictionDatas::avgVel, 0.125f, 0.f );
				if ( res.possible )
					BodyFoward = res.outVelocity.Normalize( );
				//Log("\n 3");

				float GetIndexSpreadScalar = ModProjectile->GetIndexedSpreadScalar( x, NumProjectiles );

				float num4 = ( NumProjectiles <= 1 ) ? GetSpreadScalar : GetIndexSpreadScalar;

				float num5 = num3 * GetAimCone + ProjectileSpread * num4;

				if ( Settings::Weapon::NoSpread )
					num5 *= Settings::Weapon::SpreadAmount / 100.f;
				//Log("\n 4");

				Vector3	SuckMyNutsNigga = GetModifiedAimConeDirection( num5, BodyFoward, NumProjectiles <= 1 );
				//Log("\n xd");
				if ( IsShotgun )
				{
					if ( SuckMyNutsNigga.IsValid( ) )
					{
						if ( Settings::Combat::UKNMagic )
						{
							Memory::write<Vector3>( ( uintptr_t )projectileShootInstance + Offsets::ProjectileShoot_Projectile::StartPos, Core::Target.WorldPosition );
						}

						Memory::write<Vector3>( ( uintptr_t )projectileShootInstance + Offsets::ProjectileShoot_Projectile::StartVel, SuckMyNutsNigga * bulletSpeed );

						for ( auto it = g_projectiles.begin( ); it != g_projectiles.end( ); ++it )
						{
							int id = it->first;
							Projectile* projectile = it->second;

							if ( !Memory::IsValidCheck( projectile ) )
								continue;

							projectile->set_currentVelocity( SuckMyNutsNigga * bulletSpeed );
							projectile->set_initialVelocity( SuckMyNutsNigga * bulletSpeed );

							if ( Settings::Combat::UKNMagic )
							{
								projectile->GetTransform( )->SetPosition( Core::Target.WorldPosition );
							}

							if ( Settings::Combat::BulletTeleport && Core::Target.IsValid( ) && Core::Target.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) && Core::ProjectileTravelTime <= 0.093750f )
							{
								projectile->set_integrity( 0 );
							}
							//printf("Projectile ID: %d, Projectile*: %p\n", id, projectile);
						}
					}
				}
				else
				{
					if ( SuckMyNutsNigga.IsValid( ) )
					{
						if ( !Memory::IsValidCheck( Core::CachedProjectile ) )
							continue;

						if ( Settings::Combat::InstantHit )
						{
							Vector3 position = Core::Target.TargetPlayer->GetBoneTransform( BoneList::penis )->GetPosition( ) + Vector3( 0.f, -0.9f, 0.f );

							float Distance = Core::LocalPlayer->GetEyes( )->GetPosition( ).Distance( position );

							float num10 = 0.1 + ( Core::MagicBulletTimer + 2.f / 60.f ) * 1.5f;

							float max_distance = Core::CachedProjectile->get_initialDistance( ) + num10 * bulletSpeed;

							if ( Distance < max_distance && Core::ProjectileTravelTime < 1.f )
							{
								Core::InitialDistanceDebug = Distance;
							}
						}

						auto originalInitialDistance = Core::CachedProjectile->get_initialDistance( );
						if ( Settings::Combat::InstantHit )
						{
							Core::CachedProjectile->set_initialDistance( Core::InitialDistanceDebug );
						}

						Memory::write<Vector3>( ( uintptr_t )projectileShootInstance + Offsets::ProjectileShoot_Projectile::StartVel, SuckMyNutsNigga * bulletSpeed );
						Core::CachedProjectile->set_currentVelocity( SuckMyNutsNigga * bulletSpeed );
						Core::CachedProjectile->set_initialVelocity( SuckMyNutsNigga * bulletSpeed );
						//Log("\n xd 2");

						if ( Settings::Combat::BulletTeleport && Core::Target.IsValid( ) && Core::Target.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) && Core::ProjectileTravelTime <= 0.093750f )
						{
							Core::CachedProjectile->set_integrity( 0 );
						}

						Core::CachedProjectile->set_initialDistance( originalInitialDistance );
					}
				}

			}
			else if ( Core::TargetPatrol.IsValid( ) && Core::TargetPatrol.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
			{
				projectileID = Memory::read<int>( projectileShootInstance + Offsets::ProjectileShoot_Projectile::projectileID );
				PredictionData res = Combat::PredictionNew( Core::LocalPlayer->GetEyes( )->GetPosition( ), Core::TargetPatrol.WorldPosition, PredictionDatas::avgVel1, 0.125f, 0.f );
				if ( res.possible )
					BodyFoward = res.outVelocity.Normalize( );

				float GetIndexSpreadScalar = ModProjectile->GetIndexedSpreadScalar( x, NumProjectiles );

				float num4 = ( NumProjectiles <= 1 ) ? GetSpreadScalar : GetIndexSpreadScalar;

				float num5 = num3 * GetAimCone + ProjectileSpread * num4;

				if ( Settings::Weapon::NoSpread )
					num5 *= Settings::Weapon::SpreadAmount / 100.f;

				Vector3	SuckMyNutsNigga = GetModifiedAimConeDirection( num5, BodyFoward, NumProjectiles <= 1 );
				//Log("\n xd");
				if ( IsShotgun )
				{
					if ( SuckMyNutsNigga.IsValid( ) )
					{
						Memory::write<Vector3>( ( uintptr_t )projectileShootInstance + Offsets::ProjectileShoot_Projectile::StartVel, SuckMyNutsNigga * bulletSpeed );

						for ( auto it = g_projectiles.begin( ); it != g_projectiles.end( ); ++it )
						{
							int id = it->first;
							Projectile* projectile = it->second;

							if ( !Memory::IsValidCheck( projectile ) )
								continue;

							projectile->set_currentVelocity( SuckMyNutsNigga * bulletSpeed );
							projectile->set_initialVelocity( SuckMyNutsNigga * bulletSpeed );

							if ( Settings::Combat::BulletTeleport && Core::TargetPatrol.IsValid( ) && Core::TargetPatrol.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) && Core::ProjectileTravelTime <= 0.093750f )
							{
								projectile->set_integrity( 0 );
							}
							//printf("Projectile ID: %d, Projectile*: %p\n", id, projectile);
						}
					}
				}
				else
				{
					if ( SuckMyNutsNigga.IsValid( ) )
					{
						if ( !Memory::IsValidCheck( Core::CachedProjectile ) )
							continue;

						Memory::write<Vector3>( ( uintptr_t )projectileShootInstance + Offsets::ProjectileShoot_Projectile::StartVel, SuckMyNutsNigga * bulletSpeed );
						Core::CachedProjectile->set_currentVelocity( SuckMyNutsNigga * bulletSpeed );
						Core::CachedProjectile->set_initialVelocity( SuckMyNutsNigga * bulletSpeed );
						//Log("\n xd 2");

						if ( Settings::Combat::BulletTeleport && Core::TargetPatrol.IsValid( ) && Core::TargetPatrol.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) && Core::ProjectileTravelTime <= 0.093750f )
						{
							Core::CachedProjectile->set_integrity( 0 );
						}	
					}
				}
			}
		}
	}

	CallOriginalSafeCached<void>( Hooks::ProjectileShootStreamhk.get_original( ), _This, Stream );

#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
}