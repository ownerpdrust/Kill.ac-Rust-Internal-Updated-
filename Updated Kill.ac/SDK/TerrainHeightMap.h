#pragma once

// Forward declaration for TerrainMeta
class TerrainMeta;



class TerrainHeightMap {
public:
    OFFSET_FIELD(Offsets::Field::TerrainHeightMap_normY, normY, float);
    OFFSET_FIELD(Offsets::Field::TerrainMap_res, res, int);
    
    // src is a direct NativeArray<short> struct, not a pointer
    // Access it directly at the offset
    NativeArray<short>* GetSrc() const {
        if (!Memory::IsValidCheck(const_cast<TerrainHeightMap*>(this)))
            return nullptr;
        return reinterpret_cast<NativeArray<short>*>(reinterpret_cast<char*>(const_cast<TerrainHeightMap*>(this)) + Offsets::Field::TerrainMap_src);
    }
    
    float GetHeight(Vector3 worldPos);
    float GetHeight(float normX, float normZ);
    float GetHeight01(Vector3 worldPos);
    float GetHeight01(float normX, float normZ);
    float GetHeight01(int x, int z);
    Vector3 GetNormal(float normX, float normZ);
    Vector3 GetNormal(int x, int z);
};

