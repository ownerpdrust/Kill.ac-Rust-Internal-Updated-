#include "pch.h"


uintptr_t GUIDToObject( UnityString* guid )
{
	//E8 ?? ?? ?? ?? 48 83 7B 10 00 0F 85 2C 01 00 00 48 8B 4E 10
	//E8 ?? ?? ?? ?? 48 8B 4D 20 4C 8B F0 48 8B 91 C0 00 00 00 48 8B 5A 10
	//Up	p	BaseEntityRef$$_3798f604c4e0c8bbcd4538cc347cf0852f479f20+EF	call    GameManifest$$_93afde3728ab963593b4a4445f334fa6ba0eee78
	//return {};

	using LocalP = uintptr_t( * )( UnityString* );
	static LocalP localPlayerFunc = reinterpret_cast< LocalP >( m_game_assembly + Offsets::GameManifest::GUIDToObject );
	if ( !Memory::IsValidCheck( localPlayerFunc ) )
		return {};

	static auto func_info = detail::g_uwd_caller->generate( localPlayerFunc );

	return detail::g_uwd_caller->call<uintptr_t>( &func_info, guid );

	//auto getheight = reinterpret_cast<uintptr_t(*)(UnityString*)>(Core::GameAssembly + 0x3DF76A0);
	//return safe.call<uintptr_t>(getheight, guid);
	// ILCall(uintptr_t(*)(UnityString*), "GameManifest", "GUIDToObject", "", guid);
}
Sprite* PlayerItem::GetIconSprite( )
{
	ILCallOffset( Sprite*, Sprite * ( * )( PlayerItem* ), Offsets::Item::GetIconSprite, this );
}


uintptr_t BaseProjectile::aimconeCurve( )
{
	static uintptr_t var = 0x402402;

	if ( var == 0x402402 )
	{
		var = Offsets::Field::BaseProjectile_aimconeCurve;
	}

	return MemcpyRef<uintptr_t>{reinterpret_cast< UINT_PTR >( this ) + var};
}

uintptr_t BaseProjectile::test( )
{
	if ( !Memory::IsValidCheck( this ) )
		return 0;
	////public readonly List<BaseEntity> %
	//static uintptr_t var = 0x402402;

	//if (var == 0x402402)
	//{
	//	var = il2cpp::offset(_("BaseNetworkable"), _("%4dcb86c23eaef8faafd3ddaa357be50aee469b66"));
	//}

	return MemcpyRef<uintptr_t>{reinterpret_cast< UINT_PTR >( this ) + Offsets::BaseNetworkable::children};
}

float BaseProjectile::GetAttachmentBulletVelocity( )
{
	float Offset = 0.f;

	float Scalar = 0.f;

	int attachment_count = 0;

	if ( !Memory::IsValidCheck( this ) )
		return Offset;

	uint64_t TargetChildren = this->test( ); //  basenetworkable public readonly List<BaseEntity> 10/2

	if ( !Memory::IsValidCheck( ( void* )TargetChildren ) )
		return Offset;

	//Log("\n TargetChildren - %p", TargetChildren);

	int ChildrenSize = Memory::read<int>( TargetChildren + 0x18 );
	//Log("\n ChildrenSize - %d", ChildrenSize);

	if ( ChildrenSize <= 0 )
		return Offset;

	for ( int x = 0; x < ChildrenSize; x++ )
	{
		uint64_t deref = Memory::read<uint64_t>( TargetChildren + 0x10 );

		if ( !Memory::IsValidCheck( ( void* )deref ) )
			continue;

		BasePlayer* Children = Memory::read<BasePlayer*>( deref + 0x20 + ( x * 0x8 ) );

		if ( !Memory::IsValidCheck( ( void* )Children ) )
			continue;

		const char* nameofclass = Children->GetClassName_( );

		const uint64_t hNameOfClass = HASH_RUNTIME( nameofclass );
		if ( hNameOfClass == HASH_RUNTIME( _( "ProjectileWeaponMod" ) ) )
		{
			//Log("\n Attachment - %s", nameofclass);	
			bool IsMuzzleBoost = Memory::read<bool>( ( uint64_t )Children + Offsets::Field::ProjectileWeaponMod_isMuzzleBoost ); // ok

			bool IsMuzzleBrake = Memory::read<bool>( ( uint64_t )Children + Offsets::Field::ProjectileWeaponMod_isMuzzleBrake ); // ok

			bool IsSilencer = Memory::read<bool>( ( uint64_t )Children + Offsets::Field::ProjectileWeaponMod_isSilencer ); // ok

			float CurrentScalar = Memory::read<float>( ( uint64_t )Children + Offsets::Field::ProjectileWeaponMod_velocityScalar );

			if ( IsMuzzleBrake || IsMuzzleBoost )
			{
				Scalar += Memory::read<float>( ( uint64_t )Children + 0X1D4 ) + 0.1;  //public ProjectileWeaponMod.Modifier projectileVelocity; + scalar
				Offset += Memory::read<float>( ( uint64_t )Children + 0X1D8 );  //public ProjectileWeaponMod.Modifier projectileVelocity; + scalar
				attachment_count++;
			}
			else if ( IsSilencer || CurrentScalar == 1.300000f )
			{
				Scalar += Memory::read<float>( ( uint64_t )Children + 0X1D4 );
				Offset += Memory::read<float>( ( uint64_t )Children + 0X1D8 );
				attachment_count++;
			}
		}
	}

	float CurrentReturn = attachment_count ? Scalar / attachment_count : 1.0f;

	if ( CurrentReturn == 1.15f ) //muzzle boost/break + new attachment
		return CurrentReturn + 0.15f;

	if ( CurrentReturn == 1.025f ) // silencer + new attachments
		return CurrentReturn - 0.05f;

	if ( CurrentReturn == 1.f ) // XDDD
		return 0.f;

	return CurrentReturn;
}

