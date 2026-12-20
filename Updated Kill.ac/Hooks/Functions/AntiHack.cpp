#include "pch.h"




inline void FadeViolations( BasePlayer* ply, float deltaTime ) {
	if ( Time::GetRealtimeSinceStartup( ) - g_fLastViolationTime > 10.f ) {
		g_fViolationLevel = std::max( 0.f, g_fViolationLevel - ( 10.f * deltaTime ) );
		//if (vars->debugging) {
		//	printf(_("Fading violations in frame %d (now has %.3f)\n"),
		//		Unity::Time::getFrameCount(),
		//		g_fViolationLevel);
		//}
	}
}

inline void AddViolation( BasePlayer* ply, AntihackType type, float penalty ) {
	g_eLastViolationType = type;
	g_fLastViolationTime = Time::GetRealtimeSinceStartup( );
	g_fViolationLevel += penalty;

	if (/*vars->debugging &&*/
		protections::debuglevel >= 3 ) {
		Log( _( "\n Added violation (%s) of %.3f in frame %d (now has %.3f)\n" ),
			type == AntihackType::NoClip ? _( "NoClip" ) :
			type == AntihackType::SpeedHack ? _( "SpeedHack" ) :
			type == AntihackType::FlyHack ? _( "FlyHack" ) :
			type == AntihackType::EyeHack ? _( "EyeHack" ) : _( "Unknown" ),
			penalty,
			Time::GetFrameCount( ),
			g_fViolationLevel );
	}
}

class Collider {
public:

};

inline bool TestNoClipping( BasePlayer* ply = Core::LocalPlayer,
	const Vector3& oldPos = Vector3( 0, 0, 0 ),
	const Vector3& newPos = Vector3( 0, 0, 0 ),
	float radius = 0.01f,
	float backtracking = 0.01f,
	bool vehicleLayer = false,
	Collider* out = nullptr )
{
	int num = 1503731969;
	if ( !vehicleLayer )
		num &= -8193;

	Vector3 normalized = ( newPos - oldPos ).Normalized( );
	Vector3 vector = oldPos - normalized * backtracking;
	float magnitude = ( newPos - vector ).length( );
	Ray z = Ray( vector, normalized );

	bool flag = Physics::SphereCast( z, radius, magnitude, num );

	//auto stat = il2cpp::init_class(_("RaycastHit"), _("UnityEngine"));
	//auto hitInfo = (Unity::RaycastHit*)il2cpp::methods::object_new(stat);
	//bool flag = Unity::Physics::SphereCast(z, radius, hitInfo, magnitude, num);
	//out = hitInfo->collider();

	return flag;
}

//inline bool IsNoClipping(BasePlayer* ply, TickInterpolator ticks, float deltaTime) {
//	Collider* collider = nullptr;
//	bool result;
//	{
//		g_fVehiclePauseTime = max(0.f, g_fVehiclePauseTime - deltaTime);
//		{
//			ticks.Reset();
//			if (!ticks.HasNext()) {
//				result = false;
//			}
//			else {
//				bool flag = !ply->transform()->parent();
//				VMatrix matrix4x = flag ? VMatrix::Identity() : ply->transform()->parent()->getLocalToWorldMatrix();
//				Vector3 a = flag ? ticks.startPoint : matrix4x.MultiplyPoint3x4(ticks.startPoint);
//				Vector3 vector = flag ? ticks.endPoint : matrix4x.MultiplyPoint3x4(ticks.endPoint);
//				Vector3 b = ply->NoClipOffset();
//				float radius = ply->NoClipRadius(protections::noclip_margin);
//				float noclip_backtracking = protections::noclip_backtracking;
//				bool vehicleLayer = g_fVehiclePauseTime <= 0.f;
//				if (protections::noclip_protection >= 3) {
//					float num = max(protections::noclip_stepsize, .1f);
//					int num2 = max(protections::noclip_maxsteps, 1);
//					num = max(ticks.len / (float)num2, num);
//					while (ticks.MoveNext(num)) {
//						vector = flag ? ticks.currentPoint : matrix4x.MultiplyPoint3x4(ticks.currentPoint);
//						if (methods::TestNoClipping(ply, a, vector, radius, noclip_backtracking)) {
//							return true;
//						}
//						a = vector;
//					}
//				}
//			}
//		}
//	}
//}

float g_fVert_flyhack;
float g_fHor_flyhack;

