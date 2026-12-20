#include <tuple>
#define powFFFFFFFFFFFFFFFFFFFFFF(n) (n)*(n)

#define M_PI 3.14159265358979323846f
#define M_RADPI	57.295779513082f
#define PI 3.14159265358979323846
#define PI_2 1.57079632679489661923
#define M_PI_F ((float)(M_PI))
#define RAD2DEG(x) ((float)(x) * (float)(180.f / M_PI_F))
#define BYTE_TO_FLOAT(b) ((float)(b) * 0.003921569f)
#define SHORT_TO_FLOAT(s) ((float)(s) * 3.051944E-05f)
#define DEG2RAD(x) ((float)(x) * (float)(M_PI_F / 180.f))

inline unsigned short lfsr = 0xACE1u;
inline unsigned int bit = 0;


inline unsigned int seed;

inline float Sqrt(float ff)
{
	return sqrtf(ff);
	//static const auto ActiveSelf = *reinterpret_cast<float(**)(float)>(reinterpret_cast<uintptr_t*>(Il2Cpp::FindMethod(_("Mathf"), _("Sqrt"), 1, _(""), _("UnityEngine"))));
	//static auto func_info = detail::g_uwd_caller->generate(ActiveSelf);
	//return detail::g_uwd_caller->call<float>(&func_info, ff);

	//static const auto ActiveSelf = *reinterpret_cast<uintptr_t(**)(uintptr_t*)>(il2cpp::method(_("Mathf"), _("Sqrt"), _("UnityEngine")));
//	return safe.call<float>(ActiveSelf, f);

	//  ILCall(float(*)(float),_( "Mathf"), _("Sqrt"), _("UnityEngine"), f);
}
//
//inline float Clamp(float ff, float xx, float zz)
//{
//	static const auto ActiveSelf = *reinterpret_cast<float(**)(float, float, float)>(reinterpret_cast<uintptr_t*>(Il2Cpp::FindMethod(_("Mathf"), _("Clamp"), 3, _(""), _("UnityEngine"))));
//	static auto func_info = detail::g_uwd_caller->generate(ActiveSelf);
//	return detail::g_uwd_caller->call<float>(&func_info, ff, xx, zz);
//}

namespace Math
{
	inline float Epsilon = 1E-45f;
	inline float Increment(float f)
	{
		if (f == 0.f)
		{
			return (float)Epsilon;
		}
		int num = *(int*)(&f);
		num = ((f > 0.f) ? (num + 1) : (num - 1));
		return *(float*)(&num);
	}

	inline float Decrement(float f)
	{
		if (f == 0.f)
		{
			return -1E-45f;
		}
		int num = *(int*)(&f);
		num = ((f > 0.f) ? (num - 1) : (num + 1));
		return *(float*)(&num);
	}

	inline float m_Clamp(float value, float min, float max) {
		bool flag = value < min;
		if (flag)
		{
			value = min;
		}
		else
		{
			bool flag2 = value > max;
			if (flag2)
			{
				value = max;
			}
		}
		return value;
	}
	inline int i_Clamp(int value, int min, int max) {
		bool flag = value < min;
		if (flag)
		{
			value = min;
		}
		else
		{
			bool flag2 = value > max;
			if (flag2)
			{
				value = max;
			}
		}
		return value;
	}
	inline float pow(float base, int exponent) {
		float result = 1.0f;
		bool isNegative = (exponent < 0);

		if (isNegative) {
			exponent = -exponent;
		}

		for (int i = 0; i < exponent; ++i) {
			result *= base;
		}

		if (isNegative) {
			return 1.0f / result;
		}

		return result;
	}
	inline float acosf(float x) {
		if (x < -1.0f) return M_PI;
		if (x > 1.0f) return 0.0f;

		float result = 0.0f;
		float term = x;
		float numerator = 1.0f;
		float denominator = 1.0f;

		for (int n = 0; n < 10; n++) {
			result += term / denominator;

			numerator *= (2 * n + 1) * (2 * n + 2);
			denominator *= (n + 1) * (n + 1);
			term *= -x * x;
		}

		result = M_PI / 2 - result;

		return result;
	}

	inline float Lerp(float a, float b, float t)
	{
		return a + (b - a) * t;
	}

	inline unsigned my_rand()
	{
		if (!lfsr) {
			lfsr = 0xACE1u; bit = 0;
		}
		bit = ((lfsr >> 0) ^ (lfsr >> 2) ^ (lfsr >> 3) ^ (lfsr >> 5)) & 1;
		return lfsr = (lfsr >> 1) | (bit << 15);
	}

	inline int rand() {
		seed = (seed * 1103515245 + 12345) & 0xFFFFFFFF;
		return (seed >> 16) & 0x7FFF;
	}

	inline float NormalizeAngle(float angle) {
		while (angle > 360.0f) {
			angle -= 360.0f;
		}
		while (angle < 0.0f) {
			angle += 360.0f;
		}
		return angle;
	}

	inline float my_sqrt(float number) {
		long        i;
		float       x2, y;
		const float threehalfs = 1.5F;

		x2 = number * 0.5F;
		y = number;
		i = *(long*)&y; // floating point bit level hacking [sic]
		i = 0x5f3759df - (i >> 1); // Newton's approximation
		y = *(float*)&i;
		y = y * (threehalfs - (x2 * y * y)); // 1st iteration
		y = y * (threehalfs - (x2 * y * y)); // 2nd iteration

		return 1 / y;
	}

	inline float sqrtn1(const float& x)
	{
		union
		{
			int i;
			float x;
		} u;
		u.x = x;
		u.i = (1 << 29) + (u.i >> 1) - (1 << 22);

		u.x = u.x + x / u.x;
		u.x = 0.25f * u.x + x / u.x;

		return u.x;
	}

