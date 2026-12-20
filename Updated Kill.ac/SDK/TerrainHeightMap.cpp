#include "pch.h"
#include "TerrainMeta.h"

static int Index(int res, float normalized)
{
    int num = (int)(normalized * (float)res);
    if (num < 0)
        return 0;
    if (num <= res - 1)
        return num;
    return res - 1;
}

namespace Mathf {
    static int Clamp(int value, int min, int max) {
        if (value < min) return min;
        if (value > max) return max;
        return value;
    }
    
    static int Min(int a, int b) {
        return a < b ? a : b;
    }
    
    static float Lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }
    
    static float Max(float a, float b) {
        return a > b ? a : b;
    }
}

float TerrainHeightMap::GetHeight(Vector3 worldPos)
{
    TerrainMeta* meta = TerrainMeta::GetTerrainMeta();
    if (!Memory::IsValidCheck(meta))
        return 0.0f;
    
    return meta->get_Position().y + this->GetHeight01(worldPos) * meta->get_Size().y;
}

float TerrainHeightMap::GetHeight(float normX, float normZ)
{
    TerrainMeta* meta = TerrainMeta::GetTerrainMeta();
    if (!Memory::IsValidCheck(meta))
        return 0.0f;
    
    return meta->get_Position().y + this->GetHeight01(normX, normZ) * meta->get_Size().y;
}

float TerrainHeightMap::GetHeight01(Vector3 worldPos)
{
    float normX = TerrainMeta::NormalizeX(worldPos.x);
    float normZ = TerrainMeta::NormalizeZ(worldPos.z);
    return this->GetHeight01(normX, normZ);
}

float TerrainHeightMap::GetHeight01(float normX, float normZ)
{
    int num = this->get_res() - 1;
    float num2 = normX * (float)num;
    float num3 = normZ * (float)num;
    int num4 = Mathf::Clamp((int)num2, 0, num);
    int num5 = Mathf::Clamp((int)num3, 0, num);
    int x = Mathf::Min(num4 + 1, num);
    int z = Mathf::Min(num5 + 1, num);
    float height = this->GetHeight01(num4, num5);
    float height2 = this->GetHeight01(x, num5);
    float height3 = this->GetHeight01(num4, z);
    float height4 = this->GetHeight01(x, z);
    float t = num2 - (float)num4;
    float t2 = num3 - (float)num5;
    float a = Mathf::Lerp(height, height2, t);
    float b = Mathf::Lerp(height3, height4, t);
    return Mathf::Lerp(a, b, t2);
}

float TerrainHeightMap::GetHeight01(int x, int z)
{
    NativeArray<short>* srcArray = GetSrc();
    if (!Memory::IsValidCheck(srcArray) || !Memory::IsValidCheck(srcArray->m_Buffer))
        return 0.0f;
    
    int index = z * this->get_res() + x;
    return SHORT_TO_FLOAT(srcArray->m_Buffer[index]);
}

Vector3 TerrainHeightMap::GetNormal(int x, int z)
{
    int max = this->get_res() - 1;
    int x2 = Mathf::Clamp(x - 1, 0, max);
    int z2 = Mathf::Clamp(z - 1, 0, max);
    int x3 = Mathf::Clamp(x + 1, 0, max);
    int z3 = Mathf::Clamp(z + 1, 0, max);
    float num = (this->GetHeight01(x3, z2) - this->GetHeight01(x2, z2)) * 0.5f;
    float num2 = (this->GetHeight01(x2, z3) - this->GetHeight01(x2, z2)) * 0.5f;
    Vector3 result(-num, this->get_normY(), -num2);
    return result.Normalized();
}

Vector3 TerrainHeightMap::GetNormal(float normX, float normZ)
{
    int num = this->get_res() - 1;
    float num2 = normX * (float)num;
    float num3 = normZ * (float)num;
    int num4 = Mathf::Clamp((int)num2, 0, num);
    int num5 = Mathf::Clamp((int)num3, 0, num);
    int x = Mathf::Min(num4 + 1, num);
    int z = Mathf::Min(num5 + 1, num);
    Vector3 normal = this->GetNormal(num4, num5);
    Vector3 normal2 = this->GetNormal(x, num5);
    Vector3 normal3 = this->GetNormal(num4, z);
    Vector3 normal4 = this->GetNormal(x, z);
    float t = num2 - (float)num4;
    float t2 = num3 - (float)num5;
    
    // Linear interpolation (spherical interpolation approximation)
    Vector3 a;
    a.x = normal.x + (normal2.x - normal.x) * t;
    a.y = normal.y + (normal2.y - normal.y) * t;
    a.z = normal.z + (normal2.z - normal.z) * t;
    
    Vector3 b;
    b.x = normal3.x + (normal4.x - normal3.x) * t;
    b.y = normal3.y + (normal4.y - normal3.y) * t;
    b.z = normal3.z + (normal4.z - normal3.z) * t;
    
    Vector3 c;
    c.x = a.x + (b.x - a.x) * t2;
    c.y = a.y + (b.y - a.y) * t2;
    c.z = a.z + (b.z - a.z) * t2;
    
    return c.Normalized();
}
