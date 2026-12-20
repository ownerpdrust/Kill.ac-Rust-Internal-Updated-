#include "pch.h"

bool Getbox(BasePlayer* player, Box& box)
{
	if (!Memory::IsValidCheck(player) ||
		!Memory::IsValidCheck(player->get_modelState()) ||
		!Memory::IsValidCheck(Core::MainCamera))
		return false;

	const auto state = player->get_modelState();
	Bounds obb = player->GetBounds();
	obb.m_Extents.x = obb.m_Extents.y * 0.4f;
	obb.m_Extents.z = obb.m_Extents.y * 0.4f;
	obb.m_Extents.y = obb.m_Extents.y * 0.78f;

	auto pos = player->GetTransform()->GetPosition();

	const Vector3 min = obb.GetMin() + pos;
	const Vector3 max = obb.GetMax() + pos;

	// Vector2 flb, brt, blb, frt, frb, brb, blt, flt;

	// index helpers
	constexpr auto _flb = 0;
	// constexpr auto _brt = 1;
	// constexpr auto _blb = 2;
	// constexpr auto _frt = 3;
	// constexpr auto _frb = 4;
	// constexpr auto _brb = 5;
	// constexpr auto _blt = 6;
	// constexpr auto _flt = 7;

	std::array<Vector3, 8> points = { Vector3(min.x, min.y, min.z), Vector3(min.x, max.y, min.z),
									 Vector3(max.x, max.y, min.z), Vector3(max.x, min.y, min.z),
									 Vector3(max.x, max.y, max.z), Vector3(min.x, max.y, max.z),
									 Vector3(min.x, min.y, max.z), Vector3(max.x, min.y, max.z) };

	std::array<Vector3, 8> arr{};

	if (Core::MainCamera->WorldToScreenVec2Ex(points, arr, Core::MainCamera->GetPixelRect()) == false)
		return false;

	float left = arr[_flb].x;
	float top = arr[_flb].y;
	float right = arr[_flb].x;
	float bottom = arr[_flb].y;

	// Find the bounding corners for our box
	for (int i = 1; i < 8; i++)
	{
		if (left > arr[i].x)
			left = arr[i].x;
		if (bottom < arr[i].y)
			bottom = arr[i].y;
		if (right < arr[i].x)
			right = arr[i].x;
		if (top > arr[i].y)
			top = arr[i].y;
	}

	left = std::roundf(left);
	top = std::roundf(top);
	right = std::roundf(right);
	bottom = std::roundf(bottom);

	const float height = bottom - top;
	//    const float width  = right - left;

	if (player->IsWounded() || player->IsSleeping())
		top = bottom - height * 0.4f;
	else if (state->HasFlag(ModelStateFlag::Ducked))
		top = bottom - height * 0.73f;
	else
		top = bottom - height * 1.05f;

	bottom += height * 0.05f;

	const float deltawidth = right - left;
	const float num1 = 6.f;
	if (deltawidth <= 6.f)
	{
		left -= (num1 - deltawidth) * (0.5f);
		right += (num1 - deltawidth) * (0.5f);
	}

	const float deltaheight = bottom - top;
	const float num2 = player->get_playerFlags() & PlayerFlags::Wounded || player->IsSleeping() ? 4.f : (8.f);
	if (deltaheight <= num2)
	{
		top -= (num2 - deltaheight) * (0.5f);
		bottom += (num2 - deltaheight) * (0.5f);
	}

	left = std::roundf(left);
	right = std::roundf(right);
	top = std::roundf(top);
	bottom = std::roundf(bottom);

	box.points[0] = Vector2{ left, top };
	box.points[1] = Vector2{ right, bottom };
	return true;
}

float NormalizeAngle(float angle) {
	while (angle > 360.0f) {
		angle -= 360.0f;
	}
	while (angle < 0.0f) {
		angle += 360.0f;
	}
	return angle;
}

