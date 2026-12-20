#pragma once
#pragma once
class Transform;

enum SignType : int
{
	HugeWoodenSign,
	LargeWoodenSign,
	MediumWoodenSign,
	SmallWoodenSign,
	UnknownSign
};

enum ItemCategory : int
{
	Weapon,
	_Construction,
	Items,
	Resources,
	Attire,
	Tool,
	Medical,
	Food,
	Ammunition,
	Traps,
	Misc,
	All,
	Common,
	_Component,
	Search
};

enum BaseCombatEntityLifeState // TypeDefIndex: 2354
{
	// Fields
	Alive = 0,
	Dead = 1,
};
enum PlayerFlags
{
	// Token: 0x040023EB RID: 9195
	Unused1 = 1,
	// Token: 0x040023EC RID: 9196
	Unused2 = 2,
	// Token: 0x040023ED RID: 9197
	IsAdmin = 4,
	// Token: 0x040023EE RID: 9198
	ReceivingSnapshot = 8,
	// Token: 0x040023EF RID: 9199
	Sleeping = 16,
	// Token: 0x040023F0 RID: 9200
	Spectating = 32,
	// Token: 0x040023F1 RID: 9201
	Wounded = 64,
	// Token: 0x040023F2 RID: 9202
	IsDeveloper = 128,
	// Token: 0x040023F3 RID: 9203
	Connected = 256,
	// Token: 0x040023F4 RID: 9204
	VoiceMuted = 512,
	// Token: 0x040023F5 RID: 9205
	ThirdPersonViewmode = 1024,
	// Token: 0x040023F6 RID: 9206
	EyesViewmode = 2048,
	// Token: 0x040023F7 RID: 9207
	ChatMute = 4096,
	// Token: 0x040023F8 RID: 9208
	NoSprint = 8192,
	// Token: 0x040023F9 RID: 9209
	Aiming = 16384,
	// Token: 0x040023FA RID: 9210
	DisplaySash = 32768,
	// Token: 0x040023FB RID: 9211
	Relaxed = 65536,
	// Token: 0x040023FC RID: 9212
	SafeZone = 131072,
	// Token: 0x040023FD RID: 9213
	ServerFall = 262144,
	// Token: 0x040023FE RID: 9214
	Workbench1 = 1048576,
	// Token: 0x040023FF RID: 9215
	Workbench2 = 2097152,
	// Token: 0x04002400 RID: 9216
	Workbench3 = 4194304
};


enum BoneList {
	pelvis = 0,
	l_hip = 1,
	l_hip_twist_02 = 2,
	l_knee = 3,
	l_foot = 4,
	l_toe = 5,
	l_knee_twist_02 = 6,
	penis = 7,
	GenitalCensor = 8,
	GenitalCensor_LOD0 = 9,
	GenitalCensor_LOD1 = 12,
	GenitalCensor_LOD2 = 13,
	r_hip = 14,
	r_hip_twist_02 = 15,
	r_knee = 16,
	r_foot = 17,
	r_toe = 18,
	r_knee_twist_02 = 19,
	spine1 = 20,
	spine2 = 21,
	spine3 = 22,
	spine4 = 23,
	l_clavicle = 24,
	l_upperarm = 25,
	l_forearm = 26,
	l_forearm_twist_01 = 27,
	l_forearm_twist_02 = 28,
	l_hand = 29,
	l_index_meta = 30,
	l_index1 = 31,
	l_index2 = 32,
	l_index3 = 33,
	l_middle_meta = 34,
	l_middle1 = 35,
	l_middle2 = 36,
	l_middle3 = 37,
	l_pinky_meta = 38,
	l_little1 = 39,
	l_little2 = 40,
	l_little3 = 41,
	l_prop = 42,
	l_ring_meta = 43,
	l_ring1 = 44,
	l_ring2 = 45,
	l_ring3 = 46,
	l_thumb1 = 47,
	l_thumb2 = 48,
	l_thumb3 = 49,
	l_upperarm_twist_01 = 50,
	l_upperarm_twist_02 = 51,
	neck = 52,
	head = 53,
	eyetransform = 54,
	jaw = 55,
	l_eye = 56,
	l_eyelid = 57,
	r_eye = 58,
	r_eyelid = 59,
	r_clavicle = 60,
	r_upperarm = 61,
	r_forearm = 62,
	r_forearm_twist_01 = 63,
	r_forearm_twist_02 = 64,
	r_hand = 65,
	r_index_meta = 66,
	r_index1 = 67,
	r_index2 = 68,
	r_index3 = 69,
	r_middle_meta = 70,
	r_middle1 = 71,
	r_middle2 = 72,
	r_middle3 = 73,
	r_pinky_meta = 74,
	r_little1 = 75,
	r_little2 = 76,
	r_little3 = 77,
	r_prop = 78,
	r_ring_meta = 79,
	r_ring1 = 80,
	r_ring2 = 81,
	r_ring3 = 82,
	r_thumb1 = 83,
	r_thumb2 = 84,
	r_thumb3 = 85,
	r_upperarm_twist_01 = 86,
	r_upperarm_twist_02 = 87,
	BoobCensor = 88,
	BreastCensor_LOD0 = 89,
	BreastCensor_LOD1 = 92,
	BreastCensor_LOD2 = 93
};

