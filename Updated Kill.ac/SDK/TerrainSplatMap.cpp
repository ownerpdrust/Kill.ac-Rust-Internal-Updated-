#include "pch.h"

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
}

float TerrainSplatMap::GetSplat(float normX, float normZ, int mask)
{
    int num = this->get_res() - 1;
    float num2 = normX * (float)num;
    float num3 = normZ * (float)num;
    int num4 = Mathf::Clamp((int)num2, 0, num);
    int num5 = Mathf::Clamp((int)num3, 0, num);
    int x = Mathf::Min(num4 + 1, num);
    int z = Mathf::Min(num5 + 1, num);
    float a = Mathf::Lerp(this->GetSplat_PowerOfTwo(num4, num5, mask), this->GetSplat_PowerOfTwo(x, num5, mask), num2 - (float)num4);
    float b = Mathf::Lerp(this->GetSplat_PowerOfTwo(num4, z, mask), this->GetSplat_PowerOfTwo(x, z, mask), num2 - (float)num4);
    return Mathf::Lerp(a, b, num3 - (float)num5);
}

float TerrainSplatMap::GetSplat_PowerOfTwo(int x, int z, int mask)
{
    NativeArray<unsigned char>* srcArray = GetSrc();
    if (!Memory::IsValidCheck(srcArray) || !Memory::IsValidCheck(srcArray->m_Buffer))
        return 0.0f;
    
    int index = (mask * this->get_res() + z) * this->get_res() + x;
    return BYTE_TO_FLOAT(srcArray->m_Buffer[index]);
}
