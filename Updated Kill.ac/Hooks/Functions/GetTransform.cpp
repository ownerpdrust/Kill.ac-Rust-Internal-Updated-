#include "pch.h"

#define CALLED_BY(func,off) (reinterpret_cast<std::uint64_t>(_ReturnAddress()) > func && reinterpret_cast<std::uint64_t>(_ReturnAddress()) < func + off)

int NewProjectileID( BasePlayer* instance )
{
	//0x1302770
	using FunctionPointer = int( * )( BasePlayer* );
	static auto functionPointer = reinterpret_cast< FunctionPointer >( m_game_assembly + Offsets::BasePlayer::NewProjectileID );
	static auto func_info = detail::g_uwd_caller->generate( functionPointer );

	return detail::g_uwd_caller->call<int>( &func_info, instance );
}

int NewProjID( BasePlayer* player )
{
	if ( !Memory::IsValidCheck( player ) )
		return 0;

	int current = player->get_maxProjectileID( );

	// write back incremented value for the next call
	player->set_maxProjectileID( current );

	return current; // or return current if you want the exact sequence
}

void ProcessRaidEffectee( bool opt, EffectType type, const Vector3& worldPos ) {
	if ( !opt )
		return;

	ProcessedEffect key{ worldPos, type };

	if ( processedEffects.find( key ) != processedEffects.end( ) )
		return;

	processedEffects.insert( key );

	for ( auto& raid : Cache::raids ) {
		if ( raid.position.Distance( worldPos ) < static_cast< float >( Settings::Raid::GroupByDistance ) ) {
			raid.AddNewEffect( type, worldPos, Time::GetRealtimeSinceStartup( ) );
			return;
		}
	}

	Cache::raids.emplace_back( type, worldPos, Time::GetRealtimeSinceStartup( ) );
}

int Hooks::Internal_RaycastNonAlloc_Injected( void* physics_scene, Ray* ray, void* raycastHits, float maxDistance, int layerMask, int ineratcion )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif

	if ( Settings::Combat::Pierce && Core::IsConnected && Memory::IsValidCheck( Core::LocalPlayer ) && Memory::IsValidCheck( Core::Target.TargetPlayer ) )
	{
		auto heldWeapon = Core::LocalPlayer->GetHeldEntity( );
		if ( Memory::IsValidCheck( heldWeapon ) )
		{
			int num15 = 1075904512;
			num15 |= 8388608;
			num15 |= 134217728;
			num15 |= 16384;
			layerMask &= num15;
		}

	}

	static auto addr = ( reinterpret_cast< void( * )( void*, uintptr_t* ) >( detail::resolve_icall( _( "UnityEngine.PhysicsScene::Internal_RaycastNonAlloc_Injected" ) ) ) );
	//if (!Memory::IsValidCheck(addr))
		//return {};
	static auto func_info = detail::g_uwd_caller->generate( addr );

	auto ret = detail::g_uwd_caller->call<int>( &func_info, physics_scene, ray, raycastHits, maxDistance, layerMask, ineratcion );

#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
	return ret;
}

void Hooks::MoveObjectToScene(uintptr_t _This, uintptr_t scene)
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake();
	TidMap_Enter(&GTidMap, CurrentThreadId);
#endif

	// _This is the native GameObject: take its transform, which carries the same name
	static const auto getTransform = reinterpret_cast<uintptr_t(*)(uintptr_t)>(
		detail::resolve_icall(_("UnityEngine.GameObject::get_transform_Injected")));

	if (Settings::Raid::Enabled && Core::IsConnected && _This && getTransform)
	{
		const uintptr_t raw = getTransform(_This);
		const uintptr_t methodInfo = Memory::read<uintptr_t>(m_game_assembly + Offsets::Field::MethodInfo_Unmarshal_Transform); // UnmarshalUnityObject<Transform>
		const auto unmarshal = reinterpret_cast<uintptr_t(*)(uintptr_t, uintptr_t)>(m_game_assembly + Offsets::Field::UnmarshalUnityObject);
		Transform* transform = raw && methodInfo ? reinterpret_cast<Transform*>(unmarshal(raw, methodInfo)) : nullptr;
		// names are blank in this build: a pooled object carries its prefab ID instead,
		// and StringPool turns that back into the prefab path
		const uintptr_t object = Memory::IsValidCheck(transform)
			? reinterpret_cast<uintptr_t>(reinterpret_cast<Component*>(transform)->GetGameObject()) : 0;
		const uintptr_t poolable = object
			? reinterpret_cast<uintptr_t>(GameObject::GetGameObjectComponent2(object, _("Poolable"), _(""))) : 0;
		// Poolable's live prefab ID is an encrypted value at +0x28 (dumper_decrypts, this build)
		const uint32_t stored = poolable ? Memory::read<uint32_t>(poolable + Offsets::Field::Poolable_prefabID) : 0;
		const uint32_t prefabId = stored ? ((((stored << 13) | (stored >> 19)) + 0x4C77D73F) ^ 0x26786642) : 0;

		const auto poolGet = reinterpret_cast<UnityString*(*)(uint32_t, void*)>(m_game_assembly + Offsets::Field::StringPool_Get); // StringPool.Get(uint): the dump lists another method here
		UnityString* name = prefabId ? poolGet(prefabId, nullptr) : nullptr;

		if (Memory::IsValidCheck(name))
		{
			EffectType type = EffectType::Invalid;
			switch (il2cpp_khash(name->read_string().c_str()))
			{
			case prefabIDs::effects::c4Explosion:                 type = EffectType::C4; break;
			case prefabIDs::effects::RifleBulletExplosion:        type = EffectType::ExplosiveAmmo; break;
			case prefabIDs::effects::Satchel_Explosion:           type = EffectType::Satchel; break;
			case prefabIDs::effects::rocketIncendiaryExplosion:   type = EffectType::RocketIncen; break;
			case prefabIDs::effects::rocketExplosion:             type = EffectType::Rocket; break;
			case prefabIDs::effects::molotovExplosion:            type = EffectType::Molotov; break;
			case prefabIDs::effects::highVelocityRocketExplosion: type = EffectType::HighVelocityRocket; break;
			case prefabIDs::effects::mlrsExplostion:              type = EffectType::MLRS; break;
			}

			if (type != EffectType::Invalid)
				ProcessRaidEffectee(true, type, transform->GetPosition());
		}
	}

	CallOriginalSafeCached<uintptr_t>(Hooks::MoveObjectToScenehk.get_original(), _This, scene);

