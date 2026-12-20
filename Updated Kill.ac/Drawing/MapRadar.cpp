#include "pch.h"
#include "../SDK/MapImageRenderer.h"
#include "../SDK/World_Static.h"
bool was_dragging = false;

namespace Colors
{
	//White Theme
	/*ImColor grayText = ImColor(58, 58, 59, 255);
	ImColor whiteText = ImColor(98, 98, 99, 255);

	ImColor mainWindowBackground = ImColor(222, 222, 222, 255); //the feature background
	ImColor mainHeaderBackground = ImColor(189, 189, 189, 255); //nav
	ImColor mainSidebarBackground = ImColor(233, 233, 233, 255); //sidebar
	ImColor mainSidebarBackground2 = ImColor(200, 200, 200, 255); //config
	ImColor mainSidebarClockBackground = ImColor(210, 210, 210, 255);*/

	//dark theme
	//Text
	ImColor grayText = ImColor(196, 196, 196, 255);
	ImColor whiteText = ImColor(225, 225, 225, 255);

	//MainWindow
	ImColor mainWindowBackground = ImColor(26, 26, 38, 255);
	ImColor mainHeaderBackground = ImColor(15, 15, 26, 255);
	ImColor mainSidebarBackground = ImColor(19, 19, 28, 255);
	ImColor mainSidebarBackground2 = ImColor(22, 22, 31, 255);
	ImColor mainSidebarClockBackground = ImColor(6, 6, 10, 255);

	//Sidebar Userprofile
	ImColor userConnected = ImColor(68, 255, 59, 255);
	ImColor userDisconnected = ImColor(250, 37, 59, 255);
	ImColor userTag = ImColor(115, 115, 115, 255);

	//Sidebar button
	ImColor sidebarBackground = ImColor(6, 6, 10, 130);
	ImColor sidebarBackgroundBar = ImColor(70, 205, 250, 130);
	ImColor sidebarIcon = ImColor(94, 255, 176, 130);

	//SideBar rectangles
	ImColor sidebarRect1 = ImColor(56, 255, 159, 100);
	ImColor sidebarRect2 = ImColor(5, 156, 82, 100);
	ImColor sidebarRect3 = ImColor(76, 76, 107, 100);

	ImColor headerSeperater = ImColor(29, 29, 48, 255); //next to minimize / exit
}
#define ICON_PIN_OUTLINE u8"\uf6df"
#define ICON_PIN u8"\uf65e"

namespace FloatingSection
{
	inline std::unordered_map<std::string, ImGuiWindowFlags> floatingSectionFlags;
	inline std::unordered_map<std::string, bool> floatinSectionPins;
	inline std::unordered_map<std::string, ImVec2> floatinSectionResize;

	void DrawHeader(std::string name, ImVec2 size, float headerHeight, bool pin, bool allow_resize, bool transparent)
	{
		ImDrawList* drawList = ImGui::GetWindowDrawList();
		ImVec2 availableSize = ImGui::GetContentRegionAvail();
		ImVec2 pos = ImGui::GetCursorScreenPos();
		if (ImGui::IsMouseHoveringRect(pos, ImVec2(pos.x + availableSize.x, pos.y + headerHeight)))
		{
			if (!allow_resize)
				floatingSectionFlags[name] = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground;
			else
				floatingSectionFlags[name] = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground;
		}
		else
		{
			if (!allow_resize)
				floatingSectionFlags[name] = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground;
			else
				floatingSectionFlags[name] = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground;
		}
		//2 rects because we wanna have a smooth transition without making the bottom part rounded.
		//Offset by 1 / removeal by 1 for the line around the section
		if (!transparent)
		{
			ImColor background = ImColor(10, 10, 10, 255);
			drawList->AddRectFilled(pos + ImVec2(1.f, 1.f), pos + (availableSize - ImVec2(1.f, 1.f)), background, 5.f);
		}
		else
		{
			drawList->AddRectFilled(pos + ImVec2(1.f, 1.f), pos + ImVec2(availableSize.x, 30.f), Colors::mainWindowBackground, 5.f);
			drawList->AddRect(pos + ImVec2(1.f, 1.f), pos + (availableSize - ImVec2(1.f, 1.f)), Colors::mainWindowBackground, 5.f);
		}
		ImVec2 textSize = ImGui::CalcTextSize(name.c_str());
		drawList->AddText(ImVec2(pos.x + ((size.x / 2) - (textSize.x / 2)), pos.y + ((headerHeight / 2) - (textSize.y / 2))), Colors::whiteText, name.c_str());

		if (pin)
		{
			ImGui::PushFont(fonts::esp);
			float iconSize = ImGui::GetFontSize();
			ImColor pinColor = ImColor(94, 255, 176, 100);
			if (ImGui::IsMouseHoveringRect(ImVec2(pos.x + (size.x - 10.f) - iconSize, pos.y + ((headerHeight / 2) - (iconSize / 2))), ImVec2(pos.x + (size.x - 10.f), pos.y + ((headerHeight / 2) + (iconSize / 2)))))
			{
				pinColor = ImColor(94, 255, 176, 150);
				if (ImGui::IsMouseClicked(ImGuiMouseButton_Left))
					floatinSectionPins[name] = !floatinSectionPins[name];
			}
			if (!floatinSectionPins[name])
				drawList->AddText(ImVec2(pos.x + (size.x - 10.f) - iconSize, pos.y + ((headerHeight / 2) - (iconSize / 2))), pinColor, (char*)ICON_PIN_OUTLINE);
			else
				drawList->AddText(ImVec2(pos.x + (size.x - 10.f) - iconSize, pos.y + ((headerHeight / 2) - (iconSize / 2))), pinColor, (char*)ICON_PIN);
			ImGui::PopFont();
		}

		ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y + headerHeight));
	}

	void Draw(std::string name, ImVec2 size, bool pin, bool allow_resize, bool transparent)
	{

	}

	void BeginSection(std::string name, bool open, ImVec2* pos, ImVec2 size, bool pin, ImVec2 offset, bool allow_resize, bool transparent, bool change_size)
	{
	
	}

	void BeginSection(std::string name, bool open, ImVec2 pos, ImVec2 size, bool pin, ImVec2 offset, bool allow_resize, bool transparent)
	{
		
	}

	void Text(std::string text, ImColor color)
	{
		ImDrawList* drawList = ImGui::GetWindowDrawList();
		ImVec2 pos = ImGui::GetCursorScreenPos();
		ImVec2 size = ImGui::GetContentRegionAvail();
		ImVec2 txtSize = ImGui::CalcTextSize(text.c_str());
		//Draw Text Middle

		drawList->AddText(ImVec2(pos.x + (size.x / 2) - (txtSize.x / 2), pos.y - (txtSize.y / 2)), color, text.c_str());
		ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y + txtSize.y + 3.f));
	}

	void EndSection()
	{
		ImGui::EndChild();
		ImGui::End();
		ImGui::PopStyleColor(4);
	}
}

