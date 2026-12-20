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

int TerrainTopologyMap::GetTopology(float normX, float normZ, float radius, int stopAt)
{
    TerrainMeta* meta = TerrainMeta::GetTerrainMeta();
    if (!Memory::IsValidCheck(meta))
        return 0;
    
    int num = 0;
    float num2 = meta->get_OneOverSize().x * radius;
    float num3 = radius * radius;
    const int res = this->get_res();
    int num4 = Index(res, normX);
    int num5 = Index(res, normZ);
    int num6 = Index(res, normX - num2);
    int num7 = Index(res, normX + num2);
    int num8 = Index(res, normZ - num2);
    int num9 = Index(res, normZ + num2);
    
    NativeArray<int>* srcArray = GetSrc();
    if (!Memory::IsValidCheck(srcArray) || !Memory::IsValidCheck(srcArray->m_Buffer))
        return 0;
    const int* cells = srcArray->m_Buffer;
    
    for (int i = num8; i <= num9; i++)
    {
        int num10 = i - num5;
        int num11 = num10 * num10;
        for (int j = num6; j <= num7; j++)
        {
            int num12 = j - num4;
            if ((float)(num12 * num12 + num11) <= num3)
            {
                num |= cells[i * res + j];
                if (num & stopAt)
                    return num;
            }
        }
    }
    return num;
}
