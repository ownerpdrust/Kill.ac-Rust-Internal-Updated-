#include "pch.h"


void Hooks::PlayerProjectileAttack__WriteToStream( PlayerProjectileAttack* instance, void* Stream )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif

	//auto test = (Projectile*)GetRBX();
	//if (test)
	//{
	//	auto htt = test->get_hitTest();
	//	if (!Memory::IsValidCheck(htt))
	//	{
	//		//test->set_hitTest(HitTest::New());
	//		Log("\n hittest - 0x%X", htt);
	//	}
	//}
	//Log("\n test");

	if ( Settings::Combat::WaterReflect )
	{
		auto playerAttack = instance->get_playerAttack( );
		if ( Memory::IsValidCheck( playerAttack ) && Memory::IsValidCheck( playerAttack->get_attack( ) ) && Core::Target.IsValid( ) )
		{
			int id_to_check = playerAttack->get_projectileID( );

			const auto is_melee = HASH_RUNTIME( reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) )->GetClassName_( ) ) == HASH_RUNTIME( _( "BaseMelee" ) );

			if ( !is_melee )
			{
				auto mod = reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) )->primaryMagazine( )->GetItemModProjectile( );

				if ( Memory::IsValidCheck( Core::CacheProjWater ) )
				{
					Vector3 hitVel = instance->get_hitVelocity( );

					Vector3 BodyFoward;
					PredictionData res = Combat::PredictionNew( Core::CacheProjWater->get_currentPosition( ), Core::Target.WorldPosition, PredictionDatas::avgVel, 0.125f, 0 );

					if ( res.possible )
					{
						float modifier = reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) )->get_projectileVelocityScale( );

						float RealModifyer;

						float attachmentVelocity = reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) )->GetAttachmentBulletVelocity( );

						if ( attachmentVelocity >= 1.300000f )
						{
							RealModifyer = std::min( 1.f, 1.495f );
						}
						//else if (jsonsettings::LowVelocity && Global::CanLowVelocity)
						//{
						//	RealModifyer = minn(Global::LowVelocitySpeed, 1.495f);
						//}
						else if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit )
						{
							RealModifyer = std::min( 1.5f, 1.495f );
						}
						else
						{
							RealModifyer = Settings::Combat::IncreaseVelocity ? std::min( Settings::Combat::projectilespeed.value, 1.495f ) : 1.f;
						}

						if ( reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) )->GetAttachmentBulletVelocity( ) != 0.f )
							RealModifyer *= reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) )->GetAttachmentBulletVelocity( );

						float bulletSpeed = ( mod->get_projectileVelocity( ) + mod->get_projectileVelocitySpread( ) ) * modifier * RealModifyer;

						Vector3 position = res.outVelocity.Normalize( );
						//auto new_velocity = res.outVelocity.Normalize();

						//Vector3 velocity = new_velocity * bulletSpeed;

						//// Compute angle between previous and current velocity
						//float angleBetween = std::acos(hitVel.Dot(velocity) / (hitVel.length() * velocity.length())) * (180.f / 3.14159265359f);

						//// Compute magnitude ratio
						//float magnitudeRatio = hitVel.length() / velocity.length();

						//// ConVar limits
						//const float projectile_anglechange = 60.f;
						//const float projectile_velocitychange = 1.1f;

						//// Only update if within allowed limits
						//if (angleBetween <= projectile_anglechange && magnitudeRatio <= projectile_velocitychange && GamePhysics::PLOS(Core::CacheProjWater->get_currentPosition(), position, 1075904512))
						//{
						//	Core::CacheProjWater->set_currentVelocity(velocity);
						//	Vector3 newPos = Core::CacheProjWater->get_currentPosition() + Core::CacheProjWater->get_currentVelocity().Normalized() * 0.001f;
						//	Core::CacheProjWater->set_currentPosition(newPos);
						//	instance->set_hitVelocity(velocity);
						//}

						if ( GamePhysics::PLOS( Core::CacheProjWater->get_currentPosition( ), position, 1075904512 ) )
						{
							auto new_velocity = res.outVelocity.Normalize( );
							Core::CacheProjWater->set_currentVelocity( new_velocity * bulletSpeed );
							Vector3 newPos = Core::CacheProjWater->get_currentPosition( ) + Core::CacheProjWater->get_currentVelocity( ).Normalized( ) * 0.001f;
							Core::CacheProjWater->set_currentPosition( newPos );

							//Core::CacheProjWater->currentPosition() += Global::CacheProjWater->currentVelocity().Normalized() * .001f;
							instance->set_hitVelocity( new_velocity * bulletSpeed );
						}
					}
				}
			}
		}
	}

	if ( Settings::Combat::PatrolMagic && Settings::Combat::TargetPatrol )
	{
		if ( Core::TargetPatrol.IsValid( ) && Core::TargetPatrol.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
		{
			auto weakspot = reinterpret_cast< PatrolHelicopter* >( Core::TargetPatrol.TargetPlayer )->get_weakspots( );
			if ( Memory::IsValidCheck( weakspot ) )
			{
				auto playerAttack = instance->get_playerAttack( );
				if ( Memory::IsValidCheck( playerAttack ) && Memory::IsValidCheck( playerAttack->get_attack( ) ) )
				{
					auto attack = playerAttack->get_attack( );
					if ( Memory::IsValidCheck( attack ) )
					{
						bool tail_alive = false;
						bool main_alive = false;
						for ( int i = 0; i < weakspot->GetSize( ); i++ ) {
							auto weakspost = weakspot->Get( i );
							if ( !weakspost )
								continue;


							auto health = weakspost->get_health( );
							if ( health > 0 ) {
								if ( i == 0 ) {
									main_alive = true;
								}
								else {
									tail_alive = true;
								}
							}
						}

						if ( tail_alive ) {
							attack->set_hitBone( 2699525250 );
							attack->set_hitPartID( 2306822461 );
							auto ClosestTransform = Core::TargetPatrol.TargetPlayer->GetTransform( );


							Vector3 NewEffectPos = ClosestTransform->InverseTransformPoint( ClosestTransform->GetPosition( ) );

							attack->set_hitPositionLocal( NewEffectPos );
							//attack->GetHitPositionLocal() = { .9f, -.4f, .1f };
							attack->set_hitNormalLocal( Vector3( .9f, -.4f, .1f ) );
						}
						else if ( main_alive ) {
							attack->set_hitBone( 224139191 );
							attack->set_hitPartID( 2306822461 );

							auto ClosestTransform = Core::TargetPatrol.TargetPlayer->GetTransform( );


							Vector3 NewEffectPos = ClosestTransform->InverseTransformPoint( ClosestTransform->GetPosition( ) );

							attack->set_hitPositionLocal( NewEffectPos );
							//attack->GetHitPositionLocal() = { .9f, -.4f, .1f };
							attack->set_hitNormalLocal( Vector3( .9f, -.4f, .1f ) );
						}
					}

				}
			}
		}
	}

	if ( Settings::Combat::BulletTeleport && Core::Target.IsValid( ) && Core::Target.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
	{
		auto playerAttack = instance->get_playerAttack( );
		if ( Memory::IsValidCheck( playerAttack ) && Memory::IsValidCheck( playerAttack->get_attack( ) ) )
		{
			auto attack = playerAttack->get_attack( );
			int id_to_check = playerAttack->get_projectileID( );

			auto ClosestTransform = Core::Target.TargetPlayer->GetTransform( );
			if ( Memory::IsValidCheck( attack ) && Memory::IsValidCheck( ClosestTransform ) )
			{
				//if (Memory::IsValidCheck(Core::CachedProjectile))
				//{
				//	if (Core::CachedProjectile->get_projectileID() == id_to_check)
				//	{
				//		Log("\n id matches!");
				//		float Dist = Vector3().Distance3D(Core::CachedProjectile->get_currentPosition(), Core::Target.WorldPosition);
				//		if (Dist <= 0.1)
				//		{
				//			if (Core::CachedProjectile)
				//			{
				//				attack->set_hitPositionWorld(Core::CachedProjectile->get_currentPosition());
				//				//Classes::DDrawLine(Attack->hitPositionWorld, projectile->currentPosition(), ColorPicker::BulletRGBBool ? RGBA(0.08f).GetUnityColor() : ColorPicker::BulletTracer.GetUnityColor(), 4, false, true);
				//			}
				//		}

				//	}
				//}
				//for (const auto& pair : Core::CachedProjectile) {
				//	int id = pair.first;
				//	Projectile* projectile = pair.second;

				//	if (projectile && id == id_to_check) {
				//		float Dist = Vector3().Distance3D(projectile->currentPosition(), Global::Target.WorldPosition);
				//		if (Dist <= 0.1)
				//		{
				//			if (projectile)
				//			{
				//				attack->GetHitPositionWorld() = projectile->currentPosition();
				//				//Classes::DDrawLine(Attack->hitPositionWorld, projectile->currentPosition(), ColorPicker::BulletRGBBool ? RGBA(0.08f).GetUnityColor() : ColorPicker::BulletTracer.GetUnityColor(), 4, false, true);
				//			}
				//		}


				//	}
				//}


				Vector3 NewEffectPos = ClosestTransform->InverseTransformPoint( ClosestTransform->GetPosition( ) );

				attack->set_hitPositionLocal( NewEffectPos );
			}
		}
	}

	auto ret = CallOriginalSafeCached<uintptr_t>( Hooks::PlayerProjectileAttack__WriteToStreamhk.get_original( ), instance, Stream );

#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
	return ( void )ret;
}