Vector3 NormalizeAngles(Vector3 angles) {
	angles.x = NormalizeAngle(angles.x);
	angles.y = NormalizeAngle(angles.y);
	angles.z = NormalizeAngle(angles.z);
	return angles;
}

Vector3 EulerAngles(quat_t q1) {
	float num = q1.w * q1.w;
	float num2 = q1.x * q1.x;
	float num3 = q1.y * q1.y;
	float num4 = q1.z * q1.z;
	float num5 = num2 + num3 + num4 + num;
	float num6 = q1.x * q1.w - q1.y * q1.z;
	Vector3 vector;
	if (num6 > 0.4995f * num5) {
		vector.y = 2.0f * std::atan2f(q1.y, q1.x);
		vector.x = 1.57079637f;
		vector.z = 0.0f;
		return NormalizeAngles(vector * 57.2958f);
	}
	if (num6 < -0.4995f * num5) {
		vector.y = -2.0f * std::atan2f(q1.y, q1.x);
		vector.x = -1.57079637f;
		vector.z = 0.0f;
		return NormalizeAngles(vector * 57.2958f);
	}
	quat_t quaternion = quat_t(q1.w, q1.z, q1.x, q1.y);
	vector.y = std::atan2f(2.0f * quaternion.x * quaternion.w + 2.0f * quaternion.y * quaternion.z, 1.0f - 2.0f * (quaternion.z * quaternion.z + quaternion.w * quaternion.w));
	vector.x = std::asinf(2.0f * (quaternion.x * quaternion.z - quaternion.w * quaternion.y));
	vector.z = std::atan2f(2.0f * quaternion.x * quaternion.y + 2.0f * quaternion.z * quaternion.w, 1.0f - 2.0f * (quaternion.y * quaternion.y + quaternion.z * quaternion.z));
	return NormalizeAngles(vector * 57.2958f);
}

Vector2 CosTanSinLineH(float flAngle, float range, int x, int y, int LineLength) {
	float mainAngle = flAngle;
	mainAngle += 45.f;

	float flYaw = (mainAngle) * (M_PI / 180.0);

	float viewcosyawzzzzzzz = std::cosf(flYaw);
	float viewsinyawzzzzzzz = std::sinf(flYaw);

	float x2 = range * (-viewcosyawzzzzzzz) + range * viewsinyawzzzzzzz;
	float y2 = range * (-viewcosyawzzzzzzz) - range * viewsinyawzzzzzzz;

	int posonscreenX = x + int(x2 / range * (LineLength));
	int posonscreenY = y + int(y2 / range * (LineLength));

	return Vector2(posonscreenX, posonscreenY);
}