struct Ray {
	Vector3 origin;
	Vector3 dir;

	Ray(Vector3 origin_, Vector3 direction) {
		origin = origin_;
		dir = direction;
	}

	Ray()
	{
		origin = Vector3();
		dir = Vector3();
	}
};
enum QueryTriggerInteraction : int
{
	UseGlobal,
	Ignore,
	Collide
};


struct RayCastHit
{
	Vector3 m_Point;
	Vector3 m_Normal;

	UINT m_FaceID;
	float m_Distance;
	Vector2 m_UV;
	int m_Collider;

	RayCastHit() {
		m_Point = Vector3();
		m_Normal = Vector3();
		m_FaceID = 0;
		m_Distance = 0.0f;
		m_UV = Vector2();
		m_Collider = 0;
	};


};


enum BaseEntitySignal // TypeDefIndex: 1810
{
	// Fields
	Attack = 0,
	Alt_Attack = 1,
	DryFire = 2,
	Reload = 3,
	Deploy = 4,
	Flinch_Head = 5,
	Flinch_Chest = 6,
	Flinch_Stomach = 7,
	Flinch_RearHead = 8,
	Flinch_RearTorso = 9,
	Throw = 10,
	Relax = 11,
	Gesture = 12,
	PhysImpact = 13,
	Eat = 14,
	Startled = 15,
	Admire = 16,
};

enum class BaseEntityFlags : int32_t
{
	Placeholder = 1,
	On = 2,
	OnFire = 4,
	Open = 8,
	Locked = 16,
	Debugging = 32,
	Disabled = 64,
	Reserved1 = 128,
	Reserved2 = 256,
	Reserved3 = 512,
	Reserved4 = 1024,
	Reserved5 = 2048,
	Broken = 4096,
	Busy = 8192,
	Reserved6 = 16384,
	Reserved7 = 32768,
	Reserved8 = 65536,
	Reserved9 = 131072,
	Reserved10 = 262144,
	Reserved11 = 524288,
	InUse = 1048576,
	Unused21 = 2097152,
	Unused22 = 4194304,
	Unused23 = 8388608,
	Protected = 16777216,
	Transferring = 33554432
};

enum class ModelStateFlag
{
	Ducked = 1,
	Jumped = 2,
	OnGroundd = 4,
	Sleeping = 8,
	Sprinting = 16,
	OnLadder = 32,
	Flying = 64,
	Aiming = 128,
	Prone = 256,
	Mounted = 512,
	Relaxed = 1024,
	Crawling = 4096,
	HasParachute = 32768,
	OnPhone = 2048,
	Loading = 8192,
	Blocking = 65536,
	Ragdolling = 131072
};