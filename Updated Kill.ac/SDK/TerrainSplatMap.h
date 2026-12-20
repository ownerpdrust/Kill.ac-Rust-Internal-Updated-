#pragma once



class TerrainSplatMap {
public:
    OFFSET_FIELD(Offsets::Field::TerrainSplatMap_num, num, int);
    OFFSET_FIELD(Offsets::Field::TerrainMap_res, res, int);
    
    // src is a direct NativeArray<unsigned char> struct, not a pointer
    // Access it directly at the offset
    NativeArray<unsigned char>* GetSrc() const {
        if (!Memory::IsValidCheck(const_cast<TerrainSplatMap*>(this)))
            return nullptr;
        return reinterpret_cast<NativeArray<unsigned char>*>(reinterpret_cast<char*>(const_cast<TerrainSplatMap*>(this)) + Offsets::Field::TerrainMap_src);
    }
    
    float GetSplat(float normX, float normZ, int mask);
    float GetSplat_PowerOfTwo(int x, int z, int mask);
};

