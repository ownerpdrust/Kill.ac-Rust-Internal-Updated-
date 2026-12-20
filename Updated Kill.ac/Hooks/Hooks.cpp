#include "pch.h"

auto PointerHooks::InitialiseHook( void* ourFunction, const char* nameSpace, const char* klass, const char* method, int argCount ) -> bool
{
	if ( pointerSwapEntry = il2cpp::FindMethod_2( klass, method, nameSpace ) )
	{
		originalPointer = Memory::read<uintptr_t>( pointerSwapEntry );
		//funcName = il2cpp::methods::method_get_name(originalPointer);
		//printf("\n funcName - %s", funcName);
		ourPointer = reinterpret_cast< void* >( ourFunction );

		Memory::write<uintptr_t>( pointerSwapEntry, reinterpret_cast< uintptr_t >( ourPointer ) );
		//*reinterpret_cast<uintptr_t*>(pointerSwapEntry) = reinterpret_cast<uintptr_t>(ourPointer);

		hookType = HookType::PointerSwap;

		return true;
	}
	else
	{
		return false;
	}
}

auto PointerHooks::get_original( ) -> uintptr_t
{
	return originalPointer;
}

auto PointerHooks::Unhook( ) -> void
{
	if ( !this->IsHooked( ) ) return;

	switch ( this->hookType )
	{
	case HookType::PointerSwap:
		Memory::write<void*>( this->pointerSwapEntry, ( void* )this->originalPointer );
		break;
	}

	this->hookType = HookType::None;
}

auto VMTHooks::Unhook( ) -> void
{
	if ( !this->IsHooked( ) ) return;

	switch ( this->hookType )
	{
	case HookType::VirtualFunction:
		Memory::write<unsigned __int64>( this->virtualFunctionEntry, ( unsigned __int64 )this->m_original );
		break;
		//case HookType::CustomHook:
		//{
		//	auto address = memory::address_t(this->CustomHookEntry);
		//	*(uint64_t*)(address.cast<uint64_t>() + 0x8) = (uint64_t)this->OriginalPointer;

		//	// Reset hookType or perform any additional cleanup if necessary
		//	break;
		//}
	}

	this->hookType = HookType::None;
}

auto VMTHooks::VirtualFunctionHookMultiple( const char* className, const std::vector<std::string>& functionsToHook, void* ourFunction, const char* classNamespace, int args ) -> bool
{
	if ( IsHooked( ) ) return true;

	for ( const auto& functionNameToHook : functionsToHook )
	{
		if ( auto method = il2cpp::FindMethod_2( className, functionNameToHook.c_str( ), classNamespace, args ) )
		{
			if ( auto methodPointer = Memory::read<uintptr_t>( method ) )
			{
				if ( auto table = il2cpp::FindClass( className, classNamespace ) )
				{
					if ( methodPointer != reinterpret_cast< uintptr_t >( ourFunction ) )
					{
						for ( virtualFunctionEntry = table; virtualFunctionEntry <= table + 0x1500; virtualFunctionEntry += 0x1 )
						{
							auto virtualFunction = Memory::read<uintptr_t>( virtualFunctionEntry );
							if ( uintptr_t addr = virtualFunction )
							{
								if ( addr == methodPointer )
								{
									Memory::write<uintptr_t>( virtualFunctionEntry, reinterpret_cast< uintptr_t >( ourFunction ) );

									m_original = addr;
									ourPointer = reinterpret_cast< void* >( ourFunction );

									hookType = HookType::VirtualFunction;
									break;
								}
							}
						}
					}
				}
			}
		}
	}
	return true;
}
template <typename FuncType>
auto CustomHooks::InitialiseHook( uintptr_t offset , FuncType ourFunction , const char* icall ) -> bool
{
    if ( IsHooked( ) ) return true;

    // the slot is only filled after the game first calls it, so ask Unity for the function
    m_original = detail::resolve_icall( icall );
    if ( !m_original )
        return false;

    Memory::write<uintptr_t>( offset , ( uintptr_t )reinterpret_cast< void* >( ourFunction ) );

    hookType = HookType::QWord_Swap;

    return false;
}