RecoilProperties* RecoilProperties::newRecoilOverride( )
{
	if ( !Memory::IsValidCheck( this ) )
		return {};
	static uintptr_t var = 0x402402;

	if ( var == 0x402402 )
	{
		var = Offsets::Field::RecoilProperties_newRecoilOverride;
	}

	return MemcpyRef<RecoilProperties*>{reinterpret_cast< UINT_PTR >( this ) + var};
}

//RecoilProperties* BaseProjectile::GetRecoil()
//{
//	using LocalP = RecoilProperties * (*)(void*);
//	LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::BaseProjectile::GetRecoil);
//	if (!Memory::IsValidCheck(localPlayerFunc))
//		return nullptr;
//
//	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
//
//	return detail::g_uwd_caller->call<RecoilProperties*>(&func_info, this);
//}

bool BaseProjectile::HasReloadCooldown( )
{
	if (!Memory::IsValidCheck(this))
		return 0;

	using LocalP = int(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::BaseProjectile::HasReloadCooldown);
	if (!Memory::IsValidCheck(localPlayerFunc))
		return 0;


	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, this);
	unsigned char result = (unsigned char)(aaaaa & 0xFF);

	return result;

}

void BaseProjectile::LaunchProjectile( )
{
	if ( !Memory::IsValidCheck( this ) )
		return;

	using LocalP = void ( * )( void* );
	static LocalP localPlayerFunc = reinterpret_cast< LocalP >( m_game_assembly + Offsets::Field::BaseProjectile_LaunchProjectile );
	if ( !Memory::IsValidCheck( localPlayerFunc ) )
		return;

	static auto func_info = detail::g_uwd_caller->generate( localPlayerFunc );

	return detail::g_uwd_caller->call<void>( &func_info, this );
}

void BaseProjectile::DidAttackClientside( )
{
	//E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 83 B9 E0 00 00 00 00 75 05 E8 ?? ?? ?? ?? 33 C9 E8 ?? ?? ?? ?? 48 85 C0 0F 84 F3 00 00 00"
	// "48 8B 8B F8 02 00 00 48 85 C9 74 7B"
	//FF 90 ?? ?? ?? ?? 48 8B 07 48 8B CF 48 8B 90 D0 38 00 00 FF 90 ?? ?? ?? ?? 80 BF 56 03 00 00 00 74 0C C6 87 57 03 00 00 01
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>((m_game_assembly + Offsets::Field::BaseProjectile_DidAttackClientside));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	return detail::g_uwd_caller->call<void>(&func_info, this);
}

void BaseProjectile::ShotFired( )
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void (*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>((m_game_assembly + Offsets::Field::BaseProjectile_ShotFired));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this);
}