#ifndef DEBUG
	TidMap_Leave(&GTidMap, CurrentThreadId);
#endif
}

// Unity 6: GameManager places every new bullet through this, so it is where we catch them. From Novacaine
void Hooks::SetPositionAndRotation(uintptr_t _This, const void* position, const void* rotation)
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake();
	TidMap_Enter(&GTidMap, CurrentThreadId);
#endif

	CallOriginalSafeCached<uintptr_t>(Hooks::SetPositionAndRotationhk.get_original(), _This, position, rotation);

	static const auto getGameObject = reinterpret_cast<uintptr_t(*)(uintptr_t)>(
		detail::resolve_icall(_("UnityEngine.Component::get_gameObject_Injected")));

	if (Core::IsConnected && Memory::IsValidCheck(Core::LocalPlayer) && _This && getGameObject)
	{
		const uintptr_t raw = getGameObject(_This);
		const uintptr_t methodInfo = Memory::read<uintptr_t>(m_game_assembly + Offsets::Field::MethodInfo_Unmarshal_GameObject); // UnmarshalUnityObject<GameObject>
		const auto unmarshal = reinterpret_cast<uintptr_t(*)(uintptr_t, uintptr_t)>(m_game_assembly + Offsets::Field::UnmarshalUnityObject);
		const uintptr_t object = raw && methodInfo ? unmarshal(raw, methodInfo) : 0;
		Projectile* projectile = object
			? reinterpret_cast<Projectile*>(GameObject::GetGameObjectComponent2(object, _("Projectile"), _("")))
			: nullptr;

		if (Memory::IsValidCheck(projectile))
		{
			// its owner and id are filled in after this; consumers check the owner
			bool IsShotgun = false;
			auto LocalWeapon = Core::LocalPlayer->GetHeldEntity();
			if (Memory::IsValidCheck(LocalWeapon))
			{
				auto def = LocalWeapon->GetOwnerItemDefinition();
				if (Memory::IsValidCheck(def))
				{
					const int itemid = def->itemid();
					IsShotgun = (itemid == -880412831) || (itemid == -765183617)
						|| (itemid == 678698219) || (itemid == 795371088)
						|| (itemid == -41440462) || (itemid == -1367281941)
						|| (itemid == -75944661);
				}
			}

			if (IsShotgun)
			{
				static int pellet = 0;
				g_projectiles[++pellet] = projectile;
			}
			else
			{
				Core::CachedProjectile = projectile;
			}
		}
	}

#ifndef DEBUG
	TidMap_Leave(&GTidMap, CurrentThreadId);
#endif
}

// From Novacaine: a new bullet's Launch() takes its first step scaled by timeScale. Answer 0.01 while
// it has not moved, so bullet teleport gets it at the muzzle instead of a step downrange
float Hooks::GetTimeScale()
{
	Projectile* projectile = Core::CachedProjectile;
	if ( Settings::Combat::BulletTeleport && Core::Target.IsValid( ) && Memory::IsValidCheck( Core::LocalPlayer ) && Memory::IsValidCheck( projectile )
		&& projectile->isAuthoritative( ) && Object( ).IsNativeObjectAlive( projectile )
		&& projectile->isAlive( ) && projectile->get_traveledTime( ) < 0.0001f )
	{
		return 0.01f;
	}

	return reinterpret_cast<float( * )( )>( Hooks::GetTimeScalehk.get_original( ) )( );
}
