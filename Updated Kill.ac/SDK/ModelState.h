#pragma once


class ModelState {
public:
	OFFSET_FIELD(Offsets::ModelState::flags, flags, int);



	bool HasFlag(ModelStateFlag flag);
	void SetFlag(ModelStateFlag flag, bool value);
	float waterLevel();
	/*union {
		DEFINE_MEMBER_N(int, flags, Offsets::ModelState::flags);
	};*/
};