bool TestFlying( BasePlayer* ply, Vector3 oldPos, Vector3 newPos, bool verifyGrounded ) {
	if ( !g_bIsInAir ) {
		g_vLastGroundedPosition = oldPos;
	}
	g_bIsInAir = ( !ply->get_modelState( )->HasFlag( ModelStateFlag::OnLadder ) &&
		//!ply->IsSwimming() &&
		!ply->get_modelState( )->HasFlag( ModelStateFlag::OnGroundd ) );
	g_bIsOnPlayer = false;
	if ( g_bIsInAir ) {
		bool flag = false;
		Vector3 v = newPos - oldPos;
		float num = fabs( v.y );
		float num2 = v.length_2d( );
		if ( v.y >= 0.f ) {
			g_fFlyhackDistanceVertical += v.y;
			flag = true;
		}
		if ( num < num2 ) {
			g_fFlyhackDistanceHorizontal += num2;
			flag = true;
		}

		g_fVert_flyhack = g_fFlyhackDistanceVertical;
		g_fHor_flyhack = g_fFlyhackDistanceHorizontal;

		//	if (vars->debugging) 
		{
			// every 1s print out the current flyhack distance
			static float lastPrint = 0.f;
			if ( Time::GetRealtimeSinceStartup( ) - lastPrint > 1.f ) {
				lastPrint = Time::GetRealtimeSinceStartup( );
				Log( _( "\n Flyhack Distance: %.3f, %.3f\n" ), g_fFlyhackDistanceVertical, g_fFlyhackDistanceHorizontal );
			}
		}

		if ( flag ) {
			float num4 = std::max( g_fFlyhackPauseTime > 0.f ? protections::flyhack_penalty : protections::flyhack_penalty, 0.f );
			float num5 = 1.5f + num4;
			if ( g_fFlyhackDistanceVertical > num5 )
				return true;
			float num6 = std::max( g_fFlyhackPauseTime > 0.f ? protections::flyhack_penalty : protections::flyhack_penalty, 0.f );
			float num7 = 5.f + num6;
			if ( g_fFlyhackDistanceHorizontal > num7 )
				return true;
		}
	}
	else {
		g_fFlyhackDistanceVertical = 0.f;
		g_fFlyhackDistanceHorizontal = 0.f;
	}
	return false;
}


bool IsFlying( BasePlayer* ply, TickInterpolator ticks, float deltaTime ) {
	bool result = false;

	{
		g_fFlyhackPauseTime = std::max( 0.f, g_fFlyhackPauseTime - deltaTime );

		{
			ticks.Reset( );
			if ( !ticks.HasNext( ) ) {
				result = false;
			}
			else {
				bool flag = !ply->GetTransform( )->GetParent( );
				VMatrix matrix4x = flag ? VMatrix::Identity( ) : ply->GetTransform( )->GetParent( )->GetLocalToWorldMatrix( );
				Vector3 oldPos = flag ? ticks.startPoint : matrix4x.MultiplyPoint3x4( ticks.startPoint );
				Vector3 vector = flag ? ticks.endPoint : matrix4x.MultiplyPoint3x4( ticks.endPoint );

				if ( protections::flyhack_protection >= 3 ) {
					float num = std::max( protections::flyhack_stepsize, .01f );
					int num2 = std::max( protections::flyhack_maxsteps, 1 );
					num = std::max( ticks.len / ( float )num2, num );
					while ( ticks.MoveNext( num ) ) {
						vector = flag ? ticks.currentPoint : matrix4x.MultiplyPoint3x4( ticks.currentPoint );
						if ( TestFlying( ply, oldPos, vector, true ) ) {
							return true;
						}
						oldPos = vector;
					}
				}
			}
		}
	}

	return result;
}

void UpdateEstimatedVelocity( Vector3 lastPos, Vector3 currentPos, float deltaTime ) {
	g_vEstimatedVel = ( currentPos - lastPos ) / deltaTime;
	g_fEstimatedSpeed = g_vEstimatedVel.length( );
	g_fEstimatedSpeed2D = g_vEstimatedVel.length_2d( );
	if ( g_fEstimatedSpeed < .01f )
		g_fEstimatedSpeed = 0.0f;
	if ( g_fEstimatedSpeed2D < .01f )
		g_fEstimatedSpeed2D = 0.0f;
}

