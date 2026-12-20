#pragma once


class PlayerEyes {
public:
	OFFSET_FIELD(0x68, _bodyRotation, quat_t);

	Vector3 GetPosition();
	Vector3 BodyForward();

	quat_t parentRotation();
};