void BaseProjectile::SetAmmoCount( int count )
{
	if (!Memory::IsValidCheck(this))
		return;

	// no method by this name: as Vlone, write the magazine's contents and refresh the display
	const uintptr_t magazine = Memory::read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + Offsets::Field::BaseProjectile_primaryMagazine); // BaseProjectile.primaryMagazine
	if (!Memory::IsValidCheck((void*)magazine))
		return;
	Memory::write<int>(magazine + Offsets::Field::Magazine_contents, count); // Magazine.contents

	const auto updateAmmoDisplay = reinterpret_cast<void(*)(void*, void*)>(m_game_assembly + Offsets::Field::BaseProjectile_UpdateAmmoDisplay);
	updateAmmoDisplay(this, nullptr);
}

void BaseProjectile::UpdateAmmoDisplay( )
{
	//E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 83 B9 E0 00 00 00 00 75 05 E8 ?? ?? ?? ?? 33 C9 E8 ?? ?? ?? ?? 48 85 C0 0F 84 F3 00 00 00"
	// "48 8B 8B F8 02 00 00 48 85 C9 74 7B"
	//FF 90 ?? ?? ?? ?? 48 8B 07 48 8B CF 48 8B 90 D0 38 00 00 FF 90 ?? ?? ?? ?? 80 BF 56 03 00 00 00 74 0C C6 87 57 03 00 00 01
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::Field::BaseProjectile_UpdateAmmoDisplay); // sub_182FDECF0 and sub_182FDBA30 // sig i us  8B 49 1C 48 C7 44 24 40 00 00 00 00
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	return detail::g_uwd_caller->call<void>(&func_info, this);
}

float BaseProjectile::reloadTime( )
{
	static uintptr_t var = 0x402402;

	if ( var == 0x402402 )
	{
		var = Offsets::Field::BaseProjectile_reloadTime;
	}

	return MemcpyRef<float>{reinterpret_cast< UINT_PTR >( this ) + var};
	//ILField(float, ("BaseProjectile"), ("reloadTime"), (""));
}

bool BaseMelee::canThrowAsProjectile( )
{//public readonly List<BaseEntity> %
	static uintptr_t var = 0x402402;

	if ( var == 0x402402 )
	{
		var = Offsets::Field::BaseMelee_canThrowAsProjectile;
	}

	return MemcpyRef<bool>{reinterpret_cast< UINT_PTR >( this ) + var};
	//ILField(bool, ("BaseMelee"), ("canThrowAsProjectile"), (""));
}

void BaseMelee::ProcessAttack( HitTest* hit )
{
	if (!Memory::IsValidCheck(this))
		return;
	//%34cf3e10dfeb66dcbaaad014d36720fbb901cc05


	using Fn = void(*)(void*, void*);
	ILCallOffset(void, Fn, Offsets::Field::BaseMelee_ProcessAttack, this, hit);

	//using LocalP = void(*)(void*, void*);
	//LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BaseMelee"), PROCESSATTACK_FUNCTIONNAME, _(""))));
	//if (!Memory::IsValidCheck(localPlayerFunc))
	//	return;

	//static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	//return detail::g_uwd_caller->call<void>(&func_info, this, hit);
}

void BaseMelee::MeleeAttack( BaseEntity* owner, BaseEntity* target, Vector3 eyePos, Transform* hitTranform, Vector3 hitPos, bool player,
	bool needsRPC )
{
	if ( !Memory::IsValidCheck( target ) )
		return;

	if ( !reinterpret_cast< AttackEntity* >( this )->IsFullyDeployed( ) )
	{
		//printf("\n 1");
		return;
	}

	if ( reinterpret_cast< AttackEntity* >( this )->HasAttackCooldown( ) ) {
		//printf("\n 2");
		return;
	}

	if ( !GamePhysics::PLOS( eyePos, hitPos, 1218519041 ) )
		return;

	HitTest* hitTest = HitTest::New( );


	if ( hitTest == nullptr )
	{
		//printf("\n 3");
		return;
	}

	auto transform = hitTranform;

	Ray ray( eyePos, ( hitPos - eyePos ).normalized( ) );

	auto Trans = Core::LocalPlayer->GetBoneTransform( BoneList::head );
	Vector3 LocalInversedPosition = Trans->InverseTransformPoint( Trans->GetPosition( ) );

	auto hit = transform->InverseTransformPoint( hitPos );
	auto hitNormal = transform->InverseTransformDirection( hitPos.UnityNormalize( ) );

	hitTest->set_hitEntity( ( BasePlayer* )target );
	hitTest->set_didHit( true );
	hitTest->set_maxDistance( 8.f ); // this->maxDistance;
	hitTest->set_hitTransform( hitTranform );
	hitTest->set_attackRay( ray );
	hitTest->set_hitNormal( Vector3( ) );
	hitTest->set_hitPoint( LocalInversedPosition ); // hit;
	hitTest->set_damageProperties( ( DamageProperties* )this->get_damageProperties( ) );

	ProcessAttack( hitTest );
	reinterpret_cast< AttackEntity* >( this )->StartAttackCooldown( reinterpret_cast< AttackEntity* >( this )->GetRepeatDelay( ) );
}

