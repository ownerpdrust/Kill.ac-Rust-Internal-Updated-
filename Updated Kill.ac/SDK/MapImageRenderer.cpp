#include "pch.h"
#include "TerrainMeta.h"
#include "TerrainHeightMap.h"
#include "TerrainSplatMap.h"
#include "TerrainTopologyMap.h"
#include "TerrainTexturing.h"

// Helper functions
static vec4_t Lerp(vec4_t a, vec4_t b, float t) {
    t = std::max(0.f, std::min(1.f, t));
    return vec4_t(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

static int FloorfToIntPos(float f) {
    return (int)f;
}

static int RoundfToIntPos(float f) {
    return FloorfToIntPos(f + 0.5f);
}

static int NormalizedToByte(float f) {
    f = std::max(f, 0.f);
    f = std::min(f, 1.f);
    return RoundfToIntPos(f * 255.f);
}

namespace Mathf {
    static float Clamp(float value, float min, float max) {
        if (value < min) return min;
        if (value > max) return max;
        return value;
    }
    
    static float Max(float a, float b) {
        return a > b ? a : b;
    }
}

MapImageConfig MapImageRenderer::DefaultConfig = {
    .StartColor = { 0.2863f, 0.2706f, 0.2471f, 1.f },
    .WaterColor = { 0.1694f, 0.3176f, 0.362f, 1.f },
    .GravelColor = { 0.25f, 0.2434f, 0.2204f, 1.f },
    .DirtColor = { 0.6f, 0.4796f, 0.33f, 1.f },
    .SandColor = { 0.7f, 0.6597f, 0.5277f, 1.f },
    .GrassColor = { 0.3549f, 0.37f, 0.2035f, 1.f },
    .ForestColor = { 0.2484f, 0.3f, 0.0703f, 1.f },
    .RockColor = { 0.4f, 0.3938f, 0.3752f, 1.f },
    .SnowColor = { 0.8627f, 0.9294f, 0.9412f, 1.f },
    .PebbleColor = { 0.1373f, 0.2784f, 0.2762f, 1.f },
    .OffShoreColor = { 0.0409f, 0.2206f, 0.2745f, 1.f },
    .SunDirection = { 0.25f, 0.75f, 0.62f },
    .SunPower = 0.65f,
    .Brightness = 0.995f,
    .Contrast = 0.755f,
    .Scale = 1.5f,            // 1.0 -> 1.5: ~2.25x pixel count, smoother near-shore transitions
    .MaxDepth = 50.f,
    .WorldSize = 4000,
    .OceanMargin = 500,
    .ImageSize = nullptr
};

Texture2D* MapImageRenderer::Render(MapImageConfig* config)
{

    if (!config) {
        return nullptr;
    }

    TerrainMeta* meta = TerrainMeta::GetTerrainMeta();
    if (!Memory::IsValidCheck(meta)) {
        return nullptr;
    }

    TerrainTexturing* texturing = meta->get_Texturing();
    if (!Memory::IsValidCheck(texturing)) {
        return nullptr;
    }

    TerrainHeightMap* heightMap = meta->get_HeightMap();
    if (!Memory::IsValidCheck(heightMap)) {
        return nullptr;
    }
    NativeArray<short>* heightMapSrc = heightMap->GetSrc();
    if (!Memory::IsValidCheck(heightMapSrc)) {
        return nullptr;
    }
    if (!Memory::IsValidCheck(heightMapSrc->m_Buffer)) {
        return nullptr;
    }

    TerrainSplatMap* splatMap = meta->get_SplatMap();
    if (!Memory::IsValidCheck(splatMap)) {
        return nullptr;
    }
    NativeArray<unsigned char>* splatMapSrc = splatMap->GetSrc();
    if (!Memory::IsValidCheck(splatMapSrc) || !Memory::IsValidCheck(splatMapSrc->m_Buffer)) {
        return nullptr;
    }

    TerrainTopologyMap* topologyMap = meta->get_TopologyMap();
    if (!Memory::IsValidCheck(topologyMap)) {
        return nullptr;
    }
    NativeArray<int>* topologyMapSrc = topologyMap->GetSrc();
    if (!Memory::IsValidCheck(topologyMapSrc) || !Memory::IsValidCheck(topologyMapSrc->m_Buffer)) {
        return nullptr;
    }

    int resolution = (int)((float)config->WorldSize * config->Scale);
    if (resolution <= 0) {
        return nullptr;
    }
    float inverseResolution = 1.f / (float)resolution;

    int width = resolution + config->OceanMargin * 2;
    int height = resolution + config->OceanMargin * 2;


    if (config->ImageSize)
        *config->ImageSize = (float)config->WorldSize
                           + 2.f * (float)config->OceanMargin / config->Scale;

    // Create Unity Texture2D
    Texture2D* texture = Texture2D::New2(width, height);
    if (!texture) {
        return nullptr;
    }

    // Pin the texture to prevent GC
    static uintptr_t textureGCHandle = 0;
    texture = (Texture2D*)UnsafeUtility::PinGCObjectAndGetAddress(texture, &textureGCHandle);

    if (!texture) {
        return nullptr;
    }

    // Get writable texture data
    auto textureData = texture->GetRawTextureData_byte();
    if (!Memory::IsValidCheck((void*)textureData.ptr)) {
        return nullptr;
    }

    int stride = width * 4; // RGBA = 4 bytes per pixel

    // the loop only reads terrain memory and writes its own row, with no calls into Unity,
    // so the rows are shared out over every core. Interleaved: water and land cost differently
    const int workers = static_cast<int>(std::max<DWORD>(1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
    auto renderRows = [&](int first)
    {
        for (int y = first; y < height; y += workers) {
            int cy = y - config->OceanMargin;
            float y2 = (float)cy * inverseResolution;
            int w = resolution + config->OceanMargin;
    
            for (int cx = -config->OceanMargin; cx < w; cx++) {
                float x2 = (float)cx * inverseResolution;
                float currentHeight = heightMap->GetHeight(x2, y2);
    
                vec4_t startColor = config->StartColor;
                Vector3 shoreVector = texturing->GetCoarseVectorToShore(Vector2(x2, y2));
    
                startColor = Lerp(startColor, config->GravelColor, splatMap->GetSplat(x2, y2, 7) * config->GravelColor.w);
                startColor = Lerp(startColor, config->PebbleColor, splatMap->GetSplat(x2, y2, 6) * config->PebbleColor.w);
                startColor = Lerp(startColor, config->RockColor, splatMap->GetSplat(x2, y2, 3) * config->RockColor.w);
                startColor = Lerp(startColor, config->DirtColor, splatMap->GetSplat(x2, y2, 0) * config->DirtColor.w);
                startColor = Lerp(startColor, config->GrassColor, splatMap->GetSplat(x2, y2, 4) * config->GrassColor.w);
                startColor = Lerp(startColor, config->ForestColor, splatMap->GetSplat(x2, y2, 5) * config->ForestColor.w);
                startColor = Lerp(startColor, config->SandColor, splatMap->GetSplat(x2, y2, 2) * config->SandColor.w);
                startColor = Lerp(startColor, config->SnowColor, splatMap->GetSplat(x2, y2, 1) * config->SnowColor.w);
    
                float num3 = 0.f;
                if (shoreVector.z > 0.f) {
                    num3 = 0.f - currentHeight;
                    if (num3 <= 0.f || !(topologyMap->GetTopology(x2, y2, 16.f, 0x180) & 0x180)) {
                        num3 = Mathf::Max(num3, 0.1f * shoreVector.z);
                    }
                }
    
                if (num3 > 0.f) {
                    startColor = Lerp(startColor, config->WaterColor, Mathf::Clamp(0.5f + num3 / 5.f, 0.f, 1.f));
                    startColor = Lerp(startColor, config->OffShoreColor, Mathf::Clamp(num3 / config->MaxDepth, 0.f, 1.f));
                }
                else {
                    float num2 = Mathf::Max(heightMap->GetNormal(x2, y2).Dot(config->SunDirection), 0.f);
    
                    float imm0 = num2 - 0.5f;
                    float imm1 = imm0 * config->SunPower;
                    vec4_t imm2 = vec4_t(startColor.x * imm1, startColor.y * imm1, startColor.z * imm1, startColor.w * imm1);
    
                    startColor = vec4_t(startColor.x + imm2.x, startColor.y + imm2.y, startColor.z + imm2.z, startColor.w + imm2.w);
    
                    vec4_t imm3 = vec4_t(startColor.x - 0.5f, startColor.y - 0.5f, startColor.z - 0.5f, startColor.z - 0.5f);
                    vec4_t imm4 = vec4_t(imm3.x * config->Contrast, imm3.y * config->Contrast, imm3.z * config->Contrast, imm3.w * config->Contrast);
    
                    startColor = vec4_t(imm4.x + 0.5f, imm4.y + 0.5f, imm4.z + 0.5f, imm4.w + 0.5f);
                }
    
                startColor = startColor * config->Brightness;
    
                int xi = cx + config->OceanMargin;
                int yi = cy + config->OceanMargin;
    
                // Unity textures are flipped vertically, so flip Y coordinate
                int flippedY = (height - 1) - yi;
                uint8_t* pixel = (uint8_t*)(textureData.ptr + (flippedY * stride) + (xi * 4));
    
                pixel[0] = NormalizedToByte(startColor.x); // R
                pixel[1] = NormalizedToByte(startColor.y); // G
                pixel[2] = NormalizedToByte(startColor.z); // B
                pixel[3] = NormalizedToByte(1.f);          // A
            }
}
    };

    // Windows threads: this build has no C runtime thread support for std::thread
    struct Job { decltype(renderRows)* render; int first; };
    const LPTHREAD_START_ROUTINE run = [](LPVOID argument) -> DWORD
    {
        const Job* job = static_cast<const Job*>(argument);
        (*job->render)(job->first);
        return 0;
    };

    std::vector<Job> jobs(workers);
    std::vector<HANDLE> threads(workers, nullptr);
    for (int i = 0; i < workers; i++)
    {
        jobs[i] = { &renderRows, i };
        threads[i] = CreateThread(nullptr, 0, run, &jobs[i], 0, nullptr);
    }
    bool failed = false;
    for (int i = 0; i < workers; i++)
    {
        if (!threads[i])
        {
            failed = true;
            continue;
        }
        WaitForSingleObject(threads[i], INFINITE);
        CloseHandle(threads[i]);
    }

    if (failed) {
        return nullptr;
    }

    const int pixelCount = width * height;

    // Apply changes to texture. updateMipmaps=true so the chain is uploaded if one exists;
    // Texture2D::New2 doesn't allocate mips, so this is essentially a no-op until the ctor
    // is extended -- harmless, and lets the filter mode below pick the best level Unity has.
    texture->Apply(true, false);
    texture->set_filterMode(2); // Trilinear (falls back to bilinear when there's no mip chain)


    return texture;
}
