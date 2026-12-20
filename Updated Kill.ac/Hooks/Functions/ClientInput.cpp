#include "pch.h"

inline void TestOffsetAA( std::string name, uint64_t ptr, std::vector<uintptr_t> offset )
{
	for ( auto realvec : offset )
	{
		auto value = *( uintptr_t* )( ( uintptr_t )ptr + realvec );
		if ( !Memory::IsValidCheck( value ) )
			continue;


		Log( _( "\n found %s offset at 0x%X" ), name.c_str( ), realvec );
		break;
	}
}

//void BlockCommands()
//{
//	static uintptr_t IndexClass = 0; if (!IndexClass) { IndexClass = Memory::read<uintptr_t>(m_game_assembly + Offsets::ConsoleSystem::ConsoleSystem_C); }
//
//	if (Memory::IsValidCheck(IndexClass))
//	{
//		if (auto IndexClass_StaticFields = Memory::read<uintptr_t>(IndexClass + 0xB8))
//		{
//			//TestOffsetAA("weird array", IndexClass_StaticFields, { 0x18,0x20,0x38,0x48,0x60,0x68,0x80,0x98,0xB0 });
//
//			//TestOffsetAA("comand instance", IndexClass_StaticFields, { 0x58,0x68,0x88,0x98,0xB0,0xC8 });
//			auto all = Memory::read<Array<uintptr_t>*>(IndexClass_StaticFields + Offsets::ConsoleSystem::All);
//			if (!Memory::IsValidCheck(all))
//				return;
//
//			uint32_t size = all->GetSize();
//
//			for (int i = 0; i < size; i++)
//			{
//				if (uintptr_t command = all->Get(i))
//				{
//					//auto enc_command_name1 = 
//					// pret_cast<string_t**>(command + 0x18)
//
//					if (auto enc_command_name = Memory::read<UnityString*>(command + Offsets::ConsoleSystem::FullName))
//					{
//						wchar_t buffer[256] = { 0 };
//						safe_memcpy(buffer, enc_command_name->m_buffer, std::min(static_cast<size_t>(wcslen(enc_command_name->m_buffer) + 1) * sizeof(wchar_t), sizeof(buffer)));
//
//						//Log("\n %ls", buffer);
//						const uint64_t namehash = HASH_RUNTIME(buffer);
//
//						if (HASH_EQUAL2(namehash, HASH_CTIME("debug.noclip"))
//							|| HASH_EQUAL2(namehash, HASH_CTIME("client.camspeed"))
//							|| HASH_EQUAL2(namehash, HASH_CTIME("debug.debugcamera"))
//							|| HASH_EQUAL2(namehash, HASH_CTIME("client.camlerp"))
//							|| HASH_EQUAL2(namehash, HASH_CTIME("client.camlookspeed"))
//							|| HASH_EQUAL2(namehash, HASH_CTIME("client.camzoomspeed"))
//							|| HASH_EQUAL2(namehash, HASH_CTIME("client.camzoomlerp"))
//							|| HASH_EQUAL2(namehash, HASH_CTIME("global.admintime")))
//						{
//							Memory::write<bool>(command + Offsets::ConsoleSystem::AllowRunFromServer, false);
//						}
//					}
//				}
//			}
//		}
//	}
//}

void AutoMed( )
{
	auto inventory = Core::LocalPlayer->GetInventory( );
	if ( !Memory::IsValidCheck( inventory ) )
		return;

	auto belt = Memory::read<uintptr_t>( inventory + Offsets::PlayerInventory::ContainerBelt );
	if ( !Memory::IsValidCheck( belt ) )
		return;

	uintptr_t itemList2 = Memory::read<uintptr_t>( belt + Offsets::ItemContainer::ItemList );
	if ( !Memory::IsValidCheck( itemList2 ) )
		return;

	auto itemList = UnityList( itemList2 );
	float lastRefillTime = 0.f;
	if ( lastRefillTime + 1.f < Time::GetFixedTime( ) )
	{
		for ( int i = 0; i < itemList.GetCount( ); i++ )
		{
			auto item = itemList.Get( i );
			if ( !Memory::IsValidCheck( item ) )
				continue;

			ItemDefinition* def = Memory::read<ItemDefinition*>( ( uintptr_t )item + Offsets::Item::definition );

			if ( !Memory::IsValidCheck( def ) )
				continue;

			auto monoStr = def->GetDisplayName( );
			wchar_t buffer[ 256 ] = { 0 };
			safe_memcpy( buffer, monoStr->m_buffer, std::min( static_cast< size_t >( wcslen( monoStr->m_buffer ) + 1 ) * sizeof( wchar_t ), sizeof( buffer ) ) );

			auto str = to_ansi( buffer );

			if ( strcmp( str, _( "Large Medkit" ) ) == 0 )
			{
				auto uid = Memory::read<uint64_t>( ( uintptr_t )item + Offsets::Item::UID );

				LocalPlayer::ItemCommand( uid, _( "use" ) );
			}

		}
		lastRefillTime = Time::GetFixedTime( );
	}

}

