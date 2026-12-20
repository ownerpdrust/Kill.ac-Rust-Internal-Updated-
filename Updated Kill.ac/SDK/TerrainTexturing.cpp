#include "pch.h"
#include "TerrainTexturing.h"

// ShoreVectorContext field layout (size 0x68):
//   +0x00 int   shoreMapSize
//   +0x04 float shoreDistanceScale
//   +0x08 Vector3 boundsMin
//   +0x14 Vector3 boundsCenter
//   +0x20 Vector3 boundsInvSize       (1 / size, in world units)
//   +0x30 NativeArray<float>   distances
//   +0x40 NativeArray<Vector4> vectors  (m_Buffer at +0x40, m_Length at +0x48)
namespace
{
    constexpr size_t CTX_MAP_SIZE       = Offsets::Field::ShoreContext_mapSize;
    constexpr size_t CTX_DIST_SCALE     = Offsets::Field::ShoreContext_distanceScale;
    constexpr size_t CTX_BOUNDS_MIN     = Offsets::Field::ShoreContext_boundsMin;
    constexpr size_t CTX_BOUNDS_INVSIZE = Offsets::Field::ShoreContext_boundsInvSize;
    constexpr size_t CTX_VECTORS_BUFFER = Offsets::Field::ShoreContext_vectorsBuffer;

    constexpr size_t TT_CTX_GLOBAL = Offsets::Field::TerrainTexturing_shoreVectorCtx;  // global terrain shore-vector grid (full world)
    constexpr size_t TT_CTX_LOCAL  = Offsets::Field::TerrainTexturing_localShoreContext;  // per-monument baked deep-sea grid (bounded region)
}

Vector3 TerrainTexturing::SampleShoreCtx(uintptr_t ctxBase, Vector2 uv) const
{
    int num = Memory::read<int>(ctxBase + CTX_MAP_SIZE);
    if (num <= 1)
        return Vector3();

    vec4_t* buffer = Memory::read<vec4_t*>(ctxBase + CTX_VECTORS_BUFFER);
    if (!Memory::IsValidCheck(buffer))
        return Vector3();

    float scale = Memory::read<float>(ctxBase + CTX_DIST_SCALE);

    int num2 = num - 1;
    float num3 = uv.x * (float)num2;
    float num4 = uv.y * (float)num2;
    int num5 = (int)num3;
    int num6 = (int)num4;
    float num7 = num3 - (float)num5;
    float num8 = num4 - (float)num6;
    num5 = ((num5 >= 0) ? num5 : 0);
    num6 = ((num6 >= 0) ? num6 : 0);
    num5 = ((num5 <= num2) ? num5 : num2);
    num6 = ((num6 <= num2) ? num6 : num2);
    int num9 = ((num3 < (float)num2) ? 1 : 0);
    int num10 = ((num4 < (float)num2) ? num : 0);
    int num11 = num6 * num + num5;
    int index = num11 + num9;
    int num12 = num11 + num10;
    int index2 = num12 + num9;

    vec4_t xyz  = buffer[num11];
    vec4_t xyz2 = buffer[index];
    vec4_t xyz3 = buffer[num12];
    vec4_t xyz4 = buffer[index2];
    Vector3 vector;
    vector.x = (xyz2.x - xyz.x) * num7 + xyz.x;
    vector.y = (xyz2.y - xyz.y) * num7 + xyz.y;
    vector.z = (xyz2.z - xyz.z) * num7 + xyz.z;
    Vector3 vector2;
    vector2.x = (xyz4.x - xyz3.x) * num7 + xyz3.x;
    vector2.y = (xyz4.y - xyz3.y) * num7 + xyz3.y;
    vector2.z = (xyz4.z - xyz3.z) * num7 + xyz3.z;
    float x = (vector2.x - vector.x) * num8 + vector.x;
    float y = (vector2.y - vector.y) * num8 + vector.y;
    float num13 = (vector2.z - vector.z) * num8 + vector.z;
    return Vector3(x, y, num13 * scale);
}

