#include "pch.h"

List<Renderer_*>* SkinnedMultiMesh::getrenderers()
{
	if (!Memory::IsValidCheck(this))
		return nullptr;

	return *(List<Renderer_*>**)(this + Offsets::SkinnedMultiMesh::_renderers);
}


//SkinnedMultiMesh* PlayerModel::GetMultiMesh()
//{
//	ILFieldOffset(SkinnedMultiMesh*, Dump::SkinnedMultiMesh);
//}