auto CustomHooks::get_original( ) -> uintptr_t
{
	return m_original;
}

auto VMTHooks::InitialiseHook( void* ourFunction, const char* nameSpace, const char* klass, const char* methodName, int argCount ) -> bool
{
	if ( IsHooked( ) ) return true;

	if ( auto method = il2cpp::FindMethod_2( klass, methodName, nameSpace, argCount ) )
	{
		if ( auto methodPointer = Memory::read<uintptr_t>( method ) )
		{
			if ( auto table = il2cpp::FindClass( klass, nameSpace ) )
			{
				if ( methodPointer != reinterpret_cast< uintptr_t >( ourFunction ) )
				{
					for ( virtualFunctionEntry = table; virtualFunctionEntry <= table + 0x1500; virtualFunctionEntry += 0x1 )
					{
						auto virtualFunction = Memory::read<uintptr_t>( virtualFunctionEntry );
						if ( uintptr_t addr = virtualFunction )
						{
							if ( addr == methodPointer )
							{
								Memory::write<uintptr_t>( virtualFunctionEntry, reinterpret_cast< uintptr_t >( ourFunction ) );

								m_original = addr;
								ourPointer = reinterpret_cast< void* >( ourFunction );

								hookType = HookType::VirtualFunction;

								return true;
							}
						}
					}
				}
			}
		}
	}

	return false;
}


auto  VMTHooks::InitialiseHookVTable( void* ourFunction, const char* nameSpace, const char* klass, uintptr_t index, int argCount ) -> bool
{
	if ( IsHooked( ) ) return true;

	if ( auto table = il2cpp::FindClass( klass, nameSpace ) )
	{
		if ( auto method = il2cpp::il2cpp_method_1( table, Memory::read<uintptr_t>( table + index ) ) )
		{
			if ( auto methodPointer = Memory::read<uintptr_t>( method ) )
			{
				if ( methodPointer != reinterpret_cast< uintptr_t >( ourFunction ) )
				{
					for ( virtualFunctionEntry = table; virtualFunctionEntry <= table + 0x1500; virtualFunctionEntry += 0x1 )
					{
						auto virtualFunction = Memory::read<uintptr_t>( virtualFunctionEntry );
						if ( uintptr_t addr = virtualFunction )
						{
							if ( addr == methodPointer )
							{
								Memory::write<uintptr_t>( virtualFunctionEntry, reinterpret_cast< uintptr_t >( ourFunction ) );

								m_original = addr;
								ourPointer = reinterpret_cast< void* >( ourFunction );

								hookType = HookType::VirtualFunction;
								break;
							}
						}
					}
				}
			}
		}
	}
}

