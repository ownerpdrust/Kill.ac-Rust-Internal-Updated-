#pragma once

class Model {
public:
	Array< Transform* >* boneTransforms();
	Transform* rootBone();
};

class BaseEntity : public BaseNetworkable {
public:
	OFFSET_FIELD(Offsets::BaseEntity::triggers, triggers, uintptr_t);
	//	protected List<TriggerBase> %00ea7b665c4b37c558e1c092701234a07e5b2df9; // 0x98

	uintptr_t FindTrigger(uint64_t TriggrClassHash);

	mutable uint64_t cachedHash = 0;

	uint64_t GetClassNameHash();
	Bounds GetBounds();
	Model* model();
	Vector3 GetWorldVelocity();
	Vector3 ClosestPoint(Vector3 point);
	float Distance(Vector3 pos);

	void ServerRPC(const char* str);
	void SetNetworkPosition(Vector3 pos);

	void ServerRPC(const char* name, Vector3 arg);
	void SendSignalBroadcast(BaseEntitySignal signal, const char* str);
};