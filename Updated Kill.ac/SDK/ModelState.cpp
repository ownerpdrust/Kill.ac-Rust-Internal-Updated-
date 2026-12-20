#include "pch.h"


bool ModelState::HasFlag(ModelStateFlag flag)
{
	int flags = this->get_flags();

	return (flags & (int)flag) == (int)flag;
}

float ModelState::waterLevel()
{
	//static uintptr_t var = 0x402402;

	//if (var == 0x402402)
	//{
	//	//or 735cb7553c075d60fb83d7d4b892e97d38c1b148
	//	var = il2cpp::offset(_("%8752e965a20685c0e7637b6b8c1b32289051fc9a"), _("%735cb7553c075d60fb83d7d4b892e97d38c1b148"));
	//}

	return MemcpyRef<float>{reinterpret_cast<UINT_PTR>(this) + Offsets::ModelState::waterLevel};
	//ILField(float, "%18c3ac7edc5c6a5f0bb5a518a7773a2615be0066", ("%7468dfb27ca19d903cce5fe4f5eda12c00e745ed"), ("")); // or 0a4e10eda8ff92e126e4943f0b67bc45993cebdc
}


void ModelState::SetFlag(ModelStateFlag flag, bool value)
{
	int flags = this->get_flags();

	if (value)
	{
		flags |= (int)flag;

		this->set_flags(flags);
		return;
	}

	flags &= (int)(~(int)flag);

	this->set_flags(flags);
}