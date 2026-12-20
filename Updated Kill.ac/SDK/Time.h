#pragma once


class Time {
public:
	static float GetTime();
	static void SetTimeScale(float value);
	static float GetFixedTime();

	static float GetSmoothDeltaTime();
	static float GetFixedDeltaTime();
	static float GetUnscaledDeltaTime();
	static float GetDeltaTime();
	static float GetRealtimeSinceStartup();
	static float GetTimeScale();
	static float GetFrameCount();
};

struct Timer
{
	float timer = 0.f;

	bool Expired(float time)
	{
		timer += Time::GetDeltaTime();

		if (timer >= time)
		{
			timer = 0.f; // Reset the timer
			return true;
		}

		return false;
	}

	float GetProgress(float duration) const
	{
		return timer / duration;
	}
};