	inline float my_sin(float x)
	{
		// useful to pre-calculate
		double x2 = x * x;
		double x4 = x2 * x2;

		// Calculate the terms
		// As long as abs(x) < sqrt(6), which is 2.45, all terms will be positive.
		// Values outside this range should be reduced to [-pi/2, pi/2] anyway for
		// accuracy. Some care has to be given to the factorials. They can be
		// pre-calculated by the compiler, but the value for the higher ones will exceed
		// the storage capacity of int. so force the compiler to use unsigned long longs
		// (if available) or doubles.
		double t1 = x * (1.0 - x2 / (2 * 3));
		double x5 = x * x4;
		double t2 = x5 * (1.0 - x2 / (6 * 7)) / (1.0 * 2 * 3 * 4 * 5);
		double x9 = x5 * x4;
		double t3 = x9 * (1.0 - x2 / (10 * 11)) / (1.0 * 2 * 3 * 4 * 5 * 6 * 7 * 8 * 9);
		double x13 = x9 * x4;
		double t4 = x13 * (1.0 - x2 / (14 * 15)) /
			(1.0 * 2 * 3 * 4 * 5 * 6 * 7 * 8 * 9 * 10 * 11 * 12 * 13);
		double x14 = x13 * x4;
		double t5 =
			x14 * (1.0 - x2 / (18 * 19)) /
			(1.0 * 2 * 3 * 4 * 5 * 6 * 7 * 8 * 9 * 10 * 11 * 12 * 13 * 14 * 15 * 16 * 17);
		double x15 = x14 * x4;
		double t6 = x15 * (1.0 - x2 / (22 * 23)) /
			(1.0 * 2 * 3 * 4 * 5 * 6 * 7 * 8 * 9 * 10 * 11 * 12 * 13 * 14 * 15 *
				16 * 17 * 18 * 19 * 20 * 21);
		// add some more if your accuracy requires them.
		// But remember that x is smaller than 2, and the factorial grows very fast
		// so I doubt that 2^17 / 17! will add anything.
		// Even t4 might already be too small to matter when compared with t1.

		// Sum backwards
		double result = t6;
		result += t5;
		result += t4;
		result += t3;
		result += t2;
		result += t1;

		return result;
	}

	inline float my_cos(float x) { return my_sin(x + PI_2); }

	inline float my_fabsf(float x) {
		// Check the sign of x and return its absolute value
		return (x < 0.0f) ? -x : x;
	}

	inline float my_fmodf(float x, float y) {
		if (y == 0.0f) {
			// Handle division by zero, typically this would be undefined
			return NAN;  // Return NaN to indicate an error
		}

		// Compute the integer quotient
		int quotient = static_cast<int>(x / y);

		// Compute the remainder
		float remainder = x - quotient * y;

		// Adjust remainder to have the same sign as x
		if (x < 0.0f && remainder > 0.0f) {
			remainder -= my_fabsf(y);
		}
		else if (x > 0.0f && remainder < 0.0f) {
			remainder += my_fabsf(y);
		}

		return remainder;
	}

	const float EPSILON = 1e-6f;
	inline float my_tanf(float x) {
		x = my_fmodf(x, static_cast<float>(M_PI));

		float sin_x = my_sin(x);
		float cos_x = my_cos(x);

		if (my_fabsf(cos_x) < EPSILON) {
			return (sin_x > 0) ? INFINITY : -INFINITY;
		}

		return sin_x / cos_x;
	}

}



class Vector2;

template <typename T>
struct NativeArray {
	T* m_Buffer;
	int m_Length;
};

class Vector3
{
public:
	using member_types = std::tuple<float, float, float>;
	float x, y, z;

	Vector3() {
		x = y = z = 0.0f;
	}
	static float UnityDot(Vector3 lhs, Vector3 rhs)
	{
		return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
	}
	Vector3(float X, float Y, float Z) {
		x = X; y = Y; z = Z;
	}
	Vector3 Cross(const Vector3& other) const
	{
		return Vector3(
			y * other.z - z * other.y,
			z * other.x - x * other.z,
			x * other.y - y * other.x
		);
	}
	Vector3 multiply(const Vector3& ref) const
	{
		return Vector3(x * ref.x, y * ref.y, z * ref.z);
	}
	float operator[](int i) const {
		return ((float*)this)[i];
	}
	Vector3 operator-(const Vector3& other) const
	{
		return Vector3(x - other.x, y - other.y, z - other.z);
	}
	Vector3 operator-() const
	{
		return Vector3(-x, -y, -z);
	}
	Vector3& operator*=(const Vector3& vInput) { /* Allows Vector to be multiplied by another Vector */
		x *= vInput.x;
		y *= vInput.y;
		z *= vInput.z;
		return *this;
	}

	Vector3& operator*=(float vInput) { /* Allows Vector to be multiplied by another Vector */
		x *= vInput;
		y *= vInput;
		z *= vInput;
		return *this;
	}
	Vector3& operator-(float v) {
		x -= v; y -= v; z -= v; return *this;
	}

	Vector3& operator-=(float v) {
		x - v; y - v; z - v; return *this;
	}
	float MagnitudeXZ()
	{
		return sqrtf(x * x + z * z);
	}
	//Vector3& operator+=(float v) {
	//	x + v; y + v; z + v; return *this;
	//}

	Vector3 operator*(float v) const {
		return Vector3(x * v, y * v, z * v);
	}
	float sqrMagnitude()
	{
		return this->x * this->x + this->y * this->y + this->z * this->z;
	}
	Vector3 operator+(const Vector2& input);