namespace MapRadar
{
	int mapSize;
	 int mapSeed;
	int width, height, playerWidth, playerHeight;
	ImVec2 mapOffset(0, 0);
	float mapZoom = 1.0f;
	//Woods map info temporarily here
	MapData mapInfo = { "", 1.0f, ImVec2(width / 2, height / 2) };
	bool CentreRadar = true;
}
ImVec2 GetMapDrawOrigin()
{
	ImVec2 sectionPos = ImGui::GetWindowPos();
	ImVec2 contentMin = ImGui::GetWindowContentRegionMin();
	return sectionPos + contentMin;   // TRUE map top-left
}
void MapRadar::DrawMap(ImTextureID mapTexture, float width, float height)
{
	auto drawList = ImGui::GetWindowDrawList();

	ImVec2 origin = GetMapDrawOrigin();            // ← correct origin
	ImVec2 topLeft = origin + mapOffset;

	ImVec2 size = ImVec2(width, height) * mapZoom;
	ImVec2 bottomRight = topLeft + size;

	drawList->AddImage(mapTexture, topLeft, bottomRight);
}

// Handle panning and zooming inside section
void MapRadar::HandleMapInput(ImTextureID mapTexture, float mapWidth, float mapHeight)
{
	ImGuiIO& io = ImGui::GetIO();

	ImVec2 sectionPos = ImGui::GetWindowPos();
	ImVec2 contentMin = ImGui::GetWindowContentRegionMin();
	ImVec2 contentMax = ImGui::GetWindowContentRegionMax();
	ImVec2 topLeft = sectionPos + contentMin;
	ImVec2 bottomRight = sectionPos + contentMax;

	if (ImGui::IsMouseHoveringRect(topLeft, bottomRight) && ImGui::IsWindowFocused())
	{
		ImVec2 mousePos = ImGui::GetMousePos();

		// Zoom around mouse
		ImVec2 mouseOffset = ImVec2((mousePos.x - topLeft.x - mapOffset.x) / (mapWidth * mapZoom),
			(mousePos.y - topLeft.y - mapOffset.y) / (mapHeight * mapZoom));
		float newZoom = mapZoom * (1.0f + io.MouseWheel * 0.1f);

		mapOffset.x -= (mapWidth * newZoom * mouseOffset.x) - (mapWidth * mapZoom * mouseOffset.x);
		mapOffset.y -= (mapHeight * newZoom * mouseOffset.y) - (mapHeight * mapZoom * mouseOffset.y);

		mapZoom = newZoom;

		// Dragging
		if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
		{
			ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeAll);
			was_dragging = true;
			mapOffset.x += io.MouseDelta.x;
			mapOffset.y += io.MouseDelta.y;
		}
		else if (was_dragging)
		{
			ImGui::SetMouseCursor(ImGuiMouseCursor_Arrow);
			was_dragging = false;
			CentreRadar = false;
		}
	}

	// Draw map at updated position
	DrawMap(mapTexture, mapWidth, mapHeight);
}
std::vector<Vector3> gotoPoints;

void MapRadar::Goto(Vector3 WorldPos)
{
	gotoPoints.push_back(WorldPos);
}

void MapRadar::HandleGoTo()
{
	if (gotoPoints.empty())
		return;
	Vector3 WorldPos = gotoPoints[0];
	ImVec2 pos = ImGui::GetCursorScreenPos();

	ImVec2 targetScreenPos = ImVec2(
		pos.x + (WorldPos.x * mapInfo.Scale * mapZoom) + (mapInfo.Offset.x * mapZoom) + mapOffset.x,
		pos.y - (WorldPos.z * mapInfo.Scale * mapZoom) + (mapInfo.Offset.y * mapZoom) + mapOffset.y
	);

	ImVec2 screenCenter = ImVec2(pos.x + ImGui::GetContentRegionAvail().x / 2, pos.y + ImGui::GetContentRegionAvail().y / 2);
	ImVec2 diff = screenCenter - targetScreenPos;
	mapOffset = ImLerp(mapOffset, mapOffset + diff, 0.1);
	// printf ImLerp(mapOffset, mapOffset + diff, 0.1);
	//printf("MapOffset: %f %f\n", mapOffset.x, mapOffset.y);
	if (std::abs(diff.x) < 1 && std::abs(diff.y) < 1)
		gotoPoints.erase(gotoPoints.begin());
}
ImVec2 MapRadar::GetMapPosition(Vector3 worldPos)
{
	ImVec2 origin = GetMapDrawOrigin();            // same origin as DrawMap()
	ImVec2 topLeft = origin + mapOffset;

	// Center of the map
	ImVec2 mapCenter = ImVec2(
		topLeft.x + mapInfo.Offset.x * mapZoom,
		topLeft.y + mapInfo.Offset.y * mapZoom
	);

	// Convert world → map
	return ImVec2(
		mapCenter.x + worldPos.x * mapInfo.Scale * mapZoom,
		mapCenter.y - worldPos.z * mapInfo.Scale * mapZoom
	);
}
void DrawPlayerIcon(ImDrawList* DrawList, BasePlayer* player, ImVec2 Pos)
{
	if (!Memory::IsValidCheck(player))
		return;


	quat_t rotation;
	//if (player->GetClass() == BaseLocalPlayer.load()->GetClass())
	//	rotation = BaseLocalPlayer.load()->GetEyeAngles();
	//else
	rotation = player->GetEyes()->get__bodyRotation();

	float yaw = (atan2(-2 * (rotation.x * rotation.z - rotation.w * rotation.y), rotation.w * rotation.w - rotation.x * rotation.x - rotation.y * rotation.y + rotation.z * rotation.z)) * (180 / 3.14159265358979323846f);
	float deg = yaw - 90;

	const float iconScale = 0.35f;
	float innerCircleRadius = iconScale * 20 * MapRadar::mapZoom;

	DrawList->AddCircle(Pos, innerCircleRadius + 1, ImColor(0, 0, 0, 255), 12, 1.0f);
	DrawList->AddCircleFilled(Pos, innerCircleRadius, ImColor(255,255,255,255));
}

