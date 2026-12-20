#include "pch.h"

class TOD_StarParameters {
public:
	OFFSET_FIELD(Offsets::Field::TOD_StarParameters_Size, Size, float);
	OFFSET_FIELD(Offsets::Field::TOD_StarParameters_Brightness, Brightness, float);
};

class TOD_CloudParameters {
public:
	OFFSET_FIELD(Offsets::Field::TOD_CloudParameters_Size, Size, float);
	OFFSET_FIELD(Offsets::Field::TOD_CloudParameters_Brightness, Brightness, float);
};

class TOD_DayParameters {
public:
	OFFSET_FIELD(Offsets::Field::TOD_DayParameters_SkyColor, SkyColor, uintptr_t);

	OFFSET_FIELD(Offsets::Field::TOD_DayParameters_LightIntensity, LightIntensity, float);
	OFFSET_FIELD(Offsets::Field::TOD_DayParameters_ReflectionMultiplier, ReflectionMultiplier, float);
	OFFSET_FIELD(Offsets::Field::TOD_DayParameters_AmbientMultiplier, AmbientMultiplier, float);
};

class TOD_NightParameters {
public:
	OFFSET_FIELD2( "TOD_NightParameters", "ShadowStrength", "", ShadowStrength, float );

	OFFSET_FIELD(Offsets::Field::TOD_NightParameters_ReflectionMultiplier, ReflectionMultiplier, float);
	OFFSET_FIELD(Offsets::Field::TOD_NightParameters_AmbientMultiplier, AmbientMultiplier, float);
	OFFSET_FIELD2( "TOD_NightParameters", "<LightIntensity>k__BackingField", "", LightIntensity, float );
	OFFSET_FIELD(Offsets::Field::TOD_NightParameters_AmbientColor, AmbientColor, uintptr_t);

};

class TOD_Sky {
public:
	OFFSET_FIELD(Offsets::Field::TOD_Sky_Stars, Stars, TOD_StarParameters*);
	OFFSET_FIELD(Offsets::Field::TOD_Sky_Day, Day, TOD_DayParameters*);
	OFFSET_FIELD(Offsets::Field::TOD_Sky_Night, Night, TOD_NightParameters*);
};

class ReflectionProbe : public Component {
public:
	void set_Mode( int value )
	{
		ILCall( void, void( * )( void*, int ), "ReflectionProbe", "set_mode", 1, "UnityEngine", this, value );
	}

	void set_customBakedTexture( void* ptr )
	{
		ILCall( void, void( * )( void*, void* ), "ReflectionProbe", "set_customBakedTexture", 1, "UnityEngine", this, ptr );
	}

	void RenderProbe( )
	{
		ILCall( void, void( * )( void** ), "ReflectionProbe", "RenderProbe", 0, "UnityEngine", this );

	}
};

class ReflectionProbeEx : public ReflectionProbe {
public:
	void RenderProbe( )
	{
		ILCall( void, void( * )( void** ), "ReflectionProbeEx", "RenderProbe", 0, "", this );

	}
};

class Cubemap {
public:

};

void* FindObjectsByTypeInternal2( uintptr_t* type, FindObjectsInactive findObjectsInactive, FindObjectsSortMode sortMode ) {
	static auto addr = ( reinterpret_cast< void( * )( CSubMeshDescriptor*, uint32_t, int ) >( detail::resolve_icall( _( "UnityEngine.Object::FindObjectsByType" ) ) ) );
	if ( !Memory::IsValidCheck( addr ) )
		return { };

	static auto func_info = detail::g_uwd_caller->generate( addr );

	return detail::g_uwd_caller->call<void*>( &func_info, type, &findObjectsInactive, &sortMode );
}

template <typename T>
static Array<T>* FindObjectsByType2( uintptr_t* type, FindObjectsInactive findObjectsInactive, FindObjectsSortMode sortMode )
{
	return ( Array<T>* )FindObjectsByTypeInternal2( type, findObjectsInactive, sortMode );
}

class RenderSettings {
public:
	static void set_skybox( Material* mat )
	{
		ILCall( void, void ( * )( Material* ), "RenderSettings", "set_skybox", 1, "UnityEngine", mat );
	}

	static void set_ambient_mode( int mode )
	{
		ILCall( void, void ( * )( int ), "RenderSettings", "set_ambientMode", 1, "UnityEngine", mode );
	}

	static void set_ambient_intensity( float value )
	{
		ILCall( void, void ( * )( float ), "RenderSettings", "set_ambientIntensity", 1, "UnityEngine", value );
	}
};

void Hooks::TodSkyLateUpdate( uintptr_t _This )
{
	if ( !Memory::IsValidCheck( _This ) )
		return CallOriginalSafeCached<void>( Hooks::TodSkyLateUpdatehk.get_original( ), _This );;
	
	if ( Settings::Sky::CustomTime ) {
		const auto cycle = Memory::read< uint64_t >( _This + 0x40 );

		if ( Memory::IsValidCheck( cycle ) )
			Memory::write< float >( cycle + 0x10, Settings::Sky::CustomTimeValue );
	}	

	const auto stars = Memory::read< TOD_StarParameters* >( _This + 0x78 );

	CallOriginalSafeCached<void>( Hooks::TodSkyLateUpdatehk.get_original( ), _This );

	if ( Memory::IsValidCheck( stars ) ) {
		static float orig_stars_amount;
		static bool initialized;

		if ( Settings::Sky::Stars ) {
			if ( stars->get_Brightness( ) != 150.f ) {
				if ( !initialized ) {
					orig_stars_amount = stars->get_Brightness( );
					initialized = true;
				}

				stars->set_Brightness( 150.f );
			}
		}

		if ( !Settings::Sky::Stars ) {
			if ( stars->get_Brightness( ) == 150.f ) {
				stars->set_Brightness( orig_stars_amount );
			}
		}
	}

	if ( Settings::Sky::BrightNight ) {
		RenderSettings::set_ambient_mode( 3 );
		RenderSettings::set_ambient_intensity( 1.f );	

		const auto& method = Memory::read< uint64_t >( il2cpp::FindMethod( _( "RenderSettings" ), _( "set_ambientLight" ), 1, _( "" ), _( "UnityEngine" ) ) );

		reinterpret_cast< void( * )( CColor ) >( method )( CColor{ 0.8f, 0.8f, 0.8f, 0.8f } );

		const auto cloud = Memory::read< TOD_CloudParameters* >( _This + 0x80 );

		if ( Memory::IsValidCheck( cloud ) ) {
			cloud->set_Size( 0.f );
			cloud->set_Brightness( 0.f );
		}
	}
}