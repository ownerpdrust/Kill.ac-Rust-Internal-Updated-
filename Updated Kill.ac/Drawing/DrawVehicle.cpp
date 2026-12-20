#include "pch.h"


void DrawVehicle::Draw()
{
	if (!Memory::IsValidCheck(Core::LocalPlayer) || !Core::IsConnected)
		return;

	if (!Memory::IsValidCheck(Core::MainCamera))
		return;

	auto drawVehicle = [&](const char* name, Vehicle& item, ImColor option, float maxDistance,
		float percentHealth = -1.f) -> void {

			if (!item.position.IsValid())
				return;

			if (item.distance > maxDistance)
				return;

			auto col = option;
			/*if (vis.general.Fade)
			{
				col.Value.w = Remap(item.distance, 0.f, maxDistance, 1.f, 0.f);
			}*/

			DrawDefault(name, item.position, col, item.distance, false, 100.f, 200.f);
			
	};

	for (auto vehicle : Cache::vehicles)
	{
		using namespace prefabs;
		if (!Memory::IsValidCheck(vehicle.entity))
			continue;

		if (Settings::Vehicles::PatrolHelicopter)
		{
			auto entHash = vehicle.entity->GetClassName_();
			if (HASH_RUNTIME(entHash) == HASH_CTIME("PatrolHelicopter"))
			{
				ImColor PatrolColor = *Settings::Vehicles::PatrolColor.value.ToImColor();
				auto item = vehicle;

				if (!item.position.IsValid())
					return;

				if (item.distance > Settings::Vehicles::PatrolDistance)
					return;

				Vector2 screenPos;
				if (!Core::MainCamera->WorldToScreen(item.position, screenPos))
					continue;

				char distBuff[8];

				// --- Draw texts ---
				RenderTextCenter(screenPos, _("Patrol Helicopter"), PatrolColor);

				Vector2 distPos = screenPos;
				distPos.y += 9; // place distance under name
				sprintf_s(distBuff, _("%dm"), (int)item.distance);
				RenderTextCenter(distPos, distBuff, PatrolColor);

				// --- Get heli weakspots ---
				auto heli = reinterpret_cast<PatrolHelicopter*>(item.entity);
				auto weakspots = heli->get_weakspots();
				if (weakspots == nullptr)
					break;

				int size = weakspots->GetSize();
				if (size < 1)
					break;

				float tailHealth = 0.f, mainHealth = 0.f;
				float tailMaxHealth = 0.f, mainMaxHealth = 0.f;

				for (int i = 0; i < size; i++)
				{
					auto weakspot = weakspots->Get(i);
					if (weakspot == nullptr)
						break;

					if (i == 0)
					{
						mainHealth = weakspot->get_health();
						mainMaxHealth = weakspot->get_maxHealth();
					}
					else
					{
						tailHealth = weakspot->get_health();
						tailMaxHealth = weakspot->get_maxHealth();
						break;
					}
				}

				if (mainHealth <= 1.f && tailHealth == 22.f)
					break;

				float percentage1 = std::clamp(mainHealth / mainMaxHealth, 0.f, 1.f);
				float percentage2 = std::clamp(tailHealth / tailMaxHealth, 0.f, 1.f);

				int green1 = int((percentage1 * 100.f) * 2.55f);
				int red1 = 255 - green1;

				int green2 = int((percentage2 * 100.f) * 2.55f);
				int red2 = 255 - green2;

				// --- Bar dimensions ---
				ImVec2 textSize = ImGui::CalcTextSize(_("Patrol Helicopter"));
				float barWidth = textSize.x;
				float barHeight = 3.f;

				// anchor under distance text
				const float _x = distPos.x - (textSize.x * 0.5f);
				const float _y = distPos.y + 13.f; // small spacing below distance

				// main health bar
				ImGui::GetBackgroundDrawList()->AddRectFilled(
					{ _x, _y },
					{ _x + barWidth, _y + barHeight },
					ImColor(0, 0, 0));

				ImGui::GetBackgroundDrawList()->AddRectFilled(
					{ _x, _y },
					{ _x + (barWidth * percentage1), _y + barHeight },
					ImColor(red1, green1, 0));

				// tail health bar (below)
				float offsetY = barHeight + 2.f;
				ImGui::GetBackgroundDrawList()->AddRectFilled(
					{ _x, _y + offsetY },
					{ _x + barWidth, _y + offsetY + barHeight },
					ImColor(0, 0, 0));

				ImGui::GetBackgroundDrawList()->AddRectFilled(
					{ _x, _y + offsetY },
					{ _x + (barWidth * percentage2), _y + offsetY + barHeight },
					ImColor(red2, green2, 0));
			}
		}
	}
}