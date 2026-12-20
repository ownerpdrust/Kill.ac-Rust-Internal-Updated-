#pragma once
class Object;
class GameObject;

class Component : public Object {
public:
	Transform* GetTransform();
	const char* GetClassName_();
	static Component* GetComponent(uintptr_t object, const char* typeName);

	GameObject* GetGameObject();
	int GetComponentCount();
	Array<uintptr_t>* GetComponentsInChildren(uintptr_t type);
};

class NumberFormatInfo {
public:

};

class UInt64
{
public:
	UnityString* ToString();
};

struct CSOption {
	bool IsServer; // 0x0
	bool IsClient;// 0x1
	bool ForwardtoServerOnMissing; // 0x2
	bool PrintOutput; // 0x3
	bool IsUnrestricted; // 0x4
	bool FromRcon; // 0x5
	bool IsFromServer; // 0x6
};

class ConsoleSystem {
public:

	static UnityString* Run(CSOption* option, const char* cmd, uintptr_t* args);
	static CSOption* Client();
};
class BoxCollider : public Component {
public:
	void SetSize(Vector3 Size);
	void SetCenter(Vector3 Size);
	Vector3 get_center();

	Vector3 get_size();
	Vector3 get_extents();
	bool get_isTrigger();

	void set_enabled(bool vale);
};

void IgnoreLayerCollision(int LayerOne, int LayerTwo, bool bIgnore);