void test( )
{
	if ( !Settings::Local::AutoRefillJackHammer )
		return;

	if ( !Settings::Local::AutoRefillJackHammerKey.value.Active( ) )
		return;

	auto inventory = Core::LocalPlayer->GetInventory( );
	if ( !Memory::IsValidCheck( inventory ) )
		return;

	auto belt = Memory::read<uintptr_t>( inventory + Offsets::PlayerInventory::ContainerBelt );
	if ( !Memory::IsValidCheck( belt ) )
		return;

	uintptr_t itemList2 = Memory::read<uintptr_t>( belt + Offsets::ItemContainer::ItemList );
	if ( !Memory::IsValidCheck( itemList2 ) )
		return;

	auto itemList = UnityList( itemList2 );
	float lastRefillTime = 0.f;
	if ( lastRefillTime + 1.f < Time::GetFixedTime( ) )
	{
		for ( int i = 0; i < itemList.GetCount( ); i++ )
		{
			auto item = itemList.Get( i );
			if ( !Memory::IsValidCheck( item ) )
				continue;

			ItemDefinition* def = Memory::read<ItemDefinition*>( ( uintptr_t )item + Offsets::Item::definition );

			if ( !Memory::IsValidCheck( def ) )
				continue;

			auto monoStr = def->GetDisplayName( );
			wchar_t buffer[ 256 ] = { 0 };
			safe_memcpy( buffer, monoStr->m_buffer, std::min( static_cast< size_t >( wcslen( monoStr->m_buffer ) + 1 ) * sizeof( wchar_t ), sizeof( buffer ) ) );

			auto str = to_ansi( buffer );

			if ( HASH_RUNTIME( str ) == HASH_CTIME( "Jackhammer" ) )
			{
				auto uid = Memory::read<uint64_t>( ( uintptr_t )item + Offsets::Item::UID );

				LocalPlayer::ItemCommand( uid, _( "refill" ) );
			}

		}
		lastRefillTime = Time::GetFixedTime( );
	}
}

#include <cstdint>
#include "Memory.h"

static void GroundAngleNew( uint64_t pointer, float Value )
{
	Memory::write<float>( pointer + Offsets::Field::PlayerWalkMovement_groundAngleNew, Value ); // stored plain
}

static void GroundTime( uint64_t pointer, float Value )
{
	uint32_t v = Memory::read<uint32_t>( reinterpret_cast<uintptr_t>( &Value ) );
	v = (v << 2) | (v >> 30); v += 0xA3771ABC; v = (v << 11) | (v >> 21);
	Memory::write<uint64_t>( pointer + Offsets::Field::PlayerWalkMovement_groundTime, v );
}

static void LandTime( uint64_t pointer, float Value )
{
	uint32_t v = Memory::read<uint32_t>( reinterpret_cast<uintptr_t>( &Value ) );
	v = (v << 26) | (v >> 6); v += 0xDB96D006; v = (v << 8) | (v >> 24); v ^= 0xE8ACD2FC;
	Memory::write<uint64_t>( pointer + Offsets::Field::PlayerWalkMovement_landTime, v );
}

static void JumpTime( uint64_t pointer, float Value )
{
	uint32_t v = Memory::read<uint32_t>( reinterpret_cast<uintptr_t>( &Value ) );
	v = (v << 19) | (v >> 13); v += 0xDA2BD76B; v = (v << 16) | (v >> 16); v += 0x0682DA90;
	Memory::write<uint64_t>( pointer + Offsets::Field::PlayerWalkMovement_jumpTime, v );
}

bool DoNoclip = false;