	Vector3 operator*(Vector3 v) const {
		return Vector3(x * v.x, y * v.y, z * v.z);
	}
	float length_sqr() const
	{
		return (x * x) + (y * y) + (z * z);
	}
	Vector3 operator/(float v) const
	{
		return Vector3(x / v, y / v, z / v);
	}

	Vector3& operator+=(const Vector3& v) {
		x += v.x; y += v.y; z += v.z; return *this;
	}

	bool operator==(const Vector3& b) const {
		return x == b.x && y == b.y && z == b.z;
	}
	Vector3& operator-=(const Vector3& v) {
		x -= v.x; y -= v.y; z -= v.z; return *this;
	}

	Vector3& operator/=(float input) {
		x /= input;
		y /= input;
		z /= input;
		return *this;
	}

	Vector3 operator+(const Vector3& v) const {
		return Vector3(x + v.x, y + v.y, z + v.z);
	}
	static inline Vector3 Zero() {
		return Vector3(0.0f, 0.0f, 0.0f);
	}

	inline float Magnitude()
	{
		return (float)sqrtf((double)(this->x * this->x + this->y * this->y + this->z * this->z));
	}
	inline bool Empty() { return x == 0 && y == 0 && z == 0; }
	Vector3 normalized() const
	{
		float len = length();
		return Vector3(x / len, y / len, z / len);
	}

	static Vector3 GetClosestPointOnFiniteLine(Vector3 point, Vector3 line_start, Vector3 line_end) {
		Vector3 line_direction = line_end - line_start;
		float line_length = line_direction.length();
		line_direction = line_direction.Normalized();
		float project_length = std::clamp((point - line_start).dot(line_direction), 0.f, line_length);
		return line_start + line_direction * project_length;
	}

	static float Clamp(float value, float min, float max)
	{
		bool flag = value < min;
		if (flag)
		{
			value = min;
		}
		else
		{
			bool flag2 = value > max;
			if (flag2)
			{
				value = max;
			}
		}
		return value;
	}
	Vector3 Normalized()
	{
		float num = this->Magnitude();
		if (num > (FLT_EPSILON))
		{
			return { this->x / num, this->y / num, this->z / num };
		}
		return Vector3{};
	}
	float Clamp01(float value)
	{
		float result;
		if (value < (0.f))
		{
			result = (0.f);
		}
		else if (value > (1.f))
		{
			result = (1.f);
		}
		else
		{
			result = value;
		}
		return result;
	}

	float Lerp(float a, float b, float t)
	{
		return a + (b - a) * Clamp01(t);
	}
	Vector3 LerpEngine(Vector3 a, Vector3 b, float t)
	{
		t = Clamp01(t);
		return Vector3(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t);
	}
	/*static float LerpEngine(float a, float b, float t)
	{
		return a + (b - a) * Mathf.Clamp01(t);
	}*/
	float Lerp()
	{
		return x + (y - x) * Clamp01(z);
	}
	float UnityMagnitude()
	{
		return Sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
	}
	float get_3d_dist(const Vector3& Dst) {
		return Math::my_sqrt(powFFFFFFFFFFFFFFFFFFFFFF(x - Dst.x) + powFFFFFFFFFFFFFFFFFFFFFF(y - Dst.y) + powFFFFFFFFFFFFFFFFFFFFFF(z - Dst.z));
	}
	Vector3 UnityNormalize()
	{
		Vector3 tis(x, y, z);
		float num = Vector3(x, y, z).UnityMagnitude();
		if (num > 1E-05f)
		{
			tis /= num;
		}
		else
		{
			tis = Vector3(0, 0, 0);
		}
		x = tis.x;
		y = tis.y;
		z = tis.z;

		return { x,y,z };
	}

	inline float Magnitude_()
	{
		return Math::my_sqrt((x * x) + (y * y) + (z * z));
	}
	inline float Magnitude2D()
	{
		return Math::my_sqrt(this->x * this->x + this->z * this->z);
	}
	inline bool IsValid()
	{
		return x != 0.0f || y != 0.0f || z != 0.0f;
	}
	inline float length_() const
	{
		return Math::my_sqrt((x * x) + (y * y) + (z * z));
	}

	inline Vector3 Normalizedd() {
		float len = Magnitude();
		return Vector3(x / len, y / len, z / len);
	}
	float length_2d() { return Math::my_sqrt((x * x) + (z * z)); }

	inline Vector3 Normalize()
	{
		Vector3 vector;
		float length = this->length();

		if (length > 0.f)
		{
			vector.x = x / length;
			vector.y = y / length;
			vector.z = z / length;
		}
		else
			vector.x = vector.y = vector.z = 0.f;

		return vector;
	}
	inline float length() const
	{
		return sqrtf((x * x) + (y * y) + (z * z));
	}
	inline Vector3 midPoint(Vector3 v2)
	{
		return Vector3((x + v2.x) / 2, (y + v2.y) / 2, (z + v2.z) / 2);
	}

	inline float Distance3D(const Vector3& Src, const Vector3& Dst)
	{
		return Math::my_sqrt(powFFFFFFFFFFFFFFFFFFFFFF((Src.x - Dst.x), 2) + powFFFFFFFFFFFFFFFFFFFFFF((Src.y - Dst.y), 2) + powFFFFFFFFFFFFFFFFFFFFFF((Src.z - Dst.z), 2));
	}

	float dot(const Vector3& vector) const
	{
		return x * vector.x + y * vector.y + z * vector.z;
	}

	inline float Dot(const Vector3& Vec2) {
		return this->x * Vec2.x + this->y * Vec2.y + this->z * Vec2.z;
	}

