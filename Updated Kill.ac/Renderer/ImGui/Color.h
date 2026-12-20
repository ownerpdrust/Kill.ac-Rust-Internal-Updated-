#pragma once
#include "imgui.h"

inline float fabsf3(float x)
{
	return (x < 0.f ? -x : x);
}
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
static inline T truncff(T x) {
	detail::FPBits<T> bits(x);

	if (bits.is_inf_or_nan())
		return x;

	int exponent = bits.get_exponent();

	if (exponent >= static_cast<int>(detail::MantissaWidth<T>::VALUE))
		return x;

	if (exponent <= -1) {
		if (bits.get_sign())
			return T(-0.0);
		else
			return T(0.0);
	}

	int trim_size = detail::MantissaWidth<T>::VALUE - exponent;
	bits.set_mantissa((bits.get_mantissa() >> trim_size) << trim_size);
	return T(bits);
}

inline float modff(float x, float y) {
	return x - truncff(x / y) * y;
}

class CColor
{
protected:
	constexpr float to_value(int value)
	{
		return (static_cast<float>(value) / 255.f);
	}

	constexpr uint8_t to_value(float value)
	{
		return static_cast<uint8_t>(value * 255.f);
	}

public:
	CColor();
	CColor(int red, int green, int blue, int alpha = 255);
	CColor(float red, float green, float blue, float alpha = 1.f);
	CColor(const CColor& color);

public:
	float* to_array();
	const float* to_array() const;

	uint32_t to_uint32() const;

public:
	CColor& operator=(const CColor& color);

public:
	float& operator[](size_t index);
	float operator[](size_t index) const;

public:
	static CColor transparent();
	static CColor black(float alpha = 1.f);
	static CColor white(float alpha = 1.f);
	static CColor grey(float alpha = 1.f);
	static CColor red(float alpha = 1.f);
	static CColor green(float alpha = 1.f);
	static CColor blue(float alpha = 1.f);
	static CColor yellow(float alpha = 1.f);
	static CColor orange(float alpha = 1.f);
	static CColor cyan(float alpha = 1.f);
	static CColor rainbow(float speed = 1.0f, float alpha = 1.0f)
	{
		float time = ImGui::GetTime() * speed;
		float hue = fmodf(time, 1.0f); // Keep hue between 0.0 and 1.0

		// Convert hue to RGB
		float x = 1.0f - fabsf(fmodf(hue * 6.0f, 2.0f) - 1.0f);
		if (hue < 1.0f / 6.0f) return CColor(1.0f, x, 0.0f, alpha);
		if (hue < 2.0f / 6.0f) return CColor(x, 1.0f, 0.0f, alpha);
		if (hue < 3.0f / 6.0f) return CColor(0.0f, 1.0f, x, alpha);
		if (hue < 4.0f / 6.0f) return CColor(0.0f, x, 1.0f, alpha);
		if (hue < 5.0f / 6.0f) return CColor(x, 0.0f, 1.0f, alpha);
		return CColor(1.0f, 0.0f, x, alpha);
	}
	ImColor* ToImColor()
	{
		auto thisClr = ImColor(r, g, b, a);
		return &thisClr;
	}

	// returns same color with modified alpha
	const CColor alpha(int value) {
		return CColor(
			static_cast<int>(r * 255),
			static_cast<int>(g * 255),
			static_cast<int>(b * 255),
			value
		);
	}

	const CColor darker(int amount = 20) {
		return CColor(
			static_cast<int>(r * 255) - amount,
			static_cast<int>(g * 255) - amount,
			static_cast<int>(b * 255) - amount,
			static_cast<int>(a * 255)
		);
	}

	const CColor lighter(int amount = 20) {
		return CColor(
			static_cast<int>(r * 255) + amount,
			static_cast<int>(g * 255) + amount,
			static_cast<int>(b * 255) + amount,
			static_cast<int>(a * 255)
		);
	}

	Vector3 to_hsv() {
		auto swap_float = [](float& a, float& b) {
			float tmp = a;
			a = b;
			b = tmp;
			};

		float k = 0.f;
		if (g < b) {
			swap_float(g, b);
			k = -1.f;
		}
		if (r < g) {
			swap_float(r, g);
			k = -2.f / 6.f - k;
		}

		const float chroma = r - (g < b ? g : b);
		return Vector3(fabsf3(k + (g - b) / (6.f * chroma + 1e-20f)), chroma / (r + 1e-20f), r);
	}

	static CColor hsv(float h, float s, float v, float a = 1.f) {
		float r, g, b;

		auto hsv_to_rgb = [](float h, float s, float v, float& out_r, float& out_g, float& out_b) {
			if (s == 0.0f) {
				out_r = out_g = out_b = v;
				return;
			}

			h = fmodf(h, 1.0f) * 6.0f;
			int i = (int)h;
			float f = h - i;
			float p = v * (1.0f - s);
			float q = v * (1.0f - s * f);
			float t = v * (1.0f - s * (1.0f - f));

			switch (i) {
			case 0: out_r = v; out_g = t; out_b = p; break;
			case 1: out_r = q; out_g = v; out_b = p; break;
			case 2: out_r = p; out_g = v; out_b = t; break;
			case 3: out_r = p; out_g = q; out_b = v; break;
			case 4: out_r = t; out_g = p; out_b = v; break;
			case 5: default: out_r = v; out_g = p; out_b = q; break;
			}
			};

		hsv_to_rgb(h, s, v, r, g, b);
		return CColor(r, g, b, a);
	}

public:
	float r = 0.f;
	float g = 0.f;
	float b = 0.f;
	float a = 0.f;
};


#define RAINBOW(ratio) CColor::hsv((float)(ratio) / 255.0f, 1.0f, 1.0f)


struct BulletTracers {

	Vector3 previous;
	Vector3 current;
	CColor colors;
	float m_time;
	BulletTracers(Vector3 a1, Vector3 a2, CColor clr, float timee)
	{
		previous = a1;
		current = a2;
		m_time = timee;
		colors = clr;
	}
};

inline std::vector<BulletTracers> bulletTracers;