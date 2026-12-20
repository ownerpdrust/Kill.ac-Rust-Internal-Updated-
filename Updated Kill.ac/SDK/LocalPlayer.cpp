#include "pch.h"

BasePlayer* LocalPlayer::GetLocalPlayer()
{
    ILCallOffset(BasePlayer*, BasePlayer * (*)(), Offsets::LocalPlayer::GetEntity );
}

void LocalPlayer::ItemCommand(uint64_t uid, const char* msg)
{
    ILCallOffset(void, void (*)(uint64_t, UnityString*), Offsets::LocalPlayer::ItemCommand,uid, UnityString::New(msg) );
}