	float distancesqr(Vector3 input) const
	{
		Vector3 dif = { x - input.x, y - input.y, z - input.z };
		return dif.x * dif.x + dif.y * dif.y + dif.z * dif.z;
	}
	float Distance(const Vector3& vector) const
	{
		return (*this - vector).length();
	}

	inline float Distance_to(const Vector3& vector)
	{
		return Math::my_sqrt(
			(x - vector.x) * (x - vector.x) +
			(y - vector.y) * (y - vector.y) +
			(z - vector.z) * (z - vector.z));
	}

	inline float Distance2D(Vector3 vector) const {
		auto direction = (*this - vector);
		return direction.Magnitude2D();
	}

	static inline Vector3 MoveTowards(Vector3 current, Vector3 target, float maxDistanceDelta)
	{
		float num = target.x - current.x;
		float num2 = target.y - current.y;
		float num3 = target.z - current.z;
		float num4 = num * num + num2 * num2 + num3 * num3;
		bool flag = num4 == 0.f || (maxDistanceDelta >= 0.f && num4 <= maxDistanceDelta * maxDistanceDelta);
		Vector3 result;
		if (flag)
		{
			result = target;
		}
		else
		{
			float num5 = (float)Math::my_sqrt((float)num4);
			result = Vector3(current.x + num / num5 * maxDistanceDelta, current.y + num2 / num5 * maxDistanceDelta, current.z + num3 / num5 * maxDistanceDelta);
		}
		return result;
	}

	inline Vector3 XZ3D()
	{
		return Vector3(this->x, 0.f, this->z);
	}
};

class Vector2 {
public:
	using member_types = std::tuple<float, float, float>;
	float x, y;

	Vector2() {
		x = y = 0.0f;
	}

	Vector2 operator*(float v) const {
		return Vector2(x * v, y * v);
	}

	Vector2 operator/(float v) const {
		return Vector2(x / v, y / v);
	}
	Vector2(float X, float Y) {
		x = X; y = Y;
	}

	Vector2 operator-(const Vector3& input) const;
	Vector2 operator-(const Vector2& v) const {
		return Vector2(x - v.x, y - v.y);
	}

	Vector2 operator+(const Vector2& v) const {
		return Vector2(x + v.x, y + v.y);
	}

	Vector2& operator+=(const Vector2& v) {
		x += v.x; y += v.y; return *this;
	}

	inline bool IsValid()
	{
		return x != 0.0f || y != 0.0f;
	}

	Vector2& operator*=(float input)
	{
		x *= input;
		y *= input;
		return *this;
	}
	inline bool empty() {
		return x == 0 && y == 0;
	}

	inline bool Zero() const {
		return (x > -0.1f && x < 0.1f && y > -0.1f && y < 0.1f);
	}

	static inline Vector2 Zero2() {
		return Vector2(0.0f, 0.0f);
	}

	inline float Length() {
		return Math::sqrtn1(x * x + y * y);
	}
	float length() const
	{
		return sqrtf((x * x) + (y * y));
	}

	Vector2 normalized() const
	{
		float len = length();
		return Vector2(x / len, y / len);
	}

	float Enginemagnitude()
	{
		return (float)Sqrt((double)(x * x + y * y));
	}

	Vector2& operator/=(float input) {
		x /= input;
		y /= input;
		return *this;
	}

	void EngineNormalize()
	{
		float magnitude = Enginemagnitude();
		bool flag = magnitude > 1E-05f;
		if (flag)
		{
			*this /= magnitude;
		}
		else
		{
			*this = Vector2();
		}
	}

	inline Vector2 Normalize() {
		return Vector2(this->x / Length(), this->y / Length());
	}
	inline static float normalize_angle(float angle)
	{
		while (angle > 360)
			angle -= 360;
		while (angle < 0)
			angle += 360;
		return angle;
	}

	static Vector2 RotatePoint(Vector2 pointToRotate, Vector2 centerPoint, float angle, bool angleInRadians = false)
	{
		float rad = DEG2RAD(normalize_angle(angle));
		float s = (float)-std::sin(rad);
		float c = (float)std::cos(rad);
		pointToRotate.x -= centerPoint.x;
		pointToRotate.y -= centerPoint.y;
		float xnew = pointToRotate.x * c - pointToRotate.y * s;
		float znew = pointToRotate.x * s + pointToRotate.y * c;
		pointToRotate.x = xnew + centerPoint.x;
		pointToRotate.y = znew + centerPoint.y;
		return pointToRotate;
	}
	inline void NormalizePredict()
	{

		if (x < -89)
			x = -89;

		else if (x > 89)
			x = 89;

		if (y < -360)
			y += 360;

		else if (y > 360)
			y -= 360;

	}

	inline float get_2d_dist(const Vector2& Src, const Vector3& Dst) {
		return sqrtf(powFFFFFFFFFFFFFFFFFFFFFF(Src.x - Dst.x) + powFFFFFFFFFFFFFFFFFFFFFF(Src.y - Dst.y));
	}

	inline float Distance(Vector2 b)
	{
		return Math::my_sqrt(powFFFFFFFFFFFFFFFFFFFFFF(b.x - x) + powFFFFFFFFFFFFFFFFFFFFFF(b.y - y));
	}

private:
	inline float sqrLength() {
		return (x * x + y * y);
	}

};


class VMatrix
{
public:
	VMatrix()
		: m{ { 0, 0, 0, 0 },
			 { 0, 0, 0, 0 },
			 { 0, 0, 0, 0 },
			 { 0, 0, 0, 0 } }
	{}

	VMatrix(const VMatrix&) = default;

	VMatrix transpose() {
		VMatrix m;

		for (int i = 0; i < 4; i++)
			for (int j = 0; j < 4; j++)
				m.m[i][j] = this->m[j][i];

		return m;
	}