void Drawww()
{
	ImDrawList* drawList = ImGui::GetWindowDrawList();
	Vector3 localplayerpos = Core::LocalPlayer == nullptr ? Vector3::Zero() : Core::LocalPlayer->GetTransform()->GetPosition();

	for (const auto& playerCache : Cache::players)
	{
		const auto& player = playerCache.entity;
		if (!Memory::IsValidCheck(player))
			continue;

		if (player->IsDead() || player->IsSleeping())
			continue;

		if (player->GetTransform()->GetPosition() == Vector3())
			continue;

		ImVec2 playerPos = MapRadar::GetMapPosition(player->GetTransform()->GetPosition());


		bool above = false;
		if (player->GetTransform()->GetPosition().y > localplayerpos.y)
			above = true;

		int difference = above ? (int)(player->GetTransform()->GetPosition().y - localplayerpos.y) : (int)(localplayerpos.y - player->GetTransform()->GetPosition().y);
		if (difference > 100.f)
			continue;

		std::string ydistance = difference > 10 ? (100.f ? (above ? _("(+") + std::to_string(difference) + _(")") : "(-" + std::to_string(difference) + _(")")) : "") : "";

		DrawPlayerIcon(drawList, player, playerPos);
	}
}

void MapRadar::Map()
{
	ImDrawList* drawList = ImGui::GetWindowDrawList();
	int mapsize = Core::MapTexture ? width : (int)(((int)mapSize + 1000));
	HandleMapInput(Core::MapTexture, mapsize, mapsize);

	// HandleGoTo();

	if (Core::LocalPlayer != nullptr && Core::LocalPlayer->GetTransform()->GetPosition() != Vector3::Zero())
	{
		// if (CentreRadar == true)
		// {
		//	gotoPoints.clear();
		//	gotoPoints.push_back(Core::LocalPlayer->GetTransform()->GetPosition());
		// }

		Drawww();
	}
}

__forceinline double InCubic(const double t)
{
	return t * t * t;
}
ImVec2 ToImVec2(Vector2 vec)
{
	return ImVec2(vec.x, vec.y);
}

ImVec2 GetTextSize(const char* text)
{
	return ImGui::GetFont()->CalcTextSizeA(13.f, FLT_MAX, 0, text);
}

void RenderTextCenterVH(Vector2 centerPos, const char* str, ImColor color = ImColor(255, 255, 255),
	ImColor outlineColor = ImColor(0, 0, 0))
{
	if (!str)
		return;

	const ImVec2 textSize = GetTextSize(str);
	const ImVec2 screenPos = ImVec2(centerPos.x - textSize.x / 2.f, centerPos.y - textSize.y / 2.f);
	Renderer::RenderTextOutline(screenPos, color, outlineColor, str);
}