bool IsNoClipping( BasePlayer* ply, TickInterpolator ticks, float deltaTime ) {
	Collider* collider = nullptr;
	bool result;
	{
		g_fVehiclePauseTime = std::max( 0.f, g_fVehiclePauseTime - deltaTime );
		{
			ticks.Reset( );
			if ( !ticks.HasNext( ) ) {
				result = false;
			}
			else {
				bool flag = !ply->GetTransform( )->GetParent( );
				VMatrix matrix4x = flag ? VMatrix::Identity( ) : ply->GetTransform( )->GetParent( )->GetLocalToWorldMatrix( );
				Vector3 a = flag ? ticks.startPoint : matrix4x.MultiplyPoint3x4( ticks.startPoint );
				Vector3 vector = flag ? ticks.endPoint : matrix4x.MultiplyPoint3x4( ticks.endPoint );
				Vector3 b = Vector3( 0, 1.8f - 0.5f, 0 );;
				float radius = ( 0.5f - protections::noclip_margin );
				float noclip_backtracking = protections::noclip_backtracking;
				bool vehicleLayer = g_fVehiclePauseTime <= 0.f;
				if ( protections::noclip_protection >= 3 ) {
					float num = std::max( protections::noclip_stepsize, .1f );
					int num2 = std::max( protections::noclip_maxsteps, 1 );
					num = std::max( ticks.len / ( float )num2, num );
					while ( ticks.MoveNext( num ) ) {
						vector = flag ? ticks.currentPoint : matrix4x.MultiplyPoint3x4( ticks.currentPoint );
						if ( TestNoClipping( ply, a, vector, radius, noclip_backtracking ) ) {
							return true;
						}
						a = vector;
					}
				}
			}
		}
	}
}

bool ValidateMove( BasePlayer* ply, TickInterpolator& ticks, const float& deltaTime ) {
	bool result = false;
	{
		bool flag = deltaTime > 1.f;
		/*if (IsNoClipping(ply, tickInterpolator, deltaTime)) {
			if (flag) return false;

			AddViolation(ply, AntihackType::NoClip, 0.f * ticks.len);
			if (true)
				return false;
		}*/

		//if (IsSpeeding(ply, tickInterpolator, deltaTime)) {
		//	if (flag) return false;

		//	methods::AddViolation(ply, AntihackType::SpeedHack, protections::speedhack_penalty * ticks.len);
		//	if (true)
		//		return false;
		//}

		if ( IsFlying( ply, tickInterpolator, deltaTime ) ) {
			if ( flag ) return false;

			AddViolation( ply, AntihackType::FlyHack, protections::flyhack_penalty * ticks.len );
			if ( true ) {
				g_vLastGroundedPosition = ply->GetTransform( )->GetLocalPosition( );
				return false;
			}
		}

		result = true;
	}

	return result;
}

void FinalizeTick( BasePlayer* ply ) {
	g_fTickDeltaTime += g_fServerDeltaTime;
	if ( !g_bTickNeedsFinalizing )
	{
		return;
	}
	g_bTickNeedsFinalizing = false;

	{
		UpdateEstimatedVelocity( tickInterpolator.startPoint, tickInterpolator.endPoint, g_fTickDeltaTime );
		//bool flag = tickInterpolator.startPoint != tickInterpolator.endPoint;
		if ( true ) {
			if ( ValidateMove( ply, tickInterpolator, g_fTickDeltaTime ) ) {
				ticksPerSecond.Increment( );
				tickHistory.AddPoint( tickInterpolator.endPoint, std::max( 1, ( int )( ticksPerSecond.Calculate( ) * 0.5f ) ) );
				FadeViolations( ply, g_fTickDeltaTime );
			}

			//if (vars->debugging &&
			//	protections::debuglevel >= 4) {
			//	printf(_("Finalized tick in frame %d (delta time %.3f) (%d)\n"),
			//		Unity::Time::getFrameCount(),
			//		g_fTickDeltaTime, flag);
			//}
		}

		tickInterpolator.Reset( ply->GetTransform( )->GetLocalPosition( ) );
	}

	g_fTickDeltaTime = 0.f;
}

void ServerUpdate( BasePlayer* ply ) {
	FinalizeTick( ply );
	g_fDesyncTimeRaw = std::max( g_fDesyncTimeRaw - g_fServerDeltaTime, 0.f );
	g_fDesyncTimeClamped = std::min( g_fDesyncTimeRaw, 1.f );
}

void ServerCycle( ) {
	auto ply = Core::LocalPlayer;

	if ( !ply ) {
		g_fServerDeltaTime = 0;
		return;
	}

	if ( !g_fServerDeltaTime ) {
		return;
	}

	ServerUpdate( ply );
}