	bool is_empty() {
		if (!m[3][0] && !m[3][1] && !m[3][2] && !m[2][1] && !m[2][0] && !m[2][2])
			return true;

		return false;
	}

	Vector3 MultiplyPoint3x4(Vector3 point)
	{
		Vector3 result;
		result.x = m[0][0] * point.x + m[0][1] * point.y + m[0][2] * point.z + m[0][3];
		result.y = m[1][0] * point.x + m[1][1] * point.y + m[1][2] * point.z + m[1][3];
		result.z = m[2][0] * point.x + m[2][1] * point.y + m[2][2] * point.z + m[2][3];
		return result;
	}
	void matrix_identity() {
		memset(this, 0, sizeof(VMatrix));
		m[0][0] = 1.0f;
		m[1][1] = 1.0f;
		m[2][2] = 1.0f;
		m[3][3] = 1.0f;
	}

	static VMatrix Identity() {
		VMatrix m;
		m.matrix_identity();
		return m;
	}

	Vector3 operator*(const Vector3& vec) {
		VMatrix m;

		m[3][0] = vec.x;
		m[3][1] = vec.y;
		m[3][2] = vec.z;

		m[0][0] = 1;
		m[1][1] = 1;
		m[2][2] = 1;


		m[0][3] = 0.0f;
		m[1][3] = 0.0f;
		m[2][3] = 0.0f;
		m[3][3] = 1.0f;

		auto result = m * (*this);

		return Vector3{ result[3][0], result[3][1], result[3][2] };
	}

	VMatrix operator*(const VMatrix& _m2) {
		auto _m = *this;

		VMatrix out;
		out[0][0] = _m[0][0] * _m2[0][0] + _m[0][1] * _m2[1][0] + _m[0][2] * _m2[2][0] + _m[0][3] * _m2[3][0];
		out[0][1] = _m[0][0] * _m2[0][1] + _m[0][1] * _m2[1][1] + _m[0][2] * _m2[2][1] + _m[0][3] * _m2[3][1];
		out[0][2] = _m[0][0] * _m2[0][2] + _m[0][1] * _m2[1][2] + _m[0][2] * _m2[2][2] + _m[0][3] * _m2[3][2];
		out[0][3] = _m[0][0] * _m2[0][3] + _m[0][1] * _m2[1][3] + _m[0][2] * _m2[2][3] + _m[0][3] * _m2[3][3];
		out[1][0] = _m[1][0] * _m2[0][0] + _m[1][1] * _m2[1][0] + _m[1][2] * _m2[2][0] + _m[1][3] * _m2[3][0];
		out[1][1] = _m[1][0] * _m2[0][1] + _m[1][1] * _m2[1][1] + _m[1][2] * _m2[2][1] + _m[1][3] * _m2[3][1];
		out[1][2] = _m[1][0] * _m2[0][2] + _m[1][1] * _m2[1][2] + _m[1][2] * _m2[2][2] + _m[1][3] * _m2[3][2];
		out[1][3] = _m[1][0] * _m2[0][3] + _m[1][1] * _m2[1][3] + _m[1][2] * _m2[2][3] + _m[1][3] * _m2[3][3];
		out[2][0] = _m[2][0] * _m2[0][0] + _m[2][1] * _m2[1][0] + _m[2][2] * _m2[2][0] + _m[2][3] * _m2[3][0];
		out[2][1] = _m[2][0] * _m2[0][1] + _m[2][1] * _m2[1][1] + _m[2][2] * _m2[2][1] + _m[2][3] * _m2[3][1];
		out[2][2] = _m[2][0] * _m2[0][2] + _m[2][1] * _m2[1][2] + _m[2][2] * _m2[2][2] + _m[2][3] * _m2[3][2];
		out[2][3] = _m[2][0] * _m2[0][3] + _m[2][1] * _m2[1][3] + _m[2][2] * _m2[2][3] + _m[2][3] * _m2[3][3];
		out[3][0] = _m[3][0] * _m2[0][0] + _m[3][1] * _m2[1][0] + _m[3][2] * _m2[2][0] + _m[3][3] * _m2[3][0];
		out[3][1] = _m[3][0] * _m2[0][1] + _m[3][1] * _m2[1][1] + _m[3][2] * _m2[2][1] + _m[3][3] * _m2[3][1];
		out[3][2] = _m[3][0] * _m2[0][2] + _m[3][1] * _m2[1][2] + _m[3][2] * _m2[2][2] + _m[3][3] * _m2[3][2];
		out[3][3] = _m[3][0] * _m2[0][3] + _m[3][1] * _m2[1][3] + _m[3][2] * _m2[2][3] + _m[3][3] * _m2[3][3];

		return out;
	}

	float* operator[](size_t i) { return m[i]; }
	const float* operator[](size_t i) const { return m[i]; }

	union {
		struct {
			float _11, _12, _13, _14;
			float _21, _22, _23, _24;
			float _31, _32, _33, _34;
			float _41, _42, _43, _44;
		};
		float m[4][4];
	};
};

struct box_bounds {
	float left, right, top, bottom;

	bool empty() {
		if (this->left == 0 && this->right == 0 && this->top == 0 && this->bottom == 0)
			return true;

		if (this->left == FLT_MAX || this->right == FLT_MIN || this->top == FLT_MAX || this->bottom == FLT_MIN)
			return true;

		return false;
	}
	static box_bounds null() {
		return { 0, 0, 0, 0 };
	}
};

struct Rect {
	float x;   // 0x10
	float y;   // 0x14
	float wid; // 0x18
	float hei; // 0x1C