auto VMTHooks::InitialiseHookDelta( void* ourFunction, const char* nameSpace, const char* klass, uintptr_t index, int argCount ) -> bool
{
	if ( IsHooked( ) ) return true;




	if ( auto table = il2cpp::FindClass( klass, nameSpace ) )
	{
		/*Log("\n table - 0x%X", table);
		if (auto method = il2cpp::il2cpp_method_1(table, Memory::read<uintptr_t>(table + index)))
		{
			Log("\m method - 0x%X", method);
			if (auto methodPointer = Memory::read<uintptr_t>(method))
			{
				Log("\m method - 0x%X", method);

				if (methodPointer != reinterpret_cast<uintptr_t>(ourFunction))
				{
					for (virtualFunctionEntry = table; virtualFunctionEntry <= table + 0x1500; virtualFunctionEntry += 0x1)
					{
						auto virtualFunction = Memory::read<uintptr_t>(virtualFunctionEntry);
						if (uintptr_t addr = virtualFunction)
						{
							if (addr == methodPointer)
							{
								Memory::write<uintptr_t>(virtualFunctionEntry, reinterpret_cast<uintptr_t>(ourFunction));

								m_original = addr;
								ourPointer = reinterpret_cast<void*>(ourFunction);

								hookType = HookType::VirtualFunction;
								break;
							}
						}
					}
				}
			}
		}*/
		for ( int i = 0; i < 0x1000; i += 8 )
		{
			uint64_t potential_fn = Memory::read<uint64_t>( table + i );
			if ( auto method = il2cpp::il2cpp_method_1( table, potential_fn ) )
			{
				int params = detail::method_get_param_count( method );

				if ( params != 2 )
					continue;

				if ( auto methodPointer = Memory::read<uintptr_t>( method ) )
				{
					//uintptr_t virtualFunction = Memory::read<uintptr_t>(table + i);
					auto virtualFunction = Memory::read<uintptr_t>( table + i );

					if ( virtualFunction != reinterpret_cast< uintptr_t >( ourFunction ) )
					{
						auto test = detail::method_get_param( method, 1 );

						auto test3 = detail::class_from_type( test );

						if ( test3 != il2cpp::FindClass( klass, nameSpace ) )
							continue;

						auto name = detail::class_get_name( ( uintptr_t )test3 );
						//Log("\n found method %s", name);

						char methodName[ 255 ] = { 0 };
						if ( Memory::IsValidCheck( ( void* )name ) )
							safe_memcpy( methodName, name, std::min( strlen( name ) + 1, sizeof( methodName ) ) );


						//Log("\n found method %s", methodName);
						if ( HASH_RUNTIME( methodName ) != HASH_RUNTIME( klass ) )
							continue;

						// Backup original
						m_original = methodPointer;

						if ( Memory::IsValidCheck( ( void* )virtualFunction ) )
						{
							// virtualFunction is the current function pointer inside the vtable
							// -> we need to overwrite the slot it points to
							Memory::write<uintptr_t>( ( uintptr_t )&virtualFunction, reinterpret_cast< uintptr_t >( ourFunction ) );

							hookType = HookType::VirtualFunction;
						}
						// Hook
						//Memory::write<uintptr_t>(virtualFunction, reinterpret_cast<uintptr_t>(ourFunction));

						//virtualFunction = reinterpret_cast<uintptr_t>(ourFunction);

						//break;
					}
				}
			}
		}
	}


	/*if (auto method = il2cpp::FindMethod_2(klass, methodName, nameSpace, argCount))
	{
		if (auto methodPointer = Memory::read<uintptr_t>(method))
		{
			if (auto table = il2cpp::FindClass(klass, nameSpace))
			{
				if (methodPointer != reinterpret_cast<uintptr_t>(ourFunction))
				{
					for (virtualFunctionEntry = table; virtualFunctionEntry <= table + 0x1500; virtualFunctionEntry += 0x1)
					{
						auto virtualFunction = Memory::read<uintptr_t>(virtualFunctionEntry);
						if (uintptr_t addr = virtualFunction)
						{
							if (addr == methodPointer)
							{
								Memory::write<uintptr_t>(virtualFunctionEntry, reinterpret_cast<uintptr_t>(ourFunction));

								m_original = addr;
								ourPointer = reinterpret_cast<void*>(ourFunction);

								hookType = HookType::VirtualFunction;

								return true;
							}
						}
					}
				}
			}
		}
	}*/

	return false;
}
bool VMTHooks::InitialiseHookRVA( void* ourFunction , const char* nameSpace , const char* klass , uintptr_t rva )
{
    if ( IsHooked( ) ) return true;

    const auto table = il2cpp::FindClass( klass , nameSpace );
    if ( !table )
        return false;

    const uintptr_t methodPointer = m_game_assembly + rva;
    for ( virtualFunctionEntry = table; virtualFunctionEntry <= table + 0xA000; virtualFunctionEntry += 0x8 )
    {
        if ( Memory::read<uintptr_t>( virtualFunctionEntry ) == methodPointer )
        {
            Memory::write<uintptr_t>( virtualFunctionEntry , reinterpret_cast< uintptr_t >( ourFunction ) );
            m_original = methodPointer;
            ourPointer = ourFunction;
            hookType = HookType::VirtualFunction;
            return true;
        }
    }

    MethodNotFound( nameSpace, klass, std::to_string( rva ).c_str( ), "hook slot" );
    return false;
}

