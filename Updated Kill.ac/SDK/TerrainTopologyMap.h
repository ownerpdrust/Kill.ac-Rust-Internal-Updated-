#pragma once



class TerrainTopologyMap {
public:
    OFFSET_FIELD(Offsets::Field::TerrainMap_res, res, int);
    
    // src is a direct NativeArray<int> struct, not a pointer
    // Access it directly at the offset
    NativeArray<int>* GetSrc() const {
        if (!Memory::IsValidCheck(const_cast<TerrainTopologyMap*>(this)))
            return nullptr;
        return reinterpret_cast<NativeArray<int>*>(reinterpret_cast<char*>(const_cast<TerrainTopologyMap*>(this)) + Offsets::Field::TerrainMap_src);
    }
    
    // stops at the first cell carrying any of stopAt: the map render asks this for every water pixel
    int GetTopology(float normX, float normZ, float radius, int stopAt);
};