	Rect(float x, float y /*top left*/, float x_rightsize, float y_downsize) {
		this->x = x;
		this->y = y;
		wid = x_rightsize;
		hei = y_downsize;
	}

	Rect() {
		this->x = 0;
		this->y = 0;
		wid = 0;
		hei = 0;
	}

	bool operator==(const Rect& input) const {
		return this->x == input.x && this->y == input.y && this->wid == input.wid && this->hei == input.hei;
	}

	bool Contains(Vector2 point) {
		return point.x >= x && point.x < (x + wid) && point.y >= y && point.y < (y + hei);
	}

	bool Contains(Vector3 point) const {
		return point.x >= this->x && point.x < (this->wid + this->x) &&
			point.y >= this->y && point.y < (this->hei + this->y);
	}

	bool Empty() {
		return this->x == 0.f && this->y == 0.f && this->wid == 0.f && this->hei == 0.f;
	}
};



class vec4_t
{
public:
	float x;
	float y;
	float z;
	float w;

	vec4_t() : x(0.0f), y(0.0f), z(0.0f), w(1.0f)
	{
	}
	vec4_t(float x, float y, float z, float w) : x(x), y(y), z(z), w(w)
	{
	}

	Vector3 xyz() const
	{
		return Vector3(x, y, z);
	}

	auto dot(const vec4_t& vector) -> float
	{
		return x * vector.x + y * vector.y + z * vector.z + w * vector.w;
	}
	auto distance(const vec4_t& vector) -> float
	{
		return sqrtf((x - vector.x) * (x - vector.x) + (y - vector.y) * (y - vector.y)
			+ (z - vector.z) * (z - vector.z) + (w - vector.w) * (w - vector.w));
	}

	bool operator==(const vec4_t& vector) const
	{
		return x == vector.x && y == vector.y && z == vector.z && w == vector.w;
	}

	bool operator!=(const vec4_t& vector) const
	{
		return x != vector.x || y != vector.y || z != vector.z || w != vector.w;
	}

	vec4_t operator+(const vec4_t& vector) const
	{
		return vec4_t(x + vector.x, y + vector.y, z + vector.z, w + vector.w);
	}

	vec4_t operator-(const vec4_t& vector) const
	{
		return vec4_t(x - vector.x, y - vector.y, z - vector.z, w - vector.w);
	}

	Vector3 operator*(const Vector3& vector) const
	{
		return Vector3(x * vector.x, y * vector.y, z * vector.z);
	}

	vec4_t operator-() const
	{
		return vec4_t(-x, -y, -z, -w);
	}

	vec4_t operator*(float number) const
	{
		return vec4_t(x * number, y * number, z * number, w * number);
	}

	vec4_t operator/(float number) const
	{
		return vec4_t(x / number, y / number, z / number, w / number);
	}

	vec4_t& operator+=(const vec4_t& vector)
	{
		x += vector.x;
		y += vector.y;
		z += vector.z;
		w += vector.w;
		return *this;
	}

	vec4_t& operator-=(const vec4_t& vector)
	{
		x -= vector.x;
		y -= vector.y;
		z -= vector.z;
		w -= vector.w;
		return *this;
	}

	vec4_t& operator*=(float number)
	{
		x *= number;
		y *= number;
		z *= number;
		w *= number;
		return *this;
	}

	vec4_t& operator/=(float number)
	{
		x /= number;
		y /= number;
		z /= number;
		w /= number;
		return *this;
	}


	static vec4_t Scale(vec4_t a, vec4_t b)
	{
		return { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w };
	}
};



class Matrix4x4
{
public:
	inline float* operator[](int i)
	{
		return m[i];
	}

	inline const float* operator[](int i) const
	{
		return m[i];
	}

	inline float* Base()
	{
		return &m[0][0];
	}

	inline const float* Base() const
	{
		return &m[0][0];
	}

public:
	inline Matrix4x4()
	{
		Init((0.f), (0.f), (0.f), (0.f), (0.f), (0.f), (0.f), (0.f), (0.f),
			(0.f), (0.f), (0.f), (0.f), (0.f), (0.f), (0.f));
	}

	inline Matrix4x4(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20,
		float m21, float m22, float m23, float m30, float m31, float m32, float m33)
	{
		Init(m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33);
	}

	inline void Init(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20,
		float m21, float m22, float m23, float m30, float m31, float m32, float m33)
	{
		m[0][0] = m00;
		m[0][1] = m01;
		m[0][2] = m02;
		m[0][3] = m03;

		m[1][0] = m10;
		m[1][1] = m11;
		m[1][2] = m12;
		m[1][3] = m13;

		m[2][0] = m20;
		m[2][1] = m21;
		m[2][2] = m22;
		m[2][3] = m23;

		m[3][0] = m30;
		m[3][1] = m31;
		m[3][2] = m32;
		m[3][3] = m33;
	}

	Matrix4x4(vec4_t column0, vec4_t column1, vec4_t column2, vec4_t column3)
	{
		m00 = column0.x;
		m01 = column1.x;
		m02 = column2.x;
		m03 = column3.x;
		m10 = column0.y;
		m11 = column1.y;
		m12 = column2.y;
		m13 = column3.y;
		m20 = column0.z;
		m21 = column1.z;
		m22 = column2.z;
		m23 = column3.z;
		m30 = column0.w;
		m31 = column1.w;
		m32 = column2.w;
		m33 = column3.w;
	}

	Matrix4x4 transpose() const
	{
		return Matrix4x4(m[0][0], m[1][0], m[2][0], m[3][0], m[0][1], m[1][1], m[2][1], m[3][1], m[0][2], m[1][2],
			m[2][2], m[3][2], m[0][3], m[1][3], m[2][3], m[3][3]);
	}

