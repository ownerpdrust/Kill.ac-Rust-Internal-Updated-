#include "pch.h"


void Hooks::BaseMelee__ProcessAttack( BaseMelee* _This, HitTest* hitTest )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif
	//Log("\n processattacjk!");
	CallOriginalSafeCached<void>( Hooks::BaseMelee__ProcessAttackhk.get_original( ), _This, hitTest );
#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
}