Vector3 TerrainTexturing::GetCoarseVectorToShore(Vector2 uv)
{
    uintptr_t globalCtx = (uintptr_t)this + TT_CTX_GLOBAL;
    uintptr_t localCtx  = (uintptr_t)this + TT_CTX_LOCAL;

    // --- Global grid sample: input UV is already in world-normalized space ---
    Vector3 globalResult = SampleShoreCtx(globalCtx, uv);

    // --- Local baked grid sample: transform UV -> world pos -> local UV via bounds ---
    Vector3 localResult; // zero-init: (0, 0, 0)
    {
        // Invert the global UV through its own bounds to recover world position.
        // (worldPos - globalBoundsMin) * globalBoundsInvSize == inputUV
        Vector3 gMin = Memory::read<Vector3>(globalCtx + CTX_BOUNDS_MIN);
        Vector3 gInv = Memory::read<Vector3>(globalCtx + CTX_BOUNDS_INVSIZE);

        if (gInv.x != 0.f && gInv.z != 0.f)
        {
            float worldX = uv.x / gInv.x + gMin.x;
            float worldZ = uv.y / gInv.z + gMin.z;

            Vector3 lMin = Memory::read<Vector3>(localCtx + CTX_BOUNDS_MIN);
            Vector3 lInv = Memory::read<Vector3>(localCtx + CTX_BOUNDS_INVSIZE);

            float lu = (worldX - lMin.x) * lInv.x;
            float lv = (worldZ - lMin.z) * lInv.z;

            // Only sample if the world position falls inside this baked region.
            if (lu >= 0.f && lu <= 1.f && lv >= 0.f && lv <= 1.f)
                localResult = SampleShoreCtx(localCtx, Vector2(lu, lv));
        }
    }

    // Keep whichever grid claims a closer shore (larger .z). Preserves global elsewhere,
    // overlays per-monument harbor vectors inside their bounds.
    return (localResult.z > globalResult.z) ? localResult : globalResult;
}
//
//Vector3 TerrainTexturing::GetCoarseVectorToShore(Vector2 uv) {
//    il2cppArray<quat_t>* shoreVecs = get_shoreVectors();
//    if (!Memory::IsValidCheck(shoreVecs))
//        return Vector3();
//
//    int num = get_shoreMapSize();
//    int num2 = num - 1;
//    float num3 = uv.x * (float)num2;
//    float num4 = uv.y * (float)num2;
//    int num5 = (int)num3;
//    int num6 = (int)num4;
//    float num7 = num3 - (float)num5;
//    float num8 = num4 - (float)num6;
//    num5 = ((num5 >= 0) ? num5 : 0);
//    num6 = ((num6 >= 0) ? num6 : 0);
//    num5 = ((num5 <= num2) ? num5 : num2);
//    num6 = ((num6 <= num2) ? num6 : num2);
//    int num9 = ((num3 < (float)num2) ? 1 : 0);
//    int num10 = ((num4 < (float)num2) ? num : 0);
//    int num11 = num6 * num + num5;
//    int index = num11 + num9;
//    int num12 = num11 + num10;
//    int index2 = num12 + num9;
//
//    if (num11 >= (int)shoreVecs->m_uMaxLength ||
//        index >= (int)shoreVecs->m_uMaxLength ||
//        num12 >= (int)shoreVecs->m_uMaxLength ||
//        index2 >= (int)shoreVecs->m_uMaxLength)
//        return Vector3();
//
//    quat_t xyz = shoreVecs->ReadAt(num11);
//    quat_t xyz2 = shoreVecs->ReadAt(index);
//    quat_t xyz3 = shoreVecs->ReadAt(num12);
//    quat_t xyz4 = shoreVecs->ReadAt(index2);
//
//    Vector3 vector;
//    vector.x = (xyz2.x - xyz.x) * num7 + xyz.x;
//    vector.y = (xyz2.y - xyz.y) * num7 + xyz.y;
//    vector.z = (xyz2.z - xyz.z) * num7 + xyz.z;
//    Vector3 vector2;
//    vector2.x = (xyz4.x - xyz3.x) * num7 + xyz3.x;
//    vector2.y = (xyz4.y - xyz3.y) * num7 + xyz3.y;
//    vector2.z = (xyz4.z - xyz3.z) * num7 + xyz3.z;
//    float x = (vector2.x - vector.x) * num8 + vector.x;
//    float y = (vector2.y - vector.y) * num8 + vector.y;
//    float num13 = (vector2.z - vector.z) * num8 + vector.z;
//    return Vector3(x, y, num13 * get_shoreDistanceScale());
//}

//Vector3 TerrainTexturing::GetCoarseVectorToShore(Vector2 uv) {
//    const NativeArray<vec4_t>* shoreVecs = GetShoreVectors();
//    if (!shoreVecs || !shoreVecs->IsValid())
//        return Vector3();
//
//    int num = get_shoreMapSize();
//    if (num <= 1)
//        return Vector3();
//
//    int num2 = num - 1;
//    float num3 = uv.x * (float)num2;
//    float num4 = uv.y * (float)num2;
//    int num5 = (int)num3;
//    int num6 = (int)num4;
//    float num7 = num3 - (float)num5;
//    float num8 = num4 - (float)num6;
//
//    num5 = (num5 >= 0) ? num5 : 0;
//    num6 = (num6 >= 0) ? num6 : 0;
//    num5 = (num5 <= num2) ? num5 : num2;
//    num6 = (num6 <= num2) ? num6 : num2;
//
//    int num9 = (num3 < (float)num2) ? 1 : 0;
//    int num10 = (num4 < (float)num2) ? num : 0;
//    int num11 = num6 * num + num5;
//    int index = num11 + num9;
//    int num12 = num11 + num10;
//    int index2 = num12 + num9;
//
//    const size_t length = shoreVecs->size;
//    if ((size_t)num11 >= length ||
//        (size_t)index >= length ||
//        (size_t)num12 >= length ||
//        (size_t)index2 >= length)
//        return Vector3();
//
//    vec4_t xyz = shoreVecs->ReadAt(num11);
//    vec4_t xyz2 = shoreVecs->ReadAt(index);
//    vec4_t xyz3 = shoreVecs->ReadAt(num12);
//    vec4_t xyz4 = shoreVecs->ReadAt(index2);
//
//    Vector3 vector;
//    vector.x = (xyz2.x - xyz.x) * num7 + xyz.x;
//    vector.y = (xyz2.y - xyz.y) * num7 + xyz.y;
//    vector.z = (xyz2.z - xyz.z) * num7 + xyz.z;
//
//    Vector3 vector2;
//    vector2.x = (xyz4.x - xyz3.x) * num7 + xyz3.x;
//    vector2.y = (xyz4.y - xyz3.y) * num7 + xyz3.y;
//    vector2.z = (xyz4.z - xyz3.z) * num7 + xyz3.z;
//
//    float x = (vector2.x - vector.x) * num8 + vector.x;
//    float y = (vector2.y - vector.y) * num8 + vector.y;
//    float z = (vector2.z - vector.z) * num8 + vector.z;
//
//    return Vector3(x, y, z * GetShoreDistanceScale());
//}