	static Matrix4x4 Translate(Vector3 vector)
	{
		Matrix4x4 result;
		result.m00 = 1.f;
		result.m01 = 0.f;
		result.m02 = 0.f;
		result.m03 = vector.x;
		result.m10 = 0.f;
		result.m11 = 1.f;
		result.m12 = 0.f;
		result.m13 = vector.y;
		result.m20 = 0.f;
		result.m21 = 0.f;
		result.m22 = 1.f;
		result.m23 = vector.z;
		result.m30 = 0.f;
		result.m31 = 0.f;
		result.m32 = 0.f;
		result.m33 = 1.f;

		return result;
	}

	Vector3 MultiplyPoint(Vector3 point)
	{
		Vector3 result;
		result.x = this->m00 * point.x + this->m01 * point.y + this->m02 * point.z + this->m03;
		result.y = this->m10 * point.x + this->m11 * point.y + this->m12 * point.z + this->m13;
		result.z = this->m20 * point.x + this->m21 * point.y + this->m22 * point.z + this->m23;
		float num = this->m30 * point.x + this->m31 * point.y + this->m32 * point.z + this->m33;
		num = 1.f / num;
		result.x *= num;
		result.y *= num;
		result.z *= num;
		return result;
	}

	Vector3 MultiplyPoint3x4(Vector3 point)
	{
		Vector3 result;
		result.x = this->m00 * point.x + this->m01 * point.y + this->m02 * point.z + this->m03;
		result.y = this->m10 * point.x + this->m11 * point.y + this->m12 * point.z + this->m13;
		result.z = this->m20 * point.x + this->m21 * point.y + this->m22 * point.z + this->m23;
		return result;
	}

	// game specific
	// needs to be implemented outside

	//STATIC_FUNCTION_MAT(("UnityEngine::Matrix4x4::get_identity(): Matrix4x4"), get_identity, Matrix4x4);



	union {
		float m[4][4];

		struct
		{
			float m00;
			float m10;
			float m20;
			float m30;
			float m01;
			float m11;
			float m21;
			float m31;
			float m02;
			float m12;
			float m22;
			float m32;
			float m03;
			float m13;
			float m23;
			float m33;
		};
	};
};


class quat_t {
public:
	float x, y, z, w;

	quat_t() {
		this->x = 0.0f;
		this->y = 0.0f;
		this->z = 0.0f;
		this->w = 0.0f;
	}

	quat_t(float x, float y, float z, float w) {
		this->x = x;
		this->y = y;
		this->z = z;
		this->w = w;
	}

	quat_t operator*(quat_t rhs)
	{
		return quat_t(
			this->w * rhs.x + this->x * rhs.w + this->y * rhs.z - this->z * rhs.y,
			this->w * rhs.y + this->y * rhs.w + this->z * rhs.x - this->x * rhs.z,
			this->w * rhs.z + this->z * rhs.w + this->x * rhs.y - this->y * rhs.x,
			this->w * rhs.w - this->x * rhs.x - this->y * rhs.y - this->z * rhs.z
		);
	}
	quat_t Inverse() const
	{
		float normSq = x * x + y * y + z * z + w * w;
		if (normSq == 0.0f)
			return { 0, 0, 0, 1 }; // fallback identity

		float invNorm = 1.0f / normSq;
		return {
			-x * invNorm,
			-y * invNorm,
			-z * invNorm,
			 w * invNorm
		};
	}
	Vector3 operator*(Vector3 point)
	{
		float num = this->x * 2.f;
		float num2 = this->y * 2.f;
		float num3 = this->z * 2.f;
		float num4 = this->x * num;
		float num5 = this->y * num2;
		float num6 = this->z * num3;
		float num7 = this->x * num2;
		float num8 = this->x * num3;
		float num9 = this->y * num3;
		float num10 = this->w * num;
		float num11 = this->w * num2;
		float num12 = this->w * num3;
		Vector3 result = Vector3();
		result.x = (1.f - (num5 + num6)) * point.x + (num7 - num12) * point.y + (num8 + num11) * point.z;
		result.y = (num7 + num12) * point.x + (1.f - (num4 + num6)) * point.y + (num9 - num10) * point.z;
		result.z = (num8 - num11) * point.x + (num9 + num10) * point.y + (1.f - (num4 + num5)) * point.z;
		return result;
	}

	Vector3 Multiply(CONST Vector3& Point)
	{
		float num = x * 2.00f;
		float num2 = y * 2.00f;
		float num3 = z * 2.00f;
		float num4 = x * num;
		float num5 = y * num2;
		float num6 = z * num3;
		float num7 = x * num2;
		float num8 = x * num3;
		float num9 = y * num3;
		float num10 = w * num;
		float num11 = w * num2;
		float num12 = w * num3;

		Vector3 result;
		result.x = (1.00f - (num5 + num6)) * Point.x +
			(num7 - num12) * Point.y + (num8 + num11) * Point.z;
		result.y = (num7 + num12) * Point.x +
			(1.00f - (num4 + num6)) * Point.y +
			(num9 - num10) * Point.z;
		result.z = (num8 - num11) * Point.x + (num9 + num10) * Point.y +
			(1.00f - (num4 + num5)) * Point.z;
		return result;
	}


