#include "pch.h"

float Time::GetDeltaTime()
{
	ILCall(float, float (*)(), "Time", "get_deltaTime", 0, "UnityEngine");
}	

float Time::GetTime()
{
	ILCall(float, float (*)(), "Time", "get_time", 0, "UnityEngine");
}	

float Time::GetFrameCount()
{
	ILCall(float, float (*)(), "Time", "get_frameCount", 0, "UnityEngine");
}

float Time::GetFixedDeltaTime()
{
	ILCall(float, float (*)(), "Time", "get_fixedDeltaTime", 0, "UnityEngine");
}	

float Time::GetFixedTime()
{
	ILCall(float, float (*)(), "Time", "get_fixedTime", 0, "UnityEngine");
}	

float Time::GetRealtimeSinceStartup()
{
	ILCall(float, float (*)(), "Time", "get_realtimeSinceStartup", 0, "UnityEngine");
}	

float Time::GetSmoothDeltaTime()
{
	ILCall(float, float (*)(), "Time", "get_smoothDeltaTime", 0, "UnityEngine");
}	

float Time::GetUnscaledDeltaTime()
{
	ILCall(float, float (*)(), "Time", "get_unscaledDeltaTime", 0, "UnityEngine");
}	

float Time::GetTimeScale()
{
	ILCall(float, float (*)(), "Time", "get_timeScale", 0, "UnityEngine");
}	

void Time::SetTimeScale(float value)
{
	ILCall(void, void (*)(float), "Time", "set_timeScale", 0, "UnityEngine", 1, value);
}