Vector2 RotateVertex(const Vector2& p, const Vector2& v, float angle) {
	// convert theta angle to sine and cosine representations.
	float c = std::cosf(DEG2RAD(angle));
	float s = std::sinf(DEG2RAD(angle));

	return {
		p.x + (v.x - p.x) * c - (v.y - p.y) * s,
		p.y + (v.x - p.x) * s + (v.y - p.y) * c
	};
}
void InvisiblePlayerIndicator(Vector3 position)
{
	Vector3 local = Core::LocalPlayer->GetTransform()->GetPosition();
	quat_t localRotation = Core::LocalPlayer->GetEyes()->get__bodyRotation();
	float num = std::atan2f(local.x - position.x, local.z - position.z) * 57.29578f - 180.f - EulerAngles(localRotation).y;

	if (!(num < (-420) || num >(-300))) return;

	//float baseFOV = Core::Camera->GetFov(); // Reference FOV (e.g., default FOV value)
	//constexpr float baseRadius = 100.0f; // Circle radius at the reference FOV

	//// Get the current FOV (e.g., from settings or game data)
	//float currentFOV = Settings::Aimbot::AimbotFOV;

	//// Calculate the scaled radius
	//float scaledRadius = baseRadius * (currentFOV / baseFOV);

	//float gay = Settings::Aimbot::DrawFOV ? scaledRadius : Settings::Misc::OOFDist;

	Vector2 tp1337 = CosTanSinLineH(num, 1, Screen::GetWidth() / 2, Screen::GetHeight() / 2, Settings::Players::OOFDist);

	Vector2 verts[3], verts_outline[3];
	Vector2 offscreen_pos = tp1337;
	// setup vertices for the triangle.
	verts[0] = { offscreen_pos.x, offscreen_pos.y };        // 0,  0
	verts[1] = { offscreen_pos.x - 7.f, offscreen_pos.y + 14.f }; // -1, 1
	verts[2] = { offscreen_pos.x + 7.f, offscreen_pos.y + 14.f }; // 1,  1

	verts_outline[0] = { verts[0].x - 1.f, verts[0].y - 1.f };
	verts_outline[1] = { verts[1].x - 1.f, verts[1].y + 1.f };
	verts_outline[2] = { verts[2].x + 1.f, verts[2].y + 1.f };

	// rotate all vertices to point towards our target.
	verts[0] = RotateVertex(offscreen_pos, verts[0], num);
	verts[1] = RotateVertex(offscreen_pos, verts[1], num);
	verts[2] = RotateVertex(offscreen_pos, verts[2], num);
	verts_outline[0] = RotateVertex(offscreen_pos, verts_outline[0], num);
	verts_outline[1] = RotateVertex(offscreen_pos, verts_outline[1], num);
	verts_outline[2] = RotateVertex(offscreen_pos, verts_outline[2], num);

	switch (Settings::Players::OOFOVType)
	{
	case 0:
	{
		ImGui::GetBackgroundDrawList()->AddTriangleFilled(ImVec2(verts[0].x, verts[0].y), ImVec2(verts[1].x, verts[1].y), ImVec2(verts[2].x, verts[2].y), *Settings::Players::OOFOV_Visible.value.ToImColor());
		break;
	}
	case 1:
	{
		Vector2 offscreen_pos = tp1337; // Position for the off-screen indicator
		float radius = 3.0f;           // Radius of the circle
		ImU32 fill_color = IM_COL32(255, 0, 0, 255);  // Red color for the filled circle
		ImU32 outline_color = IM_COL32(0, 0, 0, 255); // Black color for the outline

		// Access ImGui's draw list
		ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

		// Draw the outline of the circle for better visibility
		draw_list->AddCircleFilled(ImVec2(offscreen_pos.x, offscreen_pos.y), radius + 1.0f, outline_color);

		// Draw the main filled circle
		draw_list->AddCircleFilled(ImVec2(offscreen_pos.x, offscreen_pos.y), radius, *Settings::Players::OOFOV_Visible.value.ToImColor());
		break;
	}
	}
	//Color clr = Unity::CheckLOS(EyePos, position) ? Color(ColorPicker::OOFVisible.r, ColorPicker::OOFVisible.g, ColorPicker::OOFVisible.b, ColorPicker::OOFPingPong) : Color(ColorPicker::OOFInVisible.r, ColorPicker::OOFInVisible.g, ColorPicker::OOFInVisible.b, ColorPicker::OOFPingPong); //ColorPicker::OOFInVisible;
	//GUI::StartGlRender(render_type::triangle, verts[0], verts[1], clr, verts[2], 0, Vector2(Vars::ScreenWidth / 2, Vars::ScreenHeight), Vector2::Zero2(), 0);
}