	static Vector3 QuatMult(quat_t rotation, Vector3 point)
	{
		float   num = rotation.x * (2.f);
		float   num2 = rotation.y * (2.f);
		float   num3 = rotation.z * (2.f);
		float   num4 = rotation.x * num;
		float   num5 = rotation.y * num2;
		float   num6 = rotation.z * num3;
		float   num7 = rotation.x * num2;
		float   num8 = rotation.x * num3;
		float   num9 = rotation.y * num3;
		float   num10 = rotation.w * num;
		float   num11 = rotation.w * num2;
		float   num12 = rotation.w * num3;
		Vector3 result;
		result.x = ((1.f) - (num5 + num6)) * point.x + (num7 - num12) * point.y + (num8 + num11) * point.z;
		result.y = (num7 + num12) * point.x + ((1.f) - (num4 + num6)) * point.y + (num9 - num10) * point.z;
		result.z = (num8 - num11) * point.x + (num9 + num10) * point.y + ((1.f) - (num4 + num5)) * point.z;
		return result;
	}

	static quat_t EngineEuler(float ff, float xx, float zz)
	{
		using LocalP = quat_t(*)(float, float, float);
		static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Quaternion"), _("Euler"), _("UnityEngine"), 3)));
		if (!Memory::IsValidCheck(localPlayerFunc))
			return {};

		static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
		quat_t out;
		detail::g_uwd_caller->call<void>(&func_info, &out, ff, xx, zz);
		return out;
	}
	//STATIC_FUNCTION(("UnityEngine::Quaternion::LookRotation(Vector3): Quaternion"), GetLookRotation, quat_t, Vector3);

	//FUNCTION(("UnityEngine::Quaternion::get_eulerAngles(): Vector3"), GetEulerAngles, Vector3);

	//STATIC_FUNCTION(("UnityEngine::Quaternion::Euler(Vector3): Quaternion"), Euler, quat_t, Vector3);

	//STATIC_FUNCTION(("UnityEngine::Quaternion::get_identity(): Quaternion"), GetIdentity, quat_t);
	//STATIC_FUNCTION(("UnityEngine::Quaternion::Angle(Quaternion,Quaternion): Single"), Angle, float, quat_t, quat_t);
	//STATIC_FUNCTION(("UnityEngine::Quaternion::Lerp(Quaternion,Quaternion,Single): Quaternion"), Lerp, quat_t, quat_t, quat_t, float);


	/*static quat_t QuaternionLookRotation(Vector3 forward, Vector3 up)
	{

		Vector3 vector = forward.Normalize();
		Vector3 vector2 = (up).Cross(vector).UnityNormalize();
		Vector3 Vector3 = (vector).Cross(vector2);
		auto m00 = vector2.x;
		auto m01 = vector2.y;
		auto m02 = vector2.z;
		auto m10 = Vector3.x;
		auto m11 = Vector3.y;
		auto m12 = Vector3.z;
		auto m20 = vector.x;
		auto m21 = vector.y;
		auto m22 = vector.z;


		float num8 = (m00 + m11) + m22;
		auto quaternion = quat_t();
		if (num8 > 0.f)
		{
			auto num = (float)sqrtf(num8 + 1.f);
			quaternion.w = num * 0.5f;
			num = 0.5f / num;
			quaternion.x = (m12 - m21) * num;
			quaternion.y = (m20 - m02) * num;
			quaternion.z = (m01 - m10) * num;
			return quaternion;
		}
		if ((m00 >= m11) && (m00 >= m22))
		{
			auto num7 = (float)sqrtf(((1.f + m00) - m11) - m22);
			auto num4 = 0.5f / num7;
			quaternion.x = 0.5f * num7;
			quaternion.y = (m01 + m10) * num4;
			quaternion.z = (m02 + m20) * num4;
			quaternion.w = (m12 - m21) * num4;
			return quaternion;
		}
		if (m11 > m22)
		{
			auto num6 = (float)sqrtf(((1.f + m11) - m00) - m22);
			auto num3 = 0.5f / num6;
			quaternion.x = (m10 + m01) * num3;
			quaternion.y = 0.5f * num6;
			quaternion.z = (m21 + m12) * num3;
			quaternion.w = (m20 - m02) * num3;
			return quaternion;
		}
		auto num5 = (float)sqrtf(((1.f + m22) - m00) - m11);
		auto num2 = 0.5f / num5;
		quaternion.x = (m20 + m02) * num2;
		quaternion.y = (m21 + m12) * num2;
		quaternion.z = 0.5f * num5;
		quaternion.w = (m01 - m10) * num2;
		return quaternion;
	}*/
};
struct Matrix4x42 {
	union {
		struct {
			float        _11, _12, _13, _14;
			float        _21, _22, _23, _24;
			float        _31, _32, _33, _34;
			float        _41, _42, _43, _44;

		}; float m[4][4];
	};

	//Matrix4x42();
};

inline Vector3 Vector3::operator+(const Vector2& input)
{
	return Vector3(x + input.x, y + input.y, z);
}

inline Vector2 Vector2::operator-(const Vector3& input) const
{
	return Vector2{ x - input.x, y - input.y };
}

struct Bounds {
	Vector3 m_Center;
	Vector3 m_Extents;

	Bounds(Vector3 center_, Vector3 extents_) {
		m_Center = center_;
		m_Extents = extents_;
	}
	
	Bounds() {
		m_Center = Vector3();
		m_Extents = Vector3();
	}

	Vector3 GetMin()
	{
		return m_Center - m_Extents;
	}

	Vector3 GetMax()
	{
		return m_Center + m_Extents;
	}

	//FUNCTION(_("UnityEngine::Bounds::ClosestPoint(Vector3): Vector3"), Euler, Vector3, Vector3);


	//Vector3 ClosestPoint(Vector3 point)
	//{
	//	if (!memory::is_valid(this))
	//		return {};

	//	// "48 89 5C 24 08 57 48 81 EC E0 00 00 00 49 8B D8"
	//	ILCall(Vector3(*)(Bounds*, Vector3), _("Bounds"), _("ClosestPoint"), _("UnityEngine"), this, point);
	//}
};