void BaseMelee::DoThrow( )
{

	using LocalP = void( * )( void* );
	static LocalP localPlayerFunc = reinterpret_cast< LocalP >( m_game_assembly + Offsets::BaseMelee::DoThrow );
	if ( !Memory::IsValidCheck( localPlayerFunc ) )
		return;

	static auto func_info = detail::g_uwd_caller->generate( localPlayerFunc );

	return detail::g_uwd_caller->call<void>( &func_info, this );
}

void BaseProjectile::DoAttack( )
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void (*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>((m_game_assembly + Offsets::Field::BaseProjectile_DoAttack));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this);
	//ILCall(void, "BaseProjectile", "DoAttack", "", 0, this);
}

bool Magazine::CanReload( )
{
	return this->get_contents( ) < this->get_capacity( );
}

ItemDefinition* Magazine::ammoType( )
{
	if ( !Memory::IsValidCheck( this ) )
		return 0;

	static uintptr_t var = 0x402402;

	if ( var == 0x402402 )
	{
		var = Offsets::Field::BaseProjectile_Magazine_ammoType;
	}

	return MemcpyRef<ItemDefinition*>{reinterpret_cast< UINT_PTR >( this ) + var};
	//ILField(ItemDefinition*, ("BaseProjectile/Magazine"), ("ammoType"), (""));
}

Magazine* BaseProjectile::primaryMagazine( )
{
	if ( !Memory::IsValidCheck( this ) )
		return {};

	static uintptr_t var = 0x402402;

	if ( var == 0x402402 )
	{
		var = Offsets::Field::BaseProjectile_primaryMagazine;
	}

	return MemcpyRef<Magazine*>{reinterpret_cast< UINT_PTR >( this ) + var};

	//	ILField(Magazine*, ("BaseProjectile"), ("primaryMagazine"), (""));
}
void BowWeapon::TryBowReload( )
{

	using LocalP = void( * )( void* );
	static LocalP localPlayerFunc = reinterpret_cast< LocalP >( m_game_assembly + Offsets::BowWeapon::TryReload );
	if ( !Memory::IsValidCheck( localPlayerFunc ) )
		return;

	static auto func_info = detail::g_uwd_caller->generate( localPlayerFunc );

	return detail::g_uwd_caller->call<void>( &func_info, this );
}

