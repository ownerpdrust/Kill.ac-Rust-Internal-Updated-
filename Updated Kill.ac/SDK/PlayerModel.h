#pragma once


class Material;
//
//class UnityRenderer {
//public:
//	Material* get_material();
//	void set_material(Material* mat);
//};
class Renderer_;

class SkinnedMultiMesh {
public:
	List<Renderer_*>* getrenderers();

};

class PlayerModel {
public:	
	OFFSET_FIELD(Offsets::PlayerModel::_multiMesh, multiMesh, SkinnedMultiMesh*);

	//OFFSET_FIELD2("SkinnedMultiMesh", "recoilYawMax", "", recoilYawMax, float);

	//SkinnedMultiMesh* GetMultiMesh();
};