void MapRadar::DrawRadar()
{
	if (!Core::IsConnected)
		return;

	if (!Memory::IsValidCheck(Core::LocalPlayer))
		return;

	if (!Settings::Radar::Enabled)
		return;

	static ImVec2 radarPos = ImVec2(Screen::GetWidth() - 175.f, 25.f);
	static bool radarDragging = false;
	static ImVec2 dragOffset = ImVec2(0, 0);

	float radarSize = Settings::Radar::RadarSize;

	// ───────────────────────────────────────────────
	// REMOVED: scanAngle / pulse effects (sweep line)
	// ───────────────────────────────────────────────

	ImGuiIO& io = ImGui::GetIO();
	auto* dl = ImGui::GetBackgroundDrawList();
	ImVec2 mousePos = io.MousePos;

	static ImTextureID noiseTex = nullptr;
	if (!noiseTex)
	{
		const int N = 64;
		unsigned char* pixels = new unsigned char[N * N];
		for (int i = 0; i < N * N; i++)
			pixels[i] = rand() % 255;

		ImGuiIO& io = ImGui::GetIO();
		unsigned char* atlasPixels;
		int w, h;
		io.Fonts->GetTexDataAsRGBA32(&atlasPixels, &w, &h);

		noiseTex = io.Fonts->TexID;
		delete[] pixels;
	}

	// ───────────────────────────────────────────────
	// Drag Window (unchanged)
	// ───────────────────────────────────────────────
	ImGui::SetNextWindowPos(radarPos, ImGuiCond_Always);
	ImGui::Begin(_("##RadarWindowDrag"), nullptr,
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_NoBackground |
		ImGuiWindowFlags_AlwaysAutoResize);

	ImGui::InvisibleButton("##RadarDragBtn", ImVec2(radarSize, radarSize));
	bool itemActive = ImGui::IsItemActive();
	bool mouseDown = ImGui::IsMouseDown(ImGuiMouseButton_Left);

	if (itemActive && mouseDown)
	{
		if (!radarDragging)
		{
			radarDragging = true;
			dragOffset = ImVec2(mousePos.x - radarPos.x, mousePos.y - radarPos.y);
		}
	}

	if (!mouseDown)
		radarDragging = false;

	if (radarDragging)
	{
		radarPos.x = mousePos.x - dragOffset.x;
		radarPos.y = mousePos.y - dragOffset.y;

		radarPos.x = std::clamp(radarPos.x, 0.0f, Screen::GetWidth() - radarSize);
		radarPos.y = std::clamp(radarPos.y, 0.0f, Screen::GetHeight() - radarSize);
	}

	ImGui::End();

	// ───────────────────────────────────────────────
	// Geometry
	// ───────────────────────────────────────────────
	ImVec2 radarMin = radarPos;
	ImVec2 radarMax = ImVec2(radarPos.x + radarSize, radarPos.y + radarSize);
	ImVec2 radarCenter = ImVec2(radarPos.x + radarSize * 0.5f, radarPos.y + radarSize * 0.5f);

	// ───────────────────────────────────────────────
	// Colors
	// ───────────────────────────────────────────────
	ImColor bgColor = ImColor(30, 30, 34, 210);
	ImColor borderColor = ImColor(70, 70, 76, 220);
	ImColor gridCol = ImColor(55, 55, 60, 110);

	// ───────────────────────────────────────────────
	// Background + Border
	// ───────────────────────────────────────────────
	dl->AddRectFilled(radarMin, radarMax, bgColor, 8.0f);
	dl->AddRect(radarMin, radarMax, borderColor, 8.0f, 0, 2.0f);

	// Subtle 3x3 grid
	float gridStep = radarSize / 3.f;
	for (int i = 1; i < 3; ++i)
	{
		float gx = radarPos.x + gridStep * i;
		float gy = radarPos.y + gridStep * i;
		dl->AddLine(ImVec2(gx, radarPos.y), ImVec2(gx, radarPos.y + radarSize), gridCol, 1.0f);
		dl->AddLine(ImVec2(radarPos.x, gy), ImVec2(radarPos.x + radarSize, gy), gridCol, 1.0f);
	}

	// ───────────────────────────────────────────────
	// Border glow
	// ───────────────────────────────────────────────
	for (int i = 1; i <= 10; ++i)
	{
		float alpha = std::max(0.f, 45.f - i * 3.f);
		dl->AddRect(
			ImVec2(radarMin.x - i, radarMin.y - i),
			ImVec2(radarMax.x + i, radarMax.y + i),
			ImColor(180, 200, 220, (int)alpha),
			10.0f + i, 0, 1.2f
		);
	}

	// ───────────────────────────────────────────────
	// ✔ SWEEP LINE REMOVED COMPLETELY
	// No AddLine(), no rotating cone, no pulses.
	// ───────────────────────────────────────────────
}






class ImageConversion {
public:
	static bool LoadImage_(Texture2D* tex, il2cppArray<unsigned char>* arr)
	{
		using FunctionPointer = bool (*)(Texture2D*, il2cppArray<unsigned char>*);
		static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("ImageConversion"), _("LoadImage"), 2, _(""), _("UnityEngine"))));

		// Generate function information using the function pointer.
		static auto func_info = detail::g_uwd_caller->generate(functionPointer);
		auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, tex, arr);
		unsigned char result = (unsigned char)(aaaaa & 0xFF);

		return result;


		//ILCall(void, void(*)(Texture2D*, il2cppArray<unsigned char>*), "ImageConversion", "LoadImage", 2, "UnityEngine", tex, arr);
	}
};

void MapRadar::OnRequestMap( )
{
	if ( !Core::IsConnected )
		return;

	if ( Core::GetMap )
		return;

	uintptr_t world = Memory::read<uintptr_t>( m_game_assembly + Offsets::World::World_C );
	uintptr_t statik = Memory::read<uintptr_t>( world + 0xb8 );

	int seed = Memory::read<int>( statik + Offsets::World::seed );
	int size = Memory::read<int>( statik + Offsets::World::size );

	mapSeed = seed;
	mapSize = size;

	std::vector< uint8_t > outBytes;
	Core::Assets->SendRequest3( outBytes, seed, size );

	if ( outBytes.size( ) <= 0 )
		return;

	int halfSize = outBytes.size( ) / 2;
	int remainingSize = outBytes.size( ) - halfSize;

	il2cppArray<unsigned char>* arr = ( il2cppArray<unsigned char>* )detail::new_array( il2cpp::FindClass( _( "Byte" ), _( "System" ) ), outBytes.size( ) );

	for ( size_t i = 0; i < halfSize; i++ ) {
		arr->WriteAt( i, outBytes.data( )[ i ] );
	}
	
	for ( size_t i = 0; i < remainingSize; i++ ) {
		arr->WriteAt( halfSize + i, outBytes.data( )[ halfSize + i ] );
	}

	Texture2D* neww = Texture2D::New2( 2, 2 );

	if ( neww ) {
		if ( ImageConversion::LoadImage_( neww, arr ) ) {
			width = neww->GetWidth( );
			height = neww->GetHeight( );
			mapInfo = { "", 1.0f, ImVec2( width / 2, height / 2 ) };

			Core::MapTexture = neww;
		}
	}

	Core::GetMap = true;
}

// the minimap, from Novacaine: the picture is rendered from the terrain, nothing is downloaded
static inline bool RadarEntityAlive(BaseEntity* e)
{
	return Memory::IsValidCheck(e) && Object().IsNativeObjectAlive((Object*)e);
}