float BaseProjectile::GetAimCone( )
{
	if (!Memory::IsValidCheck(this))
		return 0.f;
	//return 0.f;
	//baseprojectile.launchprojectile
	using LocalP = float(*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>((m_game_assembly + Offsets::Field::BaseProjectile_GetAimCone));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return 0.f;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<float>(&func_info, this);
}
enum SendMethod // TypeDefIndex: 19082
{
	Reliable = 0,
	ReliableUnordered = 1,
	Unreliable = 2,
};

void BaseProjectile::ShootMultiple( )
{
	if ( !Core::IsConnected )
		return;

	if ( !Settings::Combat::DoubleTap || !Settings::Combat::DoubleTapKey.value.Active( ) )
		return;

	auto mag = this->primaryMagazine( );
	if ( !Memory::IsValidCheck( mag ) )
		return;

	auto magazine_contents = mag->get_contents( );

	if ( !magazine_contents || magazine_contents - 5 < 0 )
		return;

	ItemModProjectile* modProjectile = Combat::GetModProjectile( );
	if ( !Memory::IsValidCheck( modProjectile ) )
		return;

	Projectile* proj = modProjectile->projectile( );
	if ( !Memory::IsValidCheck( proj ) )
		return;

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

	if ( Settings::Combat::InstantHit && Settings::Combat::DesyncKey.value.Active( ) && !withinInstantHitRange )
		return;

	for ( int i = 0; i < 5; i++ )
	{
		this->SendSignalBroadcast( BaseEntitySignal::Attack, _( "" ) );
		int contents = this->primaryMagazine( )->get_contents( );
		contents--;
		this->primaryMagazine( )->set_contents( contents );
		this->LaunchProjectile( );
		// this->UpdateAmmoDisplay( );
		this->ShotFired( );
		this->DidAttackClientside( );
		break;
	}
	//this->LaunchProjectile();
}

void BaseProjectile::Shoot( )
{
	if ( !Memory::IsValidCheck( this ) )
		return;
	//if (!Input::GetKey(KeyCode::f))
	//	return;
	const auto is_melee = HASH_RUNTIME( this->GetClassName_( ) ) == HASH_RUNTIME( _( "BaseMelee" ) );
	const auto is_bow = ( HASH_RUNTIME( this->GetClassName_( ) ) == HASH_RUNTIME( _( "BowWeapon" ) ) );
	const auto is_flintstrike = ( HASH_RUNTIME( this->GetClassName_( ) ) == HASH_RUNTIME( _( "FlintStrikeWeapon" ) ) );
	const auto is_launcher = ( HASH_RUNTIME( this->GetClassName_( ) ) == HASH_RUNTIME( _( "BaseLauncher" ) ) );

	if ( is_launcher )
		return;

	//if (!this->IsFullyDeployed())
	//	return;

	if ( this->HasAttackCooldown( ) )
		return;

	if ( is_melee )
	{
		if ( !reinterpret_cast< BaseMelee* >( this )->canThrowAsProjectile( ) )
			return;

		if ( !this->IsFullyDeployed( ) )
			return;

		//Memory::write<bool>((uintptr_t)this + 0x32A, true);



		//using LocalP2 = void(*)(void*);
		//static LocalP2 localPlayerFunc2 = reinterpret_cast<LocalP2>(m_game_assembly + 0x34334E0);
		////if (!Memory::IsValidCheck(localPlayerFunc2))
		////	return;

		//static auto func_info2 = detail::g_uwd_caller->generate(localPlayerFunc2);

		//detail::g_uwd_caller->call<void>(&func_info2, this);


		reinterpret_cast< BaseMelee* >( this )->DoThrow( );
		this->StartAttackCooldown( this->GetRepeatDelay( ) );
		return;
	}

	const auto primaryMagazine = this->primaryMagazine( );
	if ( !Memory::IsValidCheck( primaryMagazine ) )
		return;

	const auto magazine_contents = primaryMagazine->get_contents( );
	if ( magazine_contents <= 0 )
		return;


	//this->DoAttack();
	if ( is_flintstrike ) {
		reinterpret_cast< FlintStrikeWeapon* >( this )->set_isStriking( true );
	}


	if ( !this->IsFullyDeployed( ) )
		return;

	if ( !Memory::IsValidCheck( this->primaryMagazine( ) ) )
		return;

	ItemModProjectile* modProjectile = Combat::GetModProjectile( );
	if ( !Memory::IsValidCheck( modProjectile ) )
		return;

	Projectile* proj = modProjectile->projectile( );
	if ( !Memory::IsValidCheck( proj ) )
		return;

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

	if ( Settings::Combat::Desync && Settings::Combat::DesyncKey.value.Active( ) && Settings::Combat::InstantHit && !withinInstantHitRange )
		return;

	if ( is_bow )
		reinterpret_cast< BowWeapon* >( this )->set_attackReady( true );

	this->LaunchProjectile( );
	if ( is_bow )
	{
		this->StartAttackCooldown( 1.84f );
	}
	// other weapons: DidAttackClientside below starts the game's own cooldown. A second one here
	// added up and halved the fire rate (Novacaine)

	int new_contents = magazine_contents - 1;
	this->SetAmmoCount( new_contents );
	//primaryMagazine->set_contents(new_contents);
	//this->UpdateAmmoDisplay( );
	this->ShotFired( );
	this->DidAttackClientside( );

	if ( is_bow ) {
		reinterpret_cast< BowWeapon* >( this )->TryBowReload( );
	}

	//this->DoAttack();
}

ItemModProjectile* Magazine::GetItemModProjectile( )
{
	if ( !Memory::IsValidCheck( this ) )
		return {};

	auto AmmoDefinition = this->ammoType( );

	if ( !AmmoDefinition )
	{
		//Could not get ammo type
		return 0;
	}

	return reinterpret_cast< ItemModProjectile* >( Component::GetComponent( ( uintptr_t )AmmoDefinition, _( "ItemModProjectile, Assembly-CSharp" ) ) );
}

float randomRange( float a2, float a3 )
{
	using LocalP = float( * )( float, float );
	static LocalP localPlayerFunc = reinterpret_cast< LocalP >( Memory::read<uintptr_t>( il2cpp::FindMethod_2( _( "Random" ), _( "Range" ), _( "UnityEngine" ) ) ) );
	if ( !Memory::IsValidCheck( localPlayerFunc ) )
		return 0.f;

	static auto func_info = detail::g_uwd_caller->generate( localPlayerFunc );
	return detail::g_uwd_caller->call<float>( &func_info, a2, a3 );
}

float ItemModProjectile::GetIndexedSpreadScalar( int shotIndex, int maxShots )
{
	if ( !Memory::IsValidCheck( this ) )
		return 1.f;

	float range = ( shotIndex != -1 ) ? static_cast< float >( shotIndex ) / static_cast< float >( maxShots ) : randomRange( 0.0f, 1.0f );

	uint64_t spreadScalarPtr = Memory::read<uint64_t>( this + Offsets::Field::ItemModProjectile_spreadScalar ); //public AnimationCurve spreadScalar;

	if ( !Memory::IsValidCheck( reinterpret_cast< void* >( spreadScalarPtr ) ) )
		return 1.f;

	using LocalP = float( * )( uint64_t, float );
	static LocalP localPlayerFunc = reinterpret_cast< LocalP >( Memory::read<uintptr_t>( il2cpp::FindMethod_2( _( "AnimationCurve" ), _( "Evaluate" ), _( "UnityEngine" ) ) ) );
	if ( !Memory::IsValidCheck( localPlayerFunc ) )
		return 0.f;

	static auto func_info = detail::g_uwd_caller->generate( localPlayerFunc );
	return detail::g_uwd_caller->call<float>( &func_info, spreadScalarPtr, range );
}

float ItemModProjectile::GetSpreadScalar( )
{
	if ( !Memory::IsValidCheck( this ) )
		return 1.f;

	bool useCurve = Memory::read<bool>( this + Offsets::Field::ItemModProjectile_useCurve );

	if ( useCurve )
	{
		uint64_t spreadScalarPtr = Memory::read<uint64_t>( this + Offsets::Field::ItemModProjectile_spreadScalar ); //public AnimationCurve spreadScalar;

		if ( !Memory::IsValidCheck( reinterpret_cast< void* >( spreadScalarPtr ) ) )
			return 1.f;

		using LocalP = float( * )( uint64_t, float );
		static LocalP localPlayerFunc = reinterpret_cast< LocalP >( Memory::read<uintptr_t>( il2cpp::FindMethod_2( _( "AnimationCurve" ), _( "Evaluate" ), _( "UnityEngine" ) ) ) );
		if ( !Memory::IsValidCheck( localPlayerFunc ) )
			return 0.f;

		static auto func_info = detail::g_uwd_caller->generate( localPlayerFunc );
		return detail::g_uwd_caller->call<float>( &func_info, spreadScalarPtr, randomRange( 0.0f, 1.0f ) );
	}
	return 1.f;
}

uintptr_t ItemModProjectile::ServerProjectile( )
{
	if ( !Memory::IsValidCheck( this ) )
		return {};

	auto projectileObject = this->get_projectileObject( );

	if ( !projectileObject ) return 0;

	UnityString* guid = Memory::read<UnityString*>( projectileObject + 0x10 );//ResourceRef -> public string guid;

	if ( !guid ) return 0;

	auto classObject = GUIDToObject( guid );

	if ( !classObject ) return 0;

	return reinterpret_cast< uintptr_t >( GameObject::GetGameObjectComponent2( classObject, _( "ServerProjectile" ), _( "" ) ) );

	//return reinterpret_cast<uintptr_t>(GameObject::GetGameObjectComponent(classObject, _("ServerProjectile, Assembly-CSharp")));
}


Projectile* ItemModProjectile::projectile( )
{
	if ( !Memory::IsValidCheck( this ) )
		return {};

	auto projectileObject = this->get_projectileObject( );

	if ( !projectileObject ) return 0;

	UnityString* guid = Memory::read<UnityString*>( projectileObject + 0x10 );//ResourceRef -> public string guid;

	if ( !guid ) return 0;

	auto classObject = GUIDToObject( guid );

	if ( !classObject ) return 0;

	return reinterpret_cast< Projectile* >( GameObject::GetGameObjectComponent2( classObject, _( "Projectile" ), _( "" ) ) );
}

bool BaseProjectile::IsFiring( )
{
	return this->HasAttackCooldown( ) || Core::StartReload;
}
void BaseProjectile::SilentReload( )
{
	// one reload at a time: StartReload, wait, then exactly one Reload (or one insert
	// per round). The server refuses a Reload that has no StartReload in front of it.
	static BaseProjectile* weapon = nullptr;
	static float retryAt = 0.f;
	static int insertsSent = 0;
	static int insertsNeeded = 0;

	auto stop = []()
	{
		Core::reloadStarted = false;
		Core::isReloading = false;
		Core::is_reloading = false;
	};

	if (!Core::IsConnected || !Memory::IsValidCheck(this) || !Memory::IsValidCheck(Core::LocalPlayer))
		return;

	Magazine* magazine = this->primaryMagazine();
	if (weapon != this)
	{
		// switching weapons drops the reload on the server too
		weapon = this;
		stop();
	}
	if (!Settings::Combat::SilentReload || !Memory::IsValidCheck(magazine) || magazine->ammoType() == 0 || !this->IsFullyDeployed())
	{
		stop();
		return;
	}

	const float now = Time::GetFixedTime();
	const bool fractional = this->get_fractionalReload();
	const uintptr_t self = reinterpret_cast<uintptr_t>(this);
	const float startDuration = Memory::read<float>(self + Offsets::Field::BaseProjectile_reloadStartDuration);    // BaseProjectile.reloadStartDuration
	const float fractionDuration = Memory::read<float>(self + Offsets::Field::BaseProjectile_reloadFractionDuration); // BaseProjectile.reloadFractionDuration

	// a shot after StartReload cancels it server side
	if (Core::reloadStarted && Core::g_fLastShotTime > Core::lastReloadTime)
		stop();

	if (!Core::reloadStarted)
	{
		if (!magazine->CanReload() || now < retryAt || this->HasReloadCooldown()
			|| now - Core::g_fLastShotTime < this->GetRepeatDelay() * 2.f)
			return;

		insertsSent = 0;
		insertsNeeded = magazine->get_capacity() - magazine->get_contents();
		this->ServerRPC(_("StartReload"));
		Core::lastReloadTime = now;
		Core::reload = fractional ? startDuration + fractionDuration * insertsNeeded : this->reloadTime() / 1.1f;
		Core::reloadStarted = true;
		Core::isReloading = true;
		Core::is_reloading = true;
		return;
	}

	// the server's own window, not the client cooldown it starts: that is expected to be running
	const float elapsed = now - Core::lastReloadTime;
	if (fractional && insertsSent < insertsNeeded)
	{
		if (elapsed >= startDuration + fractionDuration * insertsSent + 0.05f)
		{
			this->ServerRPC(_("ServerFractionalReloadInsert"));
			++insertsSent;
		}
		return;
	}
	if (!fractional && elapsed < Core::reload)
		return;

	this->ServerRPC(_("Reload"));
	retryAt = now + 0.5f; // time for the new magazine count to arrive
	stop();
}


Vector3 BaseProjectile::GetMuzzlePosition( )
{
	if ( !Memory::IsValidCheck( this ) )
		return Vector3( );

	// Get the "muzzlePoint" transform
	Transform* muzzle = Memory::read<Transform*>( ( uintptr_t )this + Offsets::Field::BaseProjectile_muzzlePoint ); //public Transform MuzzlePoint;
	if ( !Memory::IsValidCheck( muzzle ) )
		return Vector3( );

	// Read transform position
	return muzzle->GetPosition( );
}