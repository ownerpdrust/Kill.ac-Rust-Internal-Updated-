#pragma once


class TickInterpolator {
private:
	struct Segment {
		Vector3 point;
		float length;
		Segment(Vector3 a, Vector3 b) {

			this->point = b;
			this->length = a.Distance(b);
		}
	};
public:
	std::vector<Segment> points = std::vector<Segment>();
	int index;
	float len;
	Vector3 currentPoint;
	Vector3 startPoint;
	Vector3 endPoint;

	void Reset() {
		this->index = 0;
		this->currentPoint = this->startPoint;
	}
	void Reset(Vector3 point) {

		this->points.clear();
		this->index = 0;
		this->len = 0.f;
		this->endPoint = point;
		this->startPoint = point;
		this->currentPoint = point;
	}
	void AddPoint(Vector3 point) {

		Segment segment = Segment(this->endPoint, point);
		this->points.push_back(segment);
		this->len += segment.length;
		this->endPoint = segment.point;
	}
	bool MoveNext(float distance) {

		float num = 0.f;
		while (num < distance && this->index < this->points.size()) {

			Segment segment = this->points[this->index];
			this->currentPoint = segment.point;
			num += segment.length;
			this->index++;
		}
		return num > 0.f;
	}
	bool HasNext() {
		return this->index < this->points.size();
	}

	void TransformEntries(VMatrix matrix) {
		for (size_t i = 0; i < this->points.size(); i++)
		{
			auto segment = this->points[i];
			segment.point = matrix.MultiplyPoint3x4(segment.point);
			this->points[i] = segment;
		}

		currentPoint = matrix.MultiplyPoint3x4(this->currentPoint);
		startPoint = matrix.MultiplyPoint3x4(this->startPoint);
		endPoint = matrix.MultiplyPoint3x4(this->endPoint);
	}
};
template<typename T>
inline void pop_front(std::vector<T>& vec)
{
	if (vec.empty()) return;
	vec.front() = std::move(vec.back());
	vec.pop_back();
}

float clamp01(float f, float min, float max) {

	return f < min ? min : f > max ? max : f;
}

float increment(float& f) {
	(f < 0.f) ? f -= 1.f : f += 1.f;
	return f;
}
class _Line {
public:
	Vector3 start;
	Vector3 end;
	_Line(Vector3 s, Vector3 e) {

		start = s; end = e;
	}
	_Line() {}
	Vector3 ClosestPoint(Vector3 pos)
	{
		Vector3 a = end - start;
		float magnitude = a.length();
		if (magnitude == 0.f) return start;
		Vector3 vector = a / magnitude;
		Vector3 lhs = pos - start;

		return start + vector * clamp01(lhs.dot(vector), 0.f, magnitude);
	}
};

struct OBB {
public:
	quat_t rotation;
	Vector3 position;
	Vector3 extents;
	Vector3 forward;
	Vector3 right;
	Vector3 up;
	float reject;
	OBB(Vector3 position, quat_t rotation, Bounds bounds) {

		this->rotation = rotation;
		auto r = Vector3(rotation.x, rotation.y, rotation.z);
		this->position = (position + r).multiply(bounds.m_Center);
		this->extents = bounds.m_Extents;
		auto temp = rotation * quat_t(0, 0, 1, 0);
		this->forward = Vector3(temp.x, temp.y, temp.z);
		temp = rotation * quat_t(1, 0, 0, 0);
		this->right = Vector3(temp.x, temp.y, temp.z);
		temp = rotation * quat_t(0, 1, 0, 0);
		this->up = Vector3(temp.x, temp.y, temp.z);
		this->reject = this->extents.length();
	}

	Vector3 ClosestPoint(Vector3 target)
	{
		bool flag = false;
		bool flag2 = false;
		bool flag3 = false;
		Vector3 vector = this->position;
		Vector3 lhs = target - this->position;
		float num = lhs.dot(this->right);
		if (num > this->extents.x)
		{
			vector += this->right * this->extents.x;
		}
		else if (num < -this->extents.x)
		{
			vector -= this->right * this->extents.x;
		}
		else
		{
			flag = true;
			vector += this->right * num;
		}
		float num2 = lhs.dot(this->up);
		if (num2 > this->extents.y)
		{
			vector += this->up * this->extents.y;
		}
		else if (num2 < -this->extents.y)
		{
			vector -= this->up * this->extents.y;
		}
		else
		{
			flag2 = true;
			vector += this->up * num2;
		}
		float num3 = lhs.dot(this->forward);
		if (num3 > this->extents.z)
		{
			vector += this->forward * this->extents.z;
		}
		else if (num3 < -this->extents.z)
		{
			vector -= this->forward * this->extents.z;
		}
		else
		{
			flag3 = true;
			vector += this->forward * num3;
		}
		if (flag && flag2 && flag3)
		{
			return target;
		}
		return vector;
	}

	float Distance(OBB other) {

		OBB obb = *this;
		OBB obb2 = other;
		Vector3 vector = obb.position;
		Vector3 vector2 = obb2.position;
		vector = obb.ClosestPoint(vector2);
		vector2 = obb2.ClosestPoint(vector);
		vector = obb.ClosestPoint(vector2);
		vector2 = obb2.ClosestPoint(vector);
		return vector.Distance(vector2);
	}
	float Distance(Vector3 position) { return position.Distance(this->ClosestPoint(position)); }
};
class TickHistory
{
public:
	std::vector<Vector3> points = {};
	int Count()
	{
		return points.size();
	}