static void GenerateSmallAngles( )
{
	if ( Core::CachedAngles.empty( ) )
	{
		struct GridParams {
			float Xpoints;
			float Ypoints;
			float scale;
		};

		GridParams grids[ ] = {
			{7.7143f, 5.5714f, 1.5f},
			{7.7143f, 5.5714f, 1.8f},
			{7.7143f, 5.5714f, 2.0f},
			{10.f, 17.f, 2.4f},
			{10.f, 17.f, 2.6f},
			{10.f, 17.f, 2.8f},
			{10.f, 17.f, 3.0f},

			{12.f, 18.f, 3.2f},
			{12.f, 20.f, 3.4f},
			{14.f, 22.f, 3.6f},
			{14.f, 24.f, 3.8f}
		};

		for ( const auto& grid : grids ) {
			float const Bofa = 1. / ( grid.Xpoints - 1 );
			float const bofa11 = 1. / ( grid.Ypoints - 1 );

			for ( int bofa1 = 0; bofa1 < grid.Xpoints; ++bofa1 ) {
				for ( int booogalooga = 0; booogalooga < grid.Ypoints; ++booogalooga ) {
					float y = std::sinf( -( PI / 2 ) + PI * bofa1 * Bofa ) * grid.scale;
					float x = std::cosf( 2 * PI * booogalooga * bofa11 ) * std::sinf( PI * bofa1 * Bofa ) * grid.scale;
					float z = std::sinf( 2 * PI * booogalooga * bofa11 ) * std::sinf( PI * bofa1 * Bofa ) * grid.scale;

					if ( y > 0 )
						Core::CachedAngles.push_back( Vector3{ x, y, z } );
				}
			}
		}
	}
}
static void GenerateLargeAngles( )
{
	if ( Core::CachedAngles2.empty( ) )
	{
		struct GridParams {
			float Xpoints;
			float Ypoints;
			float scale;
		};

		// Scales now go up to 34
		GridParams grids[ ] = {
			{7.7143f, 5.5714f, 5.f},
			{7.7143f, 5.5714f, 8.f},
			{10.f, 17.f, 10.f},
			{10.f, 17.f, 15.f},
			{12.f, 18.f, 20.f},
			{12.f, 20.f, 25.f},
			{14.f, 22.f, 30.f},
			{14.f, 24.f, 34.f} // max distance
		};

		for ( const auto& grid : grids ) {
			float const Bofa = 1. / ( grid.Xpoints - 1 );
			float const bofa11 = 1. / ( grid.Ypoints - 1 );

			for ( int bofa1 = 0; bofa1 < grid.Xpoints; ++bofa1 ) {
				for ( int booogalooga = 0; booogalooga < grid.Ypoints; ++booogalooga ) {
					float y = std::sinf( -( PI / 2 ) + PI * bofa1 * Bofa ) * grid.scale;
					float x = std::cosf( 2 * PI * booogalooga * bofa11 ) * std::sinf( PI * bofa1 * Bofa ) * grid.scale;
					float z = std::sinf( 2 * PI * booogalooga * bofa11 ) * std::sinf( PI * bofa1 * Bofa ) * grid.scale;

					if ( y > 0 )
						Core::CachedAngles2.push_back( Vector3{ x, y, z } );
				}
			}
		}
	}
}

// as Novacaine: the FOV setting is stored encrypted (the dumper's fov_Encrypt)
static void SetFOV( uint64_t pointer, float Value )
{
	uint32_t v{};
	safe_memcpy( &v, &Value, sizeof( v ) );
	v += 0x7C6C85CC;
	v ^= 0xD8904807;
	v = ( v << 8 ) | ( v >> 24 );
	v += 0x5508397F;
	Memory::write<uint32_t>( pointer + Offsets::Graphics::_fov, v );
}

void CheckWaterShit( )
{
	if ( !Core::IsConnected || !Memory::IsValidCheck( Core::LocalPlayer ) )
		return;

	BaseProjectile* held = reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) );

	if ( !Memory::IsValidCheck( held ) )
		return;

	auto hash = HASH_RUNTIME( held->GetClassName_( ) );

	Magazine* Mag = held->primaryMagazine( );

	if ( !Memory::IsValidCheck( Mag ) )
		return;

	ItemModProjectile* Mod = Mag->GetItemModProjectile( );

	if ( !Memory::IsValidCheck( Mod ) )
		return;

	Projectile* projectile = Mod->projectile( );

	if ( !Memory::IsValidCheck( projectile ) )
		return;

	float modifier = held->get_projectileVelocityScale( );

	float velocity = Mod->get_projectileVelocity( );
	float spread = Mod->get_projectileVelocitySpread( );

	float bulletSpeed = ( velocity + spread ) * modifier * 1.f;

	Vector3 EyePosition = Core::LocalPlayer->GetEyes( )->GetPosition( );
	float partialTime = 0.f;
	Vector3 Niggashit = Core::LocalPlayer->GetEyes( )->BodyForward( ) * bulletSpeed;
	Vector3 EndPosition = GamePhysics::SimulateProjectile( EyePosition, Niggashit, partialTime, 8.f, Vector3{ 0,-9.81f,0 } *projectile->get_gravityModifier( ), projectile->get_drag( ), ( int )Layers::ProjectileLineOfSightCheck );

	Core::EndPos = EndPosition;
}

