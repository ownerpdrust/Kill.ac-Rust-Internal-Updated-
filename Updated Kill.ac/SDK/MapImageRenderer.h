#pragma once
class Texture2D;
class MapImageConfig;

struct MapImageConfig {
    vec4_t StartColor;
    vec4_t WaterColor;
    vec4_t GravelColor;
    vec4_t DirtColor;
    vec4_t SandColor;
    vec4_t GrassColor;
    vec4_t ForestColor;
    vec4_t RockColor;
    vec4_t SnowColor;
    vec4_t PebbleColor;
    vec4_t OffShoreColor;
    Vector3 SunDirection;
    float SunPower;
    float Brightness;
    float Contrast;
    float Scale;
    float MaxDepth;
    int WorldSize;
    int OceanMargin;
    float* ImageSize;
};

class MapImageRenderer {
public:
    static Texture2D* Render(MapImageConfig* config);
    static MapImageConfig DefaultConfig;
};

