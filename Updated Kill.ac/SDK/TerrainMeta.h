#pragma once

// Forward declarations
class TerrainCollision;
class TerrainHeightMap;
class TerrainSplatMap;
class TerrainTopologyMap;
class TerrainTexturing;

class TerrainMeta {
public:
    OFFSET_FIELD(Offsets::Field::TerrainMeta_Position, Position, Vector3);
    OFFSET_FIELD(Offsets::Field::TerrainMeta_Size, Size, Vector3);
    OFFSET_FIELD(Offsets::Field::TerrainMeta_OneOverSize, OneOverSize, Vector3);
    OFFSET_FIELD(Offsets::Field::TerrainMeta_Collision, Collision, TerrainCollision*);
    OFFSET_FIELD(Offsets::Field::TerrainMeta_HeightMap, HeightMap, TerrainHeightMap*);
    OFFSET_FIELD(Offsets::Field::TerrainMeta_SplatMap, SplatMap, TerrainSplatMap*);
    OFFSET_FIELD(Offsets::Field::TerrainMeta_TopologyMap, TopologyMap, TerrainTopologyMap*);
    OFFSET_FIELD(Offsets::Field::TerrainMeta_Texturing, Texturing, TerrainTexturing*);
    
    static TerrainMeta* GetTerrainMeta();
    static float NormalizeX(float x);
    static float NormalizeY(float y);
    static float NormalizeZ(float z);
    
    static std::string GetGridFromPosTest(Vector3 pos);
    
    static TerrainMeta* static_fields;
};