void DrawPlayerFlag(ImVec2& flagPosition, const char* flag)
{
	Renderer::RenderTextOutline(flagPosition, ImColor(255, 255, 255), ImColor(0, 0, 0), flag);
	flagPosition.y += 13.f;
}
void DrawPlayers::Draw()
{
	if (!Core::IsConnected)
		return;

	if (!Core::MainCamera)
		return;

	if (!Core::LocalPlayer)
		return;
	char buf[128];

	auto Skeleton = [&](BasePlayer* ply, ImColor Color)
		{
			if (!ply || !Core::MainCamera)
				return;

			auto camPos = Core::MainCamera->GetTransform()->GetPosition();

			auto get_pos = [&](BoneList bone) -> std::optional<Vector3>
				{
					auto boneTransform = ply->GetBoneTransform(bone);
					if (!boneTransform) return std::nullopt;
					return boneTransform->GetPosition();
				};

			std::vector<std::pair<BoneList, BoneList>> bone_pairs = {
				{ BoneList::head, BoneList::spine4 },
				{ BoneList::spine4, BoneList::l_upperarm },
				{ BoneList::l_upperarm, BoneList::l_forearm },
				{ BoneList::l_forearm, BoneList::l_hand },
				{ BoneList::spine4, BoneList::r_upperarm },
				{ BoneList::r_upperarm, BoneList::r_forearm },
				{ BoneList::r_forearm, BoneList::r_hand },
				{ BoneList::spine4, BoneList::pelvis },
				{ BoneList::pelvis, BoneList::l_hip },
				{ BoneList::l_hip, BoneList::l_knee },
				{ BoneList::l_knee, BoneList::l_foot },
				{ BoneList::pelvis, BoneList::r_hip },
				{ BoneList::r_hip, BoneList::r_knee },
				{ BoneList::r_knee, BoneList::r_foot },
				{ BoneList::r_foot, BoneList::r_toe },
				{ BoneList::l_foot, BoneList::l_toe },
			};

			for (const auto& [from_bone, to_bone] : bone_pairs)
			{
				auto from_pos_opt = get_pos(from_bone);
				auto to_pos_opt = get_pos(to_bone);

				if (!from_pos_opt || !to_pos_opt)
					continue;

				Vector2 from_screen, to_screen;
				if (Core::MainCamera->WorldToScreen(*from_pos_opt, from_screen) &&
					Core::MainCamera->WorldToScreen(*to_pos_opt, to_screen))
				{
					ImGui::GetBackgroundDrawList()->AddLine(
						ImVec2(from_screen.x, from_screen.y),
						ImVec2(to_screen.x, to_screen.y),
						Color,
						1.4f
					);
				}
			}
		};


	for (auto PlayerData : Cache::players)
	{
		auto Player = PlayerData.entity;
		if (!Memory::IsValidCheck(Player))
			continue;

		if (Settings::Players::OOFIndicators)
		{
			InvisiblePlayerIndicator(PlayerData.position);
		}

		Box box{};
		if (Getbox(Player, box) == false)
			continue;

		if (Settings::Players::LimitPlayerDistance && PlayerData.distance > Settings::Players::PlayerDistance)
		{
			continue;
		}

		bool isTeam = Player->get_currentTeam() == Core::LocalTeamID && Core::LocalTeamID != 0 || IsIgnored(PlayerData.steamID);
		auto isNpc = PlayerData.prefabId != 0xF4E1D514;

		if (isTeam && !Settings::Players::DrawTeam)
		{
			continue;
		}


		/*	Animator* animator = (Animator*)Player->GetComponent((uintptr_t)Player, "Animator");

			if (animator)
			{
				Log("\n animator - 0x%X", animator);
				animator->Update(0.f);
			}*/
		ImColor NameColor = *Settings::Players::NameColor.value.ToImColor();
		ImColor BoxColor = *Settings::Players::BoxColor.value.ToImColor();
		ImColor WeaponColor = *Settings::Players::WeaponColor.value.ToImColor();
		ImColor SkeletonColor = *Settings::Players::SkeletonColor.value.ToImColor();
		ImColor distanceColor = *Settings::Players::DistanceColor.value.ToImColor();
		ImColor SteamIDColor = *Settings::Players::SteamIDColor.value.ToImColor();

		if (isTeam)
		{
			NameColor = *CColor::yellow().ToImColor();

			BoxColor = *CColor::yellow().ToImColor();
			WeaponColor = *CColor::yellow().ToImColor();
			SkeletonColor = *CColor::yellow().ToImColor();
			distanceColor = *CColor::yellow().ToImColor();
			SteamIDColor = *CColor::yellow().ToImColor();
		}

		ImColor MuzzlePositionColor = *Settings::Players::MuzzlePositionColor.value.ToImColor();

		ImColor ColorVisible = *Settings::Players::ColorVisible.value.ToImColor();


		ImVec2 playerNamePoint = box.ToImVec2(0);

		if (Core::Target.TargetPlayer == PlayerData.entity)
		{
			if (Core::Target.Visible)
			{
				NameColor = ColorVisible;
				BoxColor = ColorVisible;
				WeaponColor = ColorVisible;
				SkeletonColor = ColorVisible;
				distanceColor = ColorVisible;
				SteamIDColor = ColorVisible;
			}
		}


		if (Settings::Players::NameEsp)
		{
			const ImVec2 textSize = ImGui::CalcTextSize(PlayerData.namePool);
			playerNamePoint.x = box.points[0].x + (box.points[1].x - box.points[0].x) / 2.f;
			playerNamePoint.x -= textSize.x / 2.f;
			playerNamePoint.y -= textSize.y + 2.f;
			//text(cache.namePool, playerNamePoint, Settings::Players::nameColor.Color);
			Renderer::RenderTextOutline(playerNamePoint, NameColor, ImColor(0, 0, 0), PlayerData.namePool);
		}

		if (Settings::Players::BoxEsp)
		{
			switch (Settings::Players::BoxType)
			{
			case 0:
			{
				ImGui::GetBackgroundDrawList()->AddRect(box.Offset(1).ToImVec2(0), ImVec2(box.points[1].x - 1, box.points[1].y - 1), ImColor(0, 0, 0, 120));
				ImGui::GetBackgroundDrawList()->AddRect(box.Offset(-1).ToImVec2(0), box.Offset(-1).ToImVec2(1), ImColor(0, 0, 0, 120));
				ImGui::GetBackgroundDrawList()->AddRect(box.ToImVec2(0), box.ToImVec2(1), BoxColor);
				break;
			}
			case 1:
			{
				ImGui::GetBackgroundDrawList()->AddRectFilled(
					box.ToImVec2(0),
					box.ToImVec2(1),
					ImColor(BoxColor.Value.x, BoxColor.Value.y, BoxColor.Value.z, BoxColor.Value.w - 0.25f) // 0.25f = 25% opacity
				);

				// Box outline
				ImGui::GetBackgroundDrawList()->AddRect(
					box.ToImVec2(0),
					box.ToImVec2(1),
					BoxColor
				);
				break;
			}
			}
		}

		if (Settings::Players::SkeletonEsp)
			Skeleton(PlayerData.entity, SkeletonColor);

		ImVec2 itemNamePoint = box.ToImVec2(1);
		itemNamePoint.x = box.points[0].x + (box.points[1].x - box.points[0].x) / 2.f;

		if (Settings::Players::HeldEsp)
		{
			auto heldEntity = PlayerData.entity->GetHeldEntity();
			if (Memory::IsValidCheck(heldEntity))
			{
				auto item = heldEntity->GetOwnerItemDefinition();
				if (Memory::IsValidCheck(item))
				{
					auto itemID = item->itemid();

					auto         monoStr = item->GetDisplayName();
					if (!Memory::IsValidCheck(monoStr))
						continue;

					wchar_t buffer[256] = { 0 };
					safe_memcpy(buffer, monoStr->m_buffer, std::min(static_cast<size_t>(wcslen(monoStr->m_buffer) + 1) * sizeof(wchar_t), sizeof(buffer)));

					auto str = to_ansi(buffer);


					auto         name = str;
					const ImVec2 textSize = ImGui::CalcTextSize(name);


					auto localPoint = itemNamePoint;
					localPoint.x -= textSize.x / 2.f;
					localPoint.y -= 2.f;

					//if (item->amount > 1)
					////	sprintf_s(buf, _("%s (%dx)"), name.c_str(), item->amount);
					//else
					sprintf_s(buf, _("%s"), name);

					Renderer::RenderTextOutline(localPoint, WeaponColor, ImColor(0, 0, 0), buf);

					itemNamePoint.y += 10;
				}
			}
		}

		if (Settings::Players::MuzzlePosition)
		{
			auto heldEntity = PlayerData.entity->GetHeldEntity();
			if (Memory::IsValidCheck(heldEntity))
			{
				Vector3 MuzPos = reinterpret_cast<BaseProjectile*>(heldEntity)->GetMuzzlePosition();
				if (MuzPos.Empty())
					continue;

				Transform* muzzle = Memory::read<Transform*>((uintptr_t)heldEntity + Offsets::Field::HeldEntity_muzzleForDraw); //public Transform MuzzlePoint;

				//PlayerData.entity->GetBoneTransform(BoneList::head);

				Vector2 muzzlePos;
				if (Core::MainCamera->WorldToScreen(MuzPos, muzzlePos) && muzzle)
				{
					//ImGui::GetBackgroundDrawList()->AddCircleFilled(ImVec2(muzzlePos.x, muzzlePos.y), 5.f, ImColor(255, 255, 255, 255));

					Vector3 Forward = muzzle->get_forward();

					float distance = 1.f; // adjust distance as needed
					Vector3 endPos = MuzPos + Forward * distance;

					Vector2 startScreen, endScreen;
					if (Core::MainCamera->WorldToScreen(MuzPos, startScreen) &&
						Core::MainCamera->WorldToScreen(endPos, endScreen))
					{
						// Draw the line
						ImGui::GetBackgroundDrawList()->AddLine(
							ImVec2(startScreen.x, startScreen.y),
							ImVec2(endScreen.x, endScreen.y),
							MuzzlePositionColor, // red line
							2.0f // thickness
						);

						// Optional: draw the muzzle as a circle
					/*	ImGui::GetBackgroundDrawList()->AddCircleFilled(
							ImVec2(startScreen.x, startScreen.y),
							5.f,
							MuzzlePositionColor
						);*/
					}
				}
			}
		}

		if (Settings::Players::DistanceEsp)
		{
			sprintf_s(buf, _("%dm"), (int)PlayerData.distance);

			ImVec2 textSize = ImGui::CalcTextSize(buf);
			auto   localPoint = itemNamePoint;
			localPoint.x -= textSize.x / (2.f);
			localPoint.y -= 2.5f;

			Renderer::RenderTextOutline(localPoint, distanceColor, ImColor(0, 0, 0), buf);
			itemNamePoint.y += 10;
		}

		if (Settings::Players::SteamID)
		{
			auto test = PlayerData.entity->get_userIDString();
			
			auto str = test->read_string();
			//sprintf_s(buf, _("%d"), (int)PlayerData.entity->get_userID());

			ImVec2 textSize = ImGui::CalcTextSize(str.c_str());
			auto   localPoint = itemNamePoint;
			localPoint.x -= textSize.x / (2.f);
			localPoint.y -= 2.5f;

			Renderer::RenderTextOutline(localPoint, SteamIDColor, ImColor(0, 0, 0), str.c_str());
			itemNamePoint.y += 8;
		}

		if (Settings::Players::TeamID) {
			ImVec2 flagPosition{ box.points[1].x + 2.f, box.points[0].y - 2.f };

			auto tid = PlayerData.entity->get_currentTeam();
			if (tid != 0u)
			{
				snprintf(buf, 48, _("TID: %llu"), tid);
				DrawPlayerFlag(flagPosition, buf);
			}
		}
	}
}