struct MMPlayerIndicator {
	Vector2 pos;
	float yaw;
	unsigned int col;
	bool isEnemy;
};

MMPlayerIndicator MMPlayerIndicators[128]{};
uint32_t MMPlayerIndicatorIndex = 0;

Vector2 WorldToMapUV(Vector2 worldPos, Vector2 playerCART, float playerYaw, float mapSize, float zoomFactor) {
	worldPos.y = -worldPos.y;

	auto cart = (worldPos / mapSize) * 2;
	cart = cart - Vector2(playerCART.x, -playerCART.y);
	cart = cart / zoomFactor;
	cart = Vector2(cosf(playerYaw), sinf(playerYaw)) * cart.x + Vector2(-sinf(playerYaw), cosf(playerYaw)) * cart.y;

	auto uv = cart * 0.5f + Vector2(0.5f, 0.5f);
	return uv;
}

ImVec2 CalculateVertex(const ImVec2& center, const ImVec2& apex, float angle) {
	float distance = sqrtf(powf(apex.x - center.x, 2) + powf(apex.y - center.y, 2));
	angle += atan2f(apex.y - center.y, apex.x - center.x);
	return ImVec2(center.x + distance * cosf(angle), center.y + distance * sinf(angle));
}

void DrawFilledCone(ImVec2 center, float radius, float angle, float cone_angle, ImU32 color) {
	constexpr int num_segments = 30;
	float start_angle = angle - cone_angle / 2.f;
	float end_angle = angle + cone_angle / 2.f;
	float start_rad = M_PI * start_angle / 180.f;
	float end_rad = M_PI * end_angle / 180.f;

	ImVec2 points[num_segments + 1];

	for (int i = 0; i < num_segments; ++i) {
		float t = i / static_cast<float>(num_segments);
		float theta = start_rad + t * (end_rad - start_rad);
		points[i].x = center.x + radius * cosf(theta);
		points[i].y = center.y + radius * sinf(theta);
	}
	points[num_segments] = center;

	ImGui::GetBackgroundDrawList()->AddConvexPolyFilled(points, num_segments + 1, color);
}

void AddMMPlayerIndicator(BasePlayer* player, Vector3* position, unsigned int color, bool isEnemy) {
	if (MMPlayerIndicatorIndex > 127)
		return;

	PlayerEyes* eyes = player->GetEyes();
	if (!Memory::IsValidCheck(eyes))
		return;

	Vector3 forward = eyes->BodyForward();

	MMPlayerIndicators[MMPlayerIndicatorIndex++] = MMPlayerIndicator(
		Vector2(position->x, position->z),
		-atan2f(-forward.x, forward.z),
		color,
		isEnemy
	);
}

