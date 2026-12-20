#include "pch.h"

void Hooks::OnViewmodelEvent( BaseMelee* _This, UnityString* str )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif
	BaseProjectile* baseProjectile = ( BaseProjectile* )_This;
	if ( !Memory::IsValidCheck( baseProjectile ) )
	{
		return CallOriginalSafeCached<void>( Hooks::OnViewmodelEventhk.get_original( ), _This, str );
	}

	ItemModProjectile* ModProjectile = ( ItemModProjectile* )Component::GetComponent( ( uintptr_t )reinterpret_cast< HeldEntity* >( baseProjectile )->GetOwnerItemDefinition( ), _( "ItemModProjectile, Assembly-CSharp" ) );

	if ( !Memory::IsValidCheck( ModProjectile ) )
	{
		return CallOriginalSafeCached<void>( Hooks::OnViewmodelEventhk.get_original( ), _This, str );
	}

	Projectile* projectile = ModProjectile->projectile( );
	if ( !Memory::IsValidCheck( projectile ) )
	{
		return CallOriginalSafeCached<void>( Hooks::OnViewmodelEventhk.get_original( ), _This, str );
	}

	const auto& spread = ModProjectile->get_projectileSpread( );
	const auto& old_spread = ModProjectile->get_projectileVelocitySpread( );

	const auto& bullet_speed = ModProjectile->get_projectileVelocity( );

	float new_spread = bullet_speed + old_spread;
	new_spread *= Settings::Combat::IncreaseVelocity ? Settings::Combat::projectilespeed.value : 1.f;

	ModProjectile->set_projectileVelocitySpread( 0.f );
	ModProjectile->set_projectileSpread( 0.f );
	ModProjectile->set_projectileVelocity( new_spread );

	CallOriginalSafeCached<void>( Hooks::OnViewmodelEventhk.get_original( ), _This, str );

	ModProjectile->set_projectileVelocitySpread( old_spread );
	ModProjectile->set_projectileSpread( spread );
	ModProjectile->set_projectileVelocity( bullet_speed );

#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
}