bool VMTHooks::InitialiseHookSlot( void* ourFunction , const char* nameSpace , const char* klass , uintptr_t slot , uintptr_t rva )
{
    if ( IsHooked( ) ) return true;

    const auto table = il2cpp::FindClass( klass , nameSpace );
    const uintptr_t methodPointer = m_game_assembly + rva;
    if ( !table || Memory::read<uintptr_t>( table + slot ) != methodPointer )
    {
        MethodNotFound( nameSpace, klass, std::to_string( slot ).c_str( ), "hook slot" );
        return false;
    }

    virtualFunctionEntry = table + slot;
    Memory::write<uintptr_t>( virtualFunctionEntry , reinterpret_cast< uintptr_t >( ourFunction ) );
    m_original = methodPointer;
    ourPointer = ourFunction;
    hookType = HookType::VirtualFunction;
    return true;
}

auto VMTHooks::InitialiseHookDelta2( void* ourFunction, const char* nameSpace, const char* klass, int argCount ) -> bool
{
	if ( IsHooked( ) ) return true;




	if ( auto table = il2cpp::FindClass( klass, nameSpace ) )
	{
		if ( auto method = il2cpp::il2cpp_method_1( table, Memory::read<uintptr_t>( table + 0x418 ) ) )
		{
			if ( auto methodPointer = Memory::read<uintptr_t>( method ) )
			{
				if ( methodPointer != reinterpret_cast< uintptr_t >( ourFunction ) )
				{
					for ( virtualFunctionEntry = table; virtualFunctionEntry <= table + 0x1500; virtualFunctionEntry += 0x1 )
					{
						auto virtualFunction = Memory::read<uintptr_t>( virtualFunctionEntry );
						if ( uintptr_t addr = virtualFunction )
						{
							if ( addr == methodPointer )
							{
								virtualFunction = reinterpret_cast< uintptr_t >( ourFunction );

								m_original = addr;
								ourPointer = reinterpret_cast< void* >( ourFunction );

								hookType = HookType::VirtualFunction;
								break;
							}
						}
					}
				}
			}
		}
	}

	return false;
}

auto VMTHooks::InitialiseHookCustom( void* ourFunction, const char* nameSpace, const char* klass, const char* methodName, int argCount ) -> bool
{
	if ( IsHooked( ) ) return true;

	if ( auto method = il2cpp::FindMethod_2( klass, methodName, nameSpace, argCount ) )
	{
		if ( auto methodPointer = Memory::read<uintptr_t>( method ) )
		{
			if ( auto table = il2cpp::FindClass( klass, nameSpace ) )
			{
				if ( methodPointer != reinterpret_cast< uintptr_t >( ourFunction ) )
				{
					for ( virtualFunctionEntry = table; virtualFunctionEntry <= table + 0x1500; virtualFunctionEntry += 0x1 )
					{
						auto virtualFunction = Memory::read<uintptr_t>( virtualFunctionEntry );
						if ( uintptr_t addr = virtualFunction )
						{
							if ( addr == methodPointer )
							{
								Memory::write<uintptr_t>( virtualFunctionEntry, reinterpret_cast< uintptr_t >( ourFunction ) );

								m_original = addr;
								ourPointer = reinterpret_cast< void* >( ourFunction );

								hookType = HookType::VirtualFunction;

								return true;
							}
						}
					}
				}
			}
		}
	}

	return false;
}


auto VMTHooks::get_original( ) -> uintptr_t
{
	return m_original;
}

