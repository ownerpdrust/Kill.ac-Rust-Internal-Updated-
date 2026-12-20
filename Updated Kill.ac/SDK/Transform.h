#pragma once

class Transform {
public:
	Vector3 InverseTransformPoint(Vector3 p0);
	Vector3 GetLossyScale();

	Vector3 GetPosition();
	void SetPosition(Vector3 pos);
	Vector3 GetLocalPosition();
	void SetLocalPosition(Vector3 pos);
	Vector3 GetLocalScale();
	void SetLocalScale(Vector3 scale);
	quat_t GetRotation();
	void SetRotation(quat_t rot);
	//Quaternion GetLocalRotation();
	void SetLocalRotation(quat_t rot);
	VMatrix GetLocalToWorldMatrix();
	//Matrix4x4 GetWorldToLocalMatrix();
	Transform* GetParent();
	void SetParent(Transform* parent);
	Transform* Find(const char* name);
	int get_childCount();
	Transform* GetChild(int index);
	Vector3 get_forward();
	Vector3 TransformPoint(Vector3 p0);

	Vector3 TransformDirection(Vector3 p0);
	Vector3 InverseTransformDirection(Vector3 p0);
};