	float Distance(BasePlayer* ent, Vector3 point)
	{
		if (!Memory::IsValidCheck(ent)) return 0;
		Vector3 position = ent->GetTransform()->GetPosition();
		if (Count() == 0)
		{
			return position.Distance(point);
		}
		quat_t rotation = ent->GetTransform()->GetRotation();
		Bounds bounds = ent->GetBounds();

		auto trans = ent->GetTransform();
		bool flag = trans ? !(!trans) : false;
		VMatrix _mv; _mv.matrix_identity();
		VMatrix matrix4x = flag ? _mv : trans->GetLocalToWorldMatrix();

		VMatrix tickHistoryMatrix = matrix4x;
		float num = FLT_MAX;
		for (int i = 0; i < Count(); i++)
		{
			Vector3 point2 = tickHistoryMatrix.MultiplyPoint3x4(points[i]);
			Vector3 point3 = (i == Count() - 1) ? position : tickHistoryMatrix.MultiplyPoint3x4(points[i + 1]);
			_Line line(point2, point3);
			Vector3 position2 = line.ClosestPoint(point);
			OBB obb(position2, rotation, bounds);
			num = std::min(num, obb.Distance(point));
		}
		return num;
	}
	void AddPoint(Vector3 point, int limit = -1)
	{
		while (limit > 0 && Count() >= limit)
		{
			pop_front(this->points);
			//this->points.pop_back();
			//this->points.insert(this->points.begin(), 1, point);
		}
		this->points.push_back(point);
	}
	void TransformEntries(VMatrix matrix)
	{
		for (int i = 0; i < Count(); i++)
		{
			Vector3 vector = this->points[i];
			vector = matrix.MultiplyPoint3x4(vector);
			this->points[i] = vector;
		}
	}
	void Reset() {
		this->points.clear();
	}
	void Reset(Vector3 point) {
		this->points.clear();
		this->points.push_back(point);
	}
};

struct TimeAverageValueData
{
public:
	int Calculate()
	{
		float realtimeSinceStartup = Time::GetRealtimeSinceStartup();
		float num = realtimeSinceStartup - refreshTime;
		if (num >= 1.0)
		{
			counterPrev = (int)(counterNext / num + 0.5);
			counterNext = 0;
			refreshTime = realtimeSinceStartup;
			num = 0;
		}
		return (int)(counterPrev * (1.0 - num)) + counterNext;
	}

	void Increment()
	{
		this->Calculate();
		counterNext += 1;
	}

	void Reset()
	{
		counterPrev = 0;
		counterNext = 0;
	}

	float refreshTime;

	int counterPrev;

	int counterNext;
};


enum AntihackType {
	None,
	NoClip,
	SpeedHack,
	FlyHack,
	ProjectileHack,
	MeleeHack,
	EyeHack,
	AttackHack,
	ReloadHack,
	CooldownHack,
	InsideTerrain,
	InsideGeometry,
	EffectHack
};

namespace protections {
	inline int flyhack_protection = 3,
		speedhack_protection = 2,
		eye_protection = 4,
		noclip_protection = 3,
		projectile_protection = 6;

	inline float speedhack_slopespeed = 10.0f, speedhack_forgiveness_inertia = 10.0f, speedhack_forgiveness = 2.0f,
		speedhack_penalty = 0.0f,
		flyhack_penalty = 100.0f, flyhack_stepsize = .01f,
		eyehack_penalty = 100.0f,
		eye_penalty = 0.0f,
		noclip_margin = .09f, noclip_backtracking = .01f, noclip_stepsize = .1f;

	inline bool speedhack_reject = true,
		flyhack_reject = true;

	inline int debuglevel = 4, noclip_maxsteps = 15, flyhack_maxsteps = 15;
}

inline float g_fDesyncTimeRaw, g_fDesyncTimeClamped, g_fTickDeltaTime,
g_fLastViolationTime, g_fViolationLevel,
g_fSpeedhackPauseTime, g_fSpeedhackDistance,
g_fFlyhackPauseTime, g_fFlyhackDistanceVertical, g_fFlyhackDistanceHorizontal,
g_fEstimatedSpeed, g_fEstimatedSpeed2D, g_fVehiclePauseTime,
g_fLastValidationTime, g_fPacketSentPing, g_fServerDeltaTime = .05f, g_fLastSentTickTime;

inline bool g_bTickNeedsFinalizing = 0, g_bIsInAir = 0, g_bIsOnPlayer = 0, g_bSentValidationPacket = 0, g_bCanManipulate = 1;

inline Vector3 g_vEstimatedVel, g_vLastGroundedPosition;

inline TickHistory tickHistory;
inline TickInterpolator tickInterpolator;
inline TimeAverageValueData ticksPerSecond;
inline AntihackType g_eLastViolationType = None;

inline std::vector<float> g_vfRoundTripTimes, g_vfFrameTimes;

void ServerCycle();