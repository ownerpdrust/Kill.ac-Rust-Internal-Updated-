#pragma once

struct MapData
{
	std::string Name;
	float Scale;
	ImVec2 Offset;
};

namespace FloatingSection
{
	extern void BeginSection(std::string name, bool open = true, ImVec2 pos = ImVec2(0, 0), ImVec2 size = ImVec2(0, 0), bool pin = false, ImVec2 offset = ImVec2(5, 40), bool allow_resize = false, bool transparent = false);
	extern void BeginSection(std::string name, bool open, ImVec2* pos, ImVec2 size = ImVec2(0, 0), bool pin = false, ImVec2 offset = ImVec2(5, 40), bool allow_resize = false, bool transparent = false, bool change_size = false);
	extern void Text(std::string text, ImColor color);
	extern void EndSection();
}


namespace MapRadar
{
	ImVec2 GetMapPosition(Vector3 worldPos);
	void HandleGoTo();
	void DrawMap(ImTextureID mapTexture, float width, float height);

	extern int mapSize;
	extern  int mapSeed;
	void OnRequestMap();
	void DrawMinimap();
	void DrawRadar();
	void Map();
	void HandleMapInput(ImTextureID mapTexture, float mapWidth, float mapHeight);
	extern ImVec2 mapOffset;
	extern float mapZoom;
	extern void Goto(Vector3 WorldPos);
	extern bool ReloadMap;
	extern bool ReloadCorruptedMap;
	extern bool CentreRadar;
}