void Hooks::ClientInput( PlayerWalkMovement* _This, void* Input, ModelState* modelState )
{
	Core::LocalPlayer = LocalPlayer::GetLocalPlayer( );
	Core::MainCamera = Camera::GetMain( );
	if ( Memory::IsValidCheck( Core::MainCamera ) )
	{
		auto cameratrans = Core::MainCamera->GetTransform( );
		Core::cameraPosition = cameratrans->GetPosition( );
		auto cameraForward = cameratrans->get_forward( );
		Core::cameraYaw = -atan2f( -cameraForward.x, cameraForward.z );
	}
	Core::LocalTeamID = Core::LocalPlayer->get_currentTeam( );
	Core::Target = Combat::FindAimbotTarget( Core::LocalPlayer->GetEyes( )->GetPosition( ) );
	Core::TargetPatrol = Combat::FindAimbotTargetPatrol( Core::LocalPlayer->GetEyes( )->GetPosition( ) );
	Core::HotbarTarget = Combat::FindHotbarTarget( Core::LocalPlayer->GetEyes( )->GetPosition( ), 300 );

	CallOriginalSafeCached<void>( Hooks::ClientInputhk.get_original( ), _This, Input, modelState );

	Core::IsConnected = true;
	DebugCamera::DebugCam( );
	Combat::SimulateMovement( );
	Cache::Init( );
	test( );
	GenerateSmallAngles( );
	GenerateLargeAngles( );

	if ( Settings::Local::AdminFlags )
		modelState->SetFlag( ModelStateFlag::Flying, false );

	if ( Settings::Local::AdminFlags )
	{
		int currentFlags = Core::LocalPlayer->get_playerFlags( );
		currentFlags |= PlayerFlags::IsAdmin;
		Core::LocalPlayer->set_playerFlags( currentFlags );
	}


	if ( Settings::Local::InteractiveDebug && Settings::Local::InteractiveDebugKey.value.Active( ) )
	{
		modelState->SetFlag( ModelStateFlag::Mounted, true );
		modelState->SetFlag( ModelStateFlag::OnGroundd, true );
	}

	if ( Settings::Weapon::AlwaysShoot ) {
		modelState->SetFlag( ModelStateFlag::OnGroundd, true );
		Memory::write<float>( ( uintptr_t )_This + Offsets::Field::PlayerWalkMovement_grounded, 1.f ); // 0x54 is ducking on this build
	}

	// fov and zoom work on their own; the game's value goes back when both are off
	static bool fovApplied = false;
	static uint32_t gameFov = 0;
	const bool zooming = Settings::Local::Zoom && Settings::Local::ZoomKey.value.Active( );
	if ( zooming || Settings::Local::Fov || fovApplied )
	{
		auto graphics = Memory::read<uintptr_t>( m_game_assembly + Offsets::Graphics::graphics_c );
		auto static_ = Memory::IsValidCheck( graphics ) ? Memory::read<uintptr_t>( graphics + 0xb8 ) : 0;
		if ( Memory::IsValidCheck( static_ ) )
		{
			if ( zooming || Settings::Local::Fov )
			{
				if ( !fovApplied )
				{
					gameFov = Memory::read<uint32_t>( static_ + Offsets::Graphics::_fov );
					fovApplied = true;
				}
				SetFOV( static_, zooming ? std::max( 10.f, 90.f - Settings::Local::ZoomPercent ) : Settings::Local::FovAmount );
			}
			else
			{
				Memory::write<uint32_t>( static_ + Offsets::Graphics::_fov, gameFov );
				fovApplied = false;
			}
		}
	}

	if ( Settings::Movement::SilentWalk && Settings::Movement::SilentWalkKey.value.Active( ) )
	{
		modelState->SetFlag( ModelStateFlag::OnLadder, true );
	}

	if ( Settings::Local::AdminFlags && Settings::Local::FlyHack )
	{
		if ( Settings::Local::FlyHackKey.value.Active( ) && !DoNoclip )
			DoNoclip = true;
		else if ( !Settings::Local::FlyHackKey.value.Active( ) && DoNoclip )
			DoNoclip = false;

		// BaseMovement.adminCheat is stored encrypted (the dumper's adminCheat_Encrypt)
		uint32_t cheat = DoNoclip ? 1u : 0u;
		cheat = ( cheat << 5 ) | ( cheat >> 27 ); cheat += 0x5AF7470;
		cheat = ( cheat << 9 ) | ( cheat >> 23 ); cheat += 0x3439F78;
		Memory::write<uint32_t>( ( uintptr_t )_This + 0x20, cheat );
	}
	else
		DoNoclip = false;

	if ( Settings::Local::NoFall )
	{
		if ( Memory::read<float>( ( uintptr_t )_This + Offsets::Field::PlayerWalkMovement_maxVelocity ) < -10.f )
			Memory::write<float>( ( uintptr_t )_This + Offsets::Field::PlayerWalkMovement_maxVelocity, -10.f );
	}


	if ( DebugCamera::isDebugCameraEnabled && Settings::Local::DebugCamCrouch )
	{
		auto mov = Core::LocalPlayer->get_movement( );
		if ( Memory::IsValidCheck( mov ) )
		{
			Memory::write<float>( ( uintptr_t )mov + Offsets::Field::PlayerWalkMovement_ducking, 1.f );
		}

		modelState->SetFlag( ModelStateFlag::Ducked, true );
	}


	if ( Settings::Movement::InfiniteJump )
	{
		LandTime( ( uintptr_t )_This, 0 );
		JumpTime( ( uintptr_t )_This, 0 );
		GroundTime( ( uintptr_t )_This, 100000 );
	}

	if ( Settings::Movement::SpiderMan )
	{
		GroundAngleNew( ( uintptr_t )_This, 0.f );
	}

	if ( Settings::Movement::OmniSprint )
	{
		//bool flying = Memory::read<bool>((uintptr_t)_This + 0x204);
		if ( !DoNoclip )
		{
			Vector3 vel = Memory::read<Vector3>( _This + Offsets::Field::PlayerWalkMovement_TargetMovement );
			modelState->SetFlag( ModelStateFlag::Sprinting, true );

			float max_speed = Core::LocalPlayer->GetPlayerSpeedMaximum( false );
			if ( vel.length( ) > 0.f ) {
				Vector3 target_vel = Vector3( vel.x / vel.length( ) * max_speed, vel.y, vel.z / vel.length( ) * max_speed );

				Memory::write<Vector3>( ( uintptr_t )_This + Offsets::Field::PlayerWalkMovement_TargetMovement, target_vel );
			}
		}
	}

	if ( Settings::Local::WalkOnWater )
	{
		Vector3 vector = Core::LocalPlayer->GetTransform( )->GetPosition( );

		auto enviroment = CEnvironmentManager( ).Get( vector );

		auto IsUnderGround = ( enviroment & EnvironmentType::Underground );

		if ( !IsUnderGround )
		{
			IgnoreLayerCollision( 12, 4, !Settings::Local::WalkOnWater );
		}
		else
		{
			IgnoreLayerCollision( 12, 4, true );
		}
	}

	IgnoreLayerCollision( 12, 11, Settings::Local::NoPlayerCollisions );


	static float send_time = Time::GetRealtimeSinceStartup( );
	float current_time = Time::GetRealtimeSinceStartup( );

	if ( current_time - send_time > 0.3f )
	{
		for ( const auto& playerCache : Cache::players ) {
			const auto& playerEntity = playerCache.entity;

			if ( !Memory::IsValidCheck( playerEntity ) )
				continue;

			if ( Settings::Chams::ChamsEnabled )
			{
				DrawChams( ).DrawPlayers( playerEntity );
			}
		}

		send_time = current_time;
	}

	static float send_time2 = Time::GetRealtimeSinceStartup( );
	float current_time2 = Time::GetRealtimeSinceStartup( );

	if ( current_time2 - send_time2 > 0.3f )
	{
		DrawChams( ).DrawHandChams( );
		send_time2 = current_time2;
	}

	if ( Settings::Movement::Speedhack && Settings::Movement::SpeedhackKey.value.Active( ) )
	{
		if ( Memory::IsValidCheck( _This ) && Memory::IsValidCheck( modelState ) && !DoNoclip )
		{
			Vector3 vel = Memory::read<Vector3>( _This + Offsets::Field::PlayerWalkMovement_TargetMovement );
			if ( vel.IsValid( ) )
			{
				modelState->SetFlag( ModelStateFlag::Sprinting, true );
				Vector3 target_vel = Vector3( vel.x / vel.length( ) * ( Settings::Movement::timescaleScale.value * 2.f ), vel.y, vel.z / vel.length( ) * ( Settings::Movement::timescaleScale.value * 2.f ) );
				if ( target_vel.IsValid( ) )
				{
					Memory::write<Vector3>( ( uintptr_t )_This + Offsets::Field::PlayerWalkMovement_TargetMovement, target_vel );
				}
			}

		}

	}

	ProjectileHandler::LaunchProjectileRecreation( );
	ProjectileHandler::LaunchProjectileRecreationShotguns( );


#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
}