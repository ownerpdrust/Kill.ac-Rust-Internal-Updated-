#pragma once


namespace DebugCamera
{
	extern bool isDebugCameraEnabled;

	void DebugCam();

	// the debug camera is gone with the server it was in: forget it, or the next server still gets treated as having one
	void Reset();

	void DoDebugCameraFix(uintptr_t old, uintptr_t current);
}