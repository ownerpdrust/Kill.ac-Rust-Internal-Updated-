#pragma once



class TerrainTexturing {
public:
    OFFSET_FIELD(Offsets::Field::TerrainTexturing_terrainSize, terrainSize, float);
    OFFSET_FIELD(Offsets::Field::TerrainTexturing_shoreMapSize, shoreMapSize, int);
    OFFSET_FIELD(Offsets::Field::TerrainTexturing_shoreDistanceScale, shoreDistanceScale, float);

    // Post-deep-sea-update: NativeArray<Vector4> is INLINED in the inner ShoreVectorContext
    // at TerrainTexturing+0xD0 (global grid). Treat that inline region as a NativeArray*.
    NativeArray<vec4_t>* GetShoreVectors() const {
        return (NativeArray<vec4_t>*)((const char*)this + Offsets::Field::TerrainTexturing_shoreVectors);
    }

    // Bilinear-sample a single ShoreVectorContext struct (at `ctxBase`, e.g. this+0x90 or this+0xF8).
    // `localUV` is expected to be already in that context's [0,1] coordinate space (i.e. caller
    // applied (worldPos - boundsMin) * boundsInvSize for whichever struct it's sampling).
    Vector3 SampleShoreCtx(uintptr_t ctxBase, Vector2 localUV) const;

    // Samples both the global grid (this+0x90) and the per-monument baked grid (this+0xF8),
    // returning whichever gives the larger shore-distance .z. The local grid is bounds-checked
    // via its boundsMin / boundsInvSize fields, so harbor / monument-water regions fill in
    // without bleeding over the rest of the world.
    Vector3 GetCoarseVectorToShore(Vector2 uv);
};


//class TerrainTexturing {
//public:
//    OFFSET_FIELD(Offsets::TerrainTexturing::terrainSize, terrainSize, float);
//    OFFSET_FIELD(Offsets::TerrainTexturing::shoreMapSize, shoreMapSize, int);
//
//    OFFSET_FIELD(Offsets::TerrainTexturing::shoreVectorsA, shoreVectorsA, NativeArray<vec4_t>);
//    OFFSET_FIELD(Offsets::TerrainTexturing::shoreDistanceScaleA, shoreDistanceScaleA, float);
//
//    OFFSET_FIELD(Offsets::TerrainTexturing::shoreVectorsB, shoreVectorsB, NativeArray<vec4_t>);
//    OFFSET_FIELD(Offsets::TerrainTexturing::shoreDistanceScaleB, shoreDistanceScaleB, float);
//
//    const NativeArray<vec4_t>* GetShoreVectors() const {
//        auto* primary = &get_shoreVectorsA();
//        if (Memory::IsValidCheck(primary) && primary->IsValid())
//            return primary;
//
//        auto* secondary = &get_shoreVectorsB();
//        if (Memory::IsValidCheck(secondary) && secondary->IsValid())
//            return secondary;
//
//        return nullptr;
//    }
//
//    float GetShoreDistanceScale() const {
//        float primary = get_shoreDistanceScaleA();
//        if (primary != 0.0f)
//            return primary;
//
//        return get_shoreDistanceScaleB();
//    }
//
//    Vector3 GetCoarseVectorToShore(Vector2 uv);
//};