void MapRadar::DrawMinimap() {
	// Liveness check. Our pointer being non-null doesn't mean the underlying
	// UnityEngine.Object survived — Unity destroys textures on scene unload
	// (server changes, world reload, certain GC sweeps) independently of any
	// GC pin we hold. Using a destroyed texture is what produced
	//   NullReferenceException: Component.get_transform
	//   ArgumentNullException: MaterialPropertyBlock.SetTextureImpl
	// Detect it here, drop the pointer, and queue a rebuild.
	if (Settings::Minimap::ShaderResourceView
		&& !Object().IsNativeObjectAlive((Object*)Settings::Minimap::ShaderResourceView))
	{
		Settings::Minimap::ShaderResourceView = nullptr;
	}

	// Bootstrap: when the toggle is on but we have no texture yet (first run,
	// LateUpdate dropped it when the camera went away, or the liveness check
	// above just dropped a destroyed one), request a build.
	if (Settings::Minimap::Enabled && !Settings::Minimap::ShaderResourceView)
		Settings::Minimap::NeedsCreation = true;

	if (Settings::Minimap::NeedsCreation) {
		Settings::Minimap::ShaderResourceView = nullptr;

		// Don't try to render while the world isn't loaded — MapImageRenderer
		// needs TerrainMeta+heightmap+splatmap which only exist post-load.
		if (!Memory::IsValidCheck(Core::MainCamera))
			return;

		MapImageConfig ImageConfig = MapImageRenderer::DefaultConfig;
		int worldSize = World_Static::get_Size();
		ImageConfig.WorldSize = worldSize;
		ImageConfig.ImageSize = &Settings::Minimap::ImageSize;

		Texture2D* tex = MapImageRenderer::Render(&ImageConfig);

		// Only commit + clear NeedsCreation on a real success. If Render
		// returned null (terrain not ready, etc.) leave the flag set so we
		// try again next frame instead of latching a broken state.
		if (tex && Object().IsNativeObjectAlive((Object*)tex))
		{
			Settings::Minimap::ShaderResourceView = tex;
			Settings::Minimap::NeedsCreation = false;
		}
		else
		{
			return;
		}
	}

	if (!Settings::Minimap::Enabled) {
		return;
	}

	if (!Settings::Minimap::ShaderResourceView ) {
		return;
	}

	static bool setPosition = false;
	if (!setPosition)
	{
		ImGui::SetNextWindowPos(ImVec2(Settings::Minimap::x.value, Settings::Minimap::y.value));
		setPosition = true;
	}

	ImGui::SetNextWindowSize(ImVec2(Settings::Minimap::Size.value, Settings::Minimap::Size.value));
	
	// Only allow dragging when menu is open
	ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoDecoration;
	if (!menu_open)
	{
		windowFlags |= ImGuiWindowFlags_NoMove;
	}
	
	if (ImGui::Begin(_("MinimapWindow"), 0, windowFlags))
	{
		ImVec2 windowPos = ImGui::GetWindowPos();
		Settings::Minimap::x.value = windowPos.x;
		Settings::Minimap::y.value = windowPos.y;

		Vector2 camera = Vector2(Core::cameraPosition.x, Core::cameraPosition.z);
		Vector2 cartesian = (camera / Settings::Minimap::ImageSize) * 2.f;
		Vector2 uv = cartesian * 0.5f + Vector2(0.5f, 0.5f);

		float rotation = Settings::Minimap::Orientation.value == 0 ? 0.f : -Core::cameraYaw;
		float zoom = 1.f / Settings::Minimap::Zoom.value;

		const float M_SQRT2 = 1.41421356237f;
		Vector2 bl = Vector2(cosf(rotation - (DEG2RAD(315.f))), -sinf(rotation - (DEG2RAD(315.f))));
		Vector2 tl = Vector2(cosf(rotation - (DEG2RAD(225.f))), -sinf(rotation - (DEG2RAD(225.f))));
		Vector2 tr = Vector2(cosf(rotation - (DEG2RAD(135.f))), -sinf(rotation - (DEG2RAD(135.f))));
		Vector2 br = Vector2(cosf(rotation - (DEG2RAD(45.f))), -sinf(rotation - (DEG2RAD(45.f))));

		bl.y = bl.y * -1; bl = bl * zoom * M_SQRT2; bl = bl * 0.5f + Vector2(0.5f, 0.5f); bl = bl + cartesian * 0.5f;
		tl.y = tl.y * -1; tl = tl * zoom * M_SQRT2; tl = tl * 0.5f + Vector2(0.5f, 0.5f); tl = tl + cartesian * 0.5f;
		tr.y = tr.y * -1; tr = tr * zoom * M_SQRT2; tr = tr * 0.5f + Vector2(0.5f, 0.5f); tr = tr + cartesian * 0.5f;
		br.y = br.y * -1; br = br * zoom * M_SQRT2; br = br * 0.5f + Vector2(0.5f, 0.5f); br = br + cartesian * 0.5f;

		ImGui::GetBackgroundDrawList()->AddRectFilled(
			{ Settings::Minimap::x.value - 2.f, Settings::Minimap::y.value - 2.f },
			{ Settings::Minimap::x.value + Settings::Minimap::Size.value + 2.f, Settings::Minimap::y.value + Settings::Minimap::Size.value + 2.f },
			ImColor(0.f, 0.f, 0.f, 1.f)
		);

		// Use white color for minimap image (no tinting)
		ImU32 imColor = IM_COL32(255, 255, 255, 255);

		ImGui::GetBackgroundDrawList()->AddImageQuad(
			(ImTextureID)Settings::Minimap::ShaderResourceView,
			{ Settings::Minimap::x.value, Settings::Minimap::y.value },
			{ Settings::Minimap::x.value + Settings::Minimap::Size.value, Settings::Minimap::y.value },
			{ Settings::Minimap::x.value + Settings::Minimap::Size.value, Settings::Minimap::y.value + Settings::Minimap::Size.value },
			{ Settings::Minimap::x.value, Settings::Minimap::y.value + Settings::Minimap::Size.value },
			*(ImVec2*)&tl,
			*(ImVec2*)&bl,
			*(ImVec2*)&br,
			*(ImVec2*)&tr,
			imColor
		);

		ImGui::GetBackgroundDrawList()->PushClipRect(
			{ Settings::Minimap::x.value, Settings::Minimap::y.value },
			{ Settings::Minimap::x.value + Settings::Minimap::Size.value, Settings::Minimap::y.value + Settings::Minimap::Size.value },
			false
		);

		// Minimap bounds for clipping
		ImVec2 minimapMin = { Settings::Minimap::x.value, Settings::Minimap::y.value };
		ImVec2 minimapMax = { Settings::Minimap::x.value + Settings::Minimap::Size.value, Settings::Minimap::y.value + Settings::Minimap::Size.value };

		auto DrawMMTriangleIndicator = ([](Vector2 pos, float yawDeg, ImColor col, Vector2 cartesian, float rotation, float zoom, float localYawDeg, ImVec2 minBounds, ImVec2 maxBounds)
		{
			// Convert player position to screen space (UV coordinates)
			Vector2 startUv = WorldToMapUV(pos, cartesian, rotation, Settings::Minimap::ImageSize, zoom);
			ImVec2 radarPoint = { Settings::Minimap::x.value + Settings::Minimap::Size.value * startUv.x, Settings::Minimap::y.value + Settings::Minimap::Size.value * startUv.y };
			
			// Check if player position is within minimap bounds
			if (radarPoint.x < minBounds.x || radarPoint.x > maxBounds.x || radarPoint.y < minBounds.y || radarPoint.y > maxBounds.y)
				return;
			
			// Calculate relative angle (same as radar code)
			// Both yaws are in degrees, convert difference to radians
			float lookAngle = (yawDeg - localYawDeg) * 0.0174532924f;
			
			// Calculate arrow size based on minimap size (similar to radar scaling)
			float arrowLength = 13.2f * (Settings::Minimap::Size.value / 200.f) / 2.f * Settings::Minimap::IndicatorScale.value;
			float arrowWidth = 5.f * (Settings::Minimap::Size.value / 200.f) / 2.f * Settings::Minimap::IndicatorScale.value;
			
			// Calculate arrow tip and base points (same formula as radar)
			float tipX = radarPoint.x + arrowLength * sinf(lookAngle);
			float tipY = radarPoint.y - arrowLength * cosf(lookAngle);
			
			float baseX1 = radarPoint.x + arrowWidth * cosf(lookAngle);
			float baseY1 = radarPoint.y + arrowWidth * sinf(lookAngle);
			
			float baseX2 = radarPoint.x - arrowWidth * cosf(lookAngle);
			float baseY2 = radarPoint.y - arrowWidth * sinf(lookAngle);

			// Draw filled triangle
			ImGui::GetBackgroundDrawList()->AddTriangleFilled(
				ImVec2(tipX, tipY),
				ImVec2(baseX1, baseY1),
				ImVec2(baseX2, baseY2),
				col
			);
			
			// Draw triangle outline
			ImGui::GetBackgroundDrawList()->AddTriangle(
				ImVec2(tipX, tipY),
				ImVec2(baseX1, baseY1),
				ImVec2(baseX2, baseY2),
				ImColor(0, 0, 0, 255),
				1.5f
			);
		});

		auto DrawMMCircleIndicator = ([](Vector2 pos, float yawDeg, ImColor col, Vector2 cartesian, float rotation, float zoom, float localYawDeg, ImVec2 minBounds, ImVec2 maxBounds)
		{
			// Convert player position to screen space (UV coordinates)
			Vector2 startUv = WorldToMapUV(pos, cartesian, rotation, Settings::Minimap::ImageSize, zoom);
			ImVec2 radarPoint = { Settings::Minimap::x.value + Settings::Minimap::Size.value * startUv.x, Settings::Minimap::y.value + Settings::Minimap::Size.value * startUv.y };
			
			// Check if player position is within minimap bounds
			if (radarPoint.x < minBounds.x || radarPoint.x > maxBounds.x || radarPoint.y < minBounds.y || radarPoint.y > maxBounds.y)
				return;
			
			// Calculate relative angle (same as radar code)
			// Both yaws are in degrees, convert difference to radians
			float lookAngle = (yawDeg - localYawDeg) * 0.0174532924f;
			
			// Calculate circle radius and line length
			float circleRadius = 4.f * Settings::Minimap::IndicatorScale.value;
			float lineLength = 8.f * Settings::Minimap::IndicatorScale.value;
			
			// Draw circle
			ImGui::GetBackgroundDrawList()->AddCircleFilled(radarPoint, circleRadius + 1, ImColor(0, 0, 0, 255), 12);
			ImGui::GetBackgroundDrawList()->AddCircleFilled(radarPoint, circleRadius, col, 12);
			
			// Calculate line end point
			float lineEndX = radarPoint.x + lineLength * sinf(lookAngle);
			float lineEndY = radarPoint.y - lineLength * cosf(lookAngle);
			
			// Draw line showing view direction
			ImGui::GetBackgroundDrawList()->AddLine(radarPoint, ImVec2(lineEndX, lineEndY), col, 2.f);
		});

		// Reset indicator index before drawing
		MMPlayerIndicatorIndex = 0;

		// Draw player indicators if enabled
		if (Settings::Minimap::Players.value && RadarEntityAlive(Core::LocalPlayer)) {
			for (const auto& playerCache : Cache::players)
			{
				const auto& player = playerCache.entity;
				if (!RadarEntityAlive(player))
					continue;

				if (player->IsDead() || player->IsSleeping())
					continue;

				Transform* tr = player->GetTransform();
				if (!Memory::IsValidCheck(tr) || tr->GetPosition() == Vector3())
					continue;

				// Skip NPCs here - they're handled separately
				if (playerCache.prefabId != 0xF4E1D514)
					continue;

				Transform* footT = player->GetBoneTransform(BoneList::l_foot);
				if (!Memory::IsValidCheck(footT))
					continue;
				Vector3 position = footT->GetPosition();
				Vector3* posPtr = &position;

				// Determine color based on team/friend status
				bool isTeam = player->get_currentTeam() == Core::LocalTeamID && Core::LocalTeamID != 0 || IsIgnored(playerCache.steamID);

				unsigned int color = 0;
				if (Settings::Minimap::TeamColors.value) {
					// Use friendly/enemy colors even when team colors enabled
					if (isTeam)
						color = IM_COL32(
							(int)(Settings::Minimap::FriendlyColor.value.r * 255.f),
							(int)(Settings::Minimap::FriendlyColor.value.g * 255.f),
							(int)(Settings::Minimap::FriendlyColor.value.b * 255.f),
							(int)(Settings::Minimap::FriendlyColor.value.a * 255.f)
						);
					else
						color = IM_COL32(
							(int)(Settings::Minimap::EnemyColor.value.r * 255.f),
							(int)(Settings::Minimap::EnemyColor.value.g * 255.f),
							(int)(Settings::Minimap::EnemyColor.value.b * 255.f),
							(int)(Settings::Minimap::EnemyColor.value.a * 255.f)
						);
				}
				else {
					if (Settings::Minimap::Enemies.value && !isTeam)
						color = IM_COL32(
							(int)(Settings::Minimap::EnemyColor.value.r * 255.f),
							(int)(Settings::Minimap::EnemyColor.value.g * 255.f),
							(int)(Settings::Minimap::EnemyColor.value.b * 255.f),
							(int)(Settings::Minimap::EnemyColor.value.a * 255.f)
						);
					else if (Settings::Minimap::Friends.value && isTeam)
						color = IM_COL32(
							(int)(Settings::Minimap::FriendlyColor.value.r * 255.f),
							(int)(Settings::Minimap::FriendlyColor.value.g * 255.f),
							(int)(Settings::Minimap::FriendlyColor.value.b * 255.f),
							(int)(Settings::Minimap::FriendlyColor.value.a * 255.f)
						);
					else if (Settings::Minimap::Players.value)
						color = IM_COL32(
							(int)(Settings::Minimap::PlayerColor.value.r * 255.f),
							(int)(Settings::Minimap::PlayerColor.value.g * 255.f),
							(int)(Settings::Minimap::PlayerColor.value.b * 255.f),
							(int)(Settings::Minimap::PlayerColor.value.a * 255.f)
						);
					else
						continue;
				}

				bool isEnemy = !isTeam && Settings::Minimap::Enemies.value;
				AddMMPlayerIndicator(player, posPtr, color, isEnemy);
			}

			// Draw NPC indicators if enabled (NPCs are in Cache::players with different prefabId)
			if (Settings::Minimap::NPCs.value) {
				for (const auto& playerCache : Cache::players)
				{
					const auto& npc = playerCache.entity;
					if (!RadarEntityAlive(npc))
						continue;

					// Check if it's an NPC (not a player)
					if (playerCache.prefabId == 0xF4E1D514) // This is player prefab ID, skip it
						continue;

					if (npc->IsDead() || npc->IsSleeping())
						continue;

					Transform* ntr = npc->GetTransform();
					if (!Memory::IsValidCheck(ntr) || ntr->GetPosition() == Vector3())
						continue;

					Transform* nFoot = npc->GetBoneTransform(BoneList::l_foot);
					if (!Memory::IsValidCheck(nFoot))
						continue;
					Vector3 position = nFoot->GetPosition();
					Vector3* posPtr = &position;

					unsigned int color = 0;
					if (Settings::Minimap::TeamColors.value) {
						color = IM_COL32(255, 255, 255, 255); // Use ESP color if team colors enabled
					}
					else {
						color = IM_COL32(
							(int)(Settings::Minimap::NPCColor.value.r * 255.f),
							(int)(Settings::Minimap::NPCColor.value.g * 255.f),
							(int)(Settings::Minimap::NPCColor.value.b * 255.f),
							(int)(Settings::Minimap::NPCColor.value.a * 255.f)
						);
					}

					AddMMPlayerIndicator(npc, posPtr, color, false); // NPCs are not enemies
				}
			}
		}

		// Get local player yaw in degrees (same as radar code)
		float localYawDeg = 0.f;
		if (RadarEntityAlive(Core::LocalPlayer))
		{
			PlayerEyes* localEyes = Core::LocalPlayer->GetEyes();
			if (Memory::IsValidCheck(localEyes))
			{
				const Vector3 forward = localEyes->BodyForward();
				localYawDeg = atan2f(forward.x, forward.z) * 57.29578f; // In degrees
			}
		}

		// Draw all player indicators
		for (uint32_t i = 0; i < MMPlayerIndicatorIndex; i++)
		{
			MMPlayerIndicator& pi = MMPlayerIndicators[i];
			ImColor imCol(
				(int)(((pi.col >> 0) & 0xFF)),
				(int)(((pi.col >> 8) & 0xFF)),
				(int)(((pi.col >> 16) & 0xFF)),
				(int)(((pi.col >> 24) & 0xFF))
			);
			// Convert player yaw from radians to degrees to match radar format
			// pi.yaw is in radians from AddMMPlayerIndicator, convert to degrees
			float playerYawDeg = pi.yaw * 57.29578f;
			
			// Use circle indicator for all players (except local) if setting is 1, otherwise use arrow
			bool useCircleIndicator = Settings::Minimap::EnemyIndicator.value == 1;
			
			if (useCircleIndicator)
			{
				DrawMMCircleIndicator(pi.pos, playerYawDeg, imCol, cartesian, rotation, zoom, localYawDeg, minimapMin, minimapMax);
			}
			else
			{
				DrawMMTriangleIndicator(pi.pos, playerYawDeg, imCol, cartesian, rotation, zoom, localYawDeg, minimapMin, minimapMax);
			}
		}

		// Draw local player indicator
		if (Core::LocalPlayer && Memory::IsValidCheck(Core::LocalPlayer))
		{
			if (Settings::Minimap::LocalIndicator.value == 1)
			{
				// Draw triangle indicator for local player (same style as radar)
				Vector2 centerUv = WorldToMapUV(camera, cartesian, rotation, Settings::Minimap::ImageSize, zoom);
				ImVec2 center = { Settings::Minimap::x.value + Settings::Minimap::Size.value * centerUv.x, Settings::Minimap::y.value + Settings::Minimap::Size.value * centerUv.y };
				
				// Calculate arrow size (same as radar local player arrow)
				float localArrowLength = 11.f * (Settings::Minimap::Size.value / 200.f) / 2.f;
				float localArrowWidth = 5.5f * (Settings::Minimap::Size.value / 200.f) / 2.f;
				
				// Local player arrow points up (north) regardless of rotation
				float localTipX = center.x;
				float localTipY = center.y - localArrowLength;
				
				float localBaseX1 = center.x + localArrowWidth;
				float localBaseY1 = center.y;
				
				float localBaseX2 = center.x - localArrowWidth;
				float localBaseY2 = center.y;

				ImGui::GetBackgroundDrawList()->AddTriangleFilled(
					ImVec2(localTipX, localTipY),
					ImVec2(localBaseX1, localBaseY1),
					ImVec2(localBaseX2, localBaseY2),
					ImColor(255, 255, 255, 180)
				);
				
				ImGui::GetBackgroundDrawList()->AddTriangle(
					ImVec2(localTipX, localTipY),
					ImVec2(localBaseX1, localBaseY1),
					ImVec2(localBaseX2, localBaseY2),
					ImColor(0, 0, 0, 255),
					1.5f
				);
			}
			else
			{
				// Draw cone indicator for local player
			Vector2 centerUv = WorldToMapUV(camera, cartesian, rotation, Settings::Minimap::ImageSize, zoom);
			ImVec2 center = { Settings::Minimap::x.value + Settings::Minimap::Size.value * centerUv.x, Settings::Minimap::y.value + Settings::Minimap::Size.value * centerUv.y };
			float angle = Core::cameraYaw * (180.f / M_PI) - 90.f;

			if (Settings::Minimap::Orientation.value == 1)
				angle = -90.f;

				DrawFilledCone(center, Settings::Minimap::Size.value * 0.15f, angle, Core::MainCamera->get_fov(), ImColor(0.0f, 0.7f, 0.8f, 0.5f));
			}
		}

		// Draw world ESP entities as circles
		ImGui::GetBackgroundDrawList()->PopClipRect();

		ImGui::End();
	}
}
