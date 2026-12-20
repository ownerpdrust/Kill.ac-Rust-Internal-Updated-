#include "pch.h"

TerrainMeta* TerrainMeta::static_fields = nullptr;

TerrainMeta* TerrainMeta::GetTerrainMeta()
{
    if (static_fields)
        return static_fields;

    // the class by its current address: its name is obfuscated
    const uintptr_t kl = Memory::read<uintptr_t>(m_game_assembly + Offsets::Field::TerrainMeta_TypeInfo);

    if (!Memory::IsValidCheck((void*)kl))
        return nullptr;

    static_fields = Memory::read<TerrainMeta*>(kl + Offsets::Field::TerrainMeta_staticFields);
    if (!Memory::IsValidCheck(static_fields))
        return nullptr;

    return static_fields;
}

float TerrainMeta::NormalizeX(float x)
{
    TerrainMeta* meta = GetTerrainMeta();
    if (!Memory::IsValidCheck(meta))
        return 0.0f;
    
    return (x - meta->get_Position().x) * meta->get_OneOverSize().x;
}

float TerrainMeta::NormalizeY(float y)
{
    TerrainMeta* meta = GetTerrainMeta();
    if (!Memory::IsValidCheck(meta))
        return 0.0f;
    
    return (y - meta->get_Position().y) * meta->get_OneOverSize().y;
}

float TerrainMeta::NormalizeZ(float z)
{
    TerrainMeta* meta = GetTerrainMeta();
    if (!Memory::IsValidCheck(meta))
        return 0.0f;
    
    return (z - meta->get_Position().z) * meta->get_OneOverSize().z;
}

std::string TerrainMeta::GetGridFromPosTest(Vector3 pos)
{
    TerrainMeta* Meta = GetTerrainMeta();

    if (!Memory::IsValidCheck((void*)Meta))
        return _("");

    Vector3 get_Size = Meta->get_Size();

    char letter = 'A';
    auto world_size = get_Size.x;

//    auto world_size = World_Static::get_Size();

    int x = std::floor((float)((pos.x + (world_size / 2)) / 146.3f));
    x = x % 26;
    float z = (std::floor(world_size / 146.3f)) - std::floor((pos.z + (world_size / 2)) / 146.3f);
    letter = (char)(letter + x);
    z -= 1;
    if (z < 0)
        return _("");

    return std::string(1, letter) + std::to_string((int)z);
}
