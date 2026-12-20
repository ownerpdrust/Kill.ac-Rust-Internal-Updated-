#pragma once

inline float Dot(const Vector3& Vec1, const Vector3& Vec2) {
    return Vec1[0] * Vec2[0] + Vec1[1] * Vec2[1] + Vec1[2] * Vec2[2];
}
class RayLine {
public:
    Vector3 start;
    Vector3 end;
    RayLine(Vector3 s, Vector3 e) {
        start = s; end = e;
    }
    RayLine() {}
    Vector3 ClosestPoint(Vector3 pos)
    {
        Vector3 a = end - start;
        float magnitude = a.length();
        if (magnitude == 0.f) return start;
        Vector3 vector = a / magnitude;
        return start + vector * Clamp(Dot(pos - start, vector), 0.f, magnitude);
    }

    float Distance(Vector3 pos)
    {
        return (pos - ClosestPoint(pos)).UnityMagnitude();
    }

    float Distance2(Vector3 point) {
        // Project point onto line segment, clamped
        Vector3 dir = end - start;
        float len = dir.Magnitude();
        dir.Normalize();

        float t = (point - start).Dot(dir);
        t = std::clamp(t, 0.f, len);

        Vector3 closestPoint = start + dir * t;
        return (point - closestPoint).Magnitude();
    }
};


// how far off a target's body a bullet's path may pass and still be teleported onto them
inline constexpr float btp_reach = 2.f;

namespace ProjectileHandler
{
    void Trace(Projectile* pr, Vector3 point);
    bool DoFatBulletHitMounted(Projectile* pr, Vector3 point);
    bool DoFatHit2(Projectile* instance, float deltaTime);
	void LaunchProjectileRecreation();
    void LaunchProjectileRecreationShotguns();
    bool HeliHit(Projectile* pr, Vector3 point);
	bool DoFatHit(Projectile* instance, float deltaTime);
}