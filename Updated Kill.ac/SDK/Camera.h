#pragma once


class Camera : public Component {
public:
	static Camera* GetMain();

	Rect GetPixelRect();

	float get_fov();

	Vector3 WorldToScreenPoint(Vector3 point);

	bool WorldToScreen(const Vector3& position, Vector2& screen_point);
	bool WorldToScreenVec2Ex(std::array<Vector3, 8>& positions, std::array<Vector3, 8>& screenPos, Rect& screen);

	Vector2 WorldToScreen(Vector3 worldPosition);

	bool WorldToScreen(Vector3 position, Vector3& screen_point);
	float get_aspect();
	void set_aspect(float value);
};