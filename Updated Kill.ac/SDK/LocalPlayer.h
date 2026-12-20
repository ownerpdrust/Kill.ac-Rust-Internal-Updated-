#pragma once


class LocalPlayer {
public:
	static BasePlayer* GetLocalPlayer();
	static void ItemCommand(uint64_t uid, const char* msg);
};