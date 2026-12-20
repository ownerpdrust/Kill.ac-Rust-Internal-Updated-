#pragma once
class Component;

class Object
{
public:
	bool IsNativeObjectAlive(Object* _object);
	static Object* Instantiate(Object* obj);
	static void DestroyImmediate(Object* obj);
	UnityString* get_name();
	uint64_t GetObjectNameHash();

	static Object* FindObjectOfType(uintptr_t type);

	void DontDestroyOnLoad();
	void Keep();
};

class GameObject : public Object {
public:
	static GameObject* Find(UnityString* str);
	static Component* GetGameObjectComponent2(uintptr_t object, const char* typeName, const char* namespacez);

	Component* AddComponentWithType(const char* name, const char* name_space);

	Transform* GetGameObjectTransform();
};