auto Hooks::Start( ) -> void
{
	caller_addr = m_game_assembly + Offsets::UtilShit::caller_addr;

	Hooks::ClientLateUpdatehk.InitialiseHook( &Hooks::ClientLateUpdate, _( "" ), _( "Client" ), _( "LateUpdate" ) );
	Hooks::ClientInputhk.InitialiseHookRVA( &Hooks::ClientInput, _( "" ), _( "PlayerWalkMovement" ), Offsets::Field::PlayerWalkMovement_ClientInput );
	Hooks::LateUpdatehk.InitialiseHook( &Hooks::LateUpdate, _( "" ), _( "PerformanceText" ), _( "LateUpdate" ) );
	Hooks::CursorManagerUpdatehk.InitialiseHook( &Hooks::CursorManagerUpdate, _( "" ), _( "CursorManager" ), _( "Update" ) );
	Hooks::ProjectileUpdatehk.InitialiseHook( &Hooks::ProjectileUpdate, _( "" ), _( "Projectile" ), _( "Update" ) );
	Hooks::TryToMovehk.InitialiseHookRVA( &Hooks::TryToMove, _( "" ), _( "ItemIcon" ), Offsets::Field::ItemIcon_TryToMove );
	Hooks::OnViewmodelEventhk.InitialiseHookRVA( &Hooks::OnViewmodelEvent, _( "" ), _( "BaseMelee" ), Offsets::Field::BaseMelee_OnViewmodelEvent );
	Hooks::BaseProjectile__LaunchProjectilehk.InitialiseHookRVA( &Hooks::BaseProjectile__LaunchProjectile, _( "" ), _( "BaseProjectile" ), Offsets::Field::BaseProjectile_LaunchProjectile );
	Hooks::ProjectileShootStreamhk.InitialiseHookRVA( &Hooks::ProjectileShootStream, _( "" ), PROJECTILESHOOT_CLASSNAME, Offsets::Field::ProjectileShoot_WriteToStream );
	Hooks::PlayerProjectileAttack__WriteToStreamhk.InitialiseHookRVA( &Hooks::PlayerProjectileAttack__WriteToStream, _( "" ), PROJECTILEATTACK_CLASSNAME, Offsets::Field::PlayerProjectileAttack_WriteToStream );
	Hooks::SetPositionAndRotationhk.InitialiseHook( m_game_assembly + Offsets::Field::Icall_Transform_SetPositionAndRotation , &Hooks::SetPositionAndRotation , _( "UnityEngine.Transform::SetPositionAndRotation_Injected" ) );
	Hooks::GetTimeScalehk.InitialiseHook( m_game_assembly + Offsets::Field::Icall_Time_get_timeScale, &Hooks::GetTimeScale, _( "UnityEngine.Time::get_timeScale" ) );
	Hooks::MoveObjectToScenehk.InitialiseHook( m_game_assembly + Offsets::HookStuff::MoveGameObjectToSceneQWORD , &Hooks::MoveObjectToScene , _( "UnityEngine.SceneManagement.SceneManager::MoveGameObjectToScene_Injected" ) );
	Hooks::Internal_RaycastNonAlloc_Injectedhk.InitialiseHook( m_game_assembly + Offsets::HookStuff::Internal_RaycastNonAllocQWORD , &Hooks::Internal_RaycastNonAlloc_Injected , _( "UnityEngine.PhysicsScene::Internal_RaycastNonAlloc_Injected" ) );
	Hooks::PlayerTickWriteToStreamDeltahk.InitialiseHook( &Hooks::PlayerTickWriteToStreamDelta, _( "" ), PLAYERTICK_CLASSNAME, WRITE_TO_STREAM_DELTA );
	Hooks::TodSkyLateUpdatehk.InitialiseHook( &Hooks::TodSkyLateUpdate, _( "" ), _( "TOD_Sky" ), _( "LateUpdate" ) );
	Hooks::BaseMelee__ProcessAttackhk.InitialiseHookRVA( &Hooks::BaseMelee__ProcessAttack, _( "" ), _( "BaseMelee" ), Offsets::Field::BaseMelee_ProcessAttack );
	Hooks::IsConnectedhk.InitialiseHookSlot( &Hooks::IsConnected, _( "" ), FACEPUNCH_RAKNET_CLIENT, Offsets::Field::RaknetClient_IsConnectedSlot, Offsets::Field::RaknetClient_IsConnected );
}