#include "pch.h"
#include "RaidIcons.h"

void DrawSilentReload( )
{
    if ( !Core::IsConnected )
        return;

    if ( !Memory::IsValidCheck( Core::LocalPlayer ) || !Memory::IsValidCheck( Core::MainCamera ) )
        return;

    const auto& LocalPlayer = Core::LocalPlayer;
    if ( !Memory::IsValidCheck( LocalPlayer ) )
        return;

    HeldEntity* HeldEntity = Core::LocalPlayer->GetHeldEntity( );
    if ( !Memory::IsValidCheck( HeldEntity ) )
        return;

    BaseProjectile* baseProjectile = reinterpret_cast< BaseProjectile* >( HeldEntity );
    if ( !Memory::IsValidCheck( baseProjectile ) )
        return;

    auto hash = HASH_RUNTIME( baseProjectile->GetClassName_( ) );
    if ( hash == HASH_RUNTIME( _( "BaseProjectile" ) )
        || hash == HASH_RUNTIME( _( "FlintStrikeWeapon" ) )
        || hash == HASH_RUNTIME( _( "BowWeapon" ) )
        || hash == HASH_RUNTIME( _( "CompoundBowWeapon" ) )
        || hash == HASH_RUNTIME( _( "CrossbowWeapon" ) ) )
    {
        if ( !Settings::Combat::SilentReload )
            return;

        //if (Core::DoneReload)
         //    return;

        if ( baseProjectile->HasReloadCooldown( ) )
            return;

        const auto& magazine = baseProjectile->primaryMagazine( );
        if ( !Memory::IsValidCheck( magazine ) )
            return;

        if ( !magazine->CanReload( ) )
            return;

        const auto& ammoType = magazine->ammoType( );
        if ( !Memory::IsValidCheck( ammoType ) )
            return;



        //bool flagAuto = Core::time_since_shot > 0.f &&
        //    Core::time_since_shot <= (Core::RealReloadTime + 1.0f);
        //if (!flagAuto)
        //    return;

        // Progress
        float reloadTime = Core::reload;
        float nextReloadTime = Core::lastReloadTime + reloadTime;
        float perc = 1.f - ( ( nextReloadTime - Time::GetFixedTime( ) ) / reloadTime );

        if ( perc <= .03f || perc >= .99f )
            return;

        // Draw position
        ImVec2 screenSize = ImGui::GetIO( ).DisplaySize;
        ImVec2 center = ImVec2( screenSize.x / 2, screenSize.y / 2 + 80.f );

        // Optional icon
        if ( Settings::Combat::SilentReloadIcon )
        {
            const auto& iconText = ammoType->GetIconSprite( ammoType->itemid( ) );
            if ( Memory::IsValidCheck( iconText ) )
            {
                const auto& texture = iconText->GetTexture( );
                if ( Memory::IsValidCheck( texture ) )
                {
                    auto rect = iconText->GetRect( );
                    ImVec2 iconSize = ImVec2( rect.wid / 4.5f, rect.hei / 4.5f );
                    ImVec2 iconPos = ImVec2( center.x - iconSize.x / 2, center.y - iconSize.y / 2 );

                    ImGui::GetBackgroundDrawList( )->AddImage( texture, iconPos, { iconPos.x + iconSize.x, iconPos.y + iconSize.y } );
                    center.y += 32.f; // spacing below icon
                }
            }
        }

        // Text
        if ( perc > 0.1f )
        {
            // Background bar
            float barWidth = 80.0f;
            float barHeight = 2.0f;
            float outlineThickness = 0.8f;

            // Clamp progress
            float progress = std::clamp( perc, 0.0f, 1.0f );

            // Bar positions (centered)
            ImVec2 barMin = ImVec2( center.x - ( barWidth / 2 ), center.y - ( barHeight / 2 ) );
            ImVec2 barMax = ImVec2( center.x + ( barWidth / 2 ), center.y + ( barHeight / 2 ) );

            // Outline
            ImGui::GetBackgroundDrawList( )->AddRectFilled(
                ImVec2( barMin.x - outlineThickness, barMin.y - outlineThickness ),
                ImVec2( barMax.x + outlineThickness, barMax.y + outlineThickness ),
                IM_COL32( 50, 50, 50, 255 ), 6.f
            );

            // Background
            ImGui::GetBackgroundDrawList( )->AddRectFilled(
                barMin, barMax,
                IM_COL32( 0, 0, 0, 255 ), 6.f
            );

            // Progress fill
            ImGui::GetBackgroundDrawList( )->AddRectFilled(
                barMin,
                ImVec2( barMin.x + ( barWidth * progress ), barMax.y ),
                IM_COL32( 0, 255, 0, 255 ), 6.f
            );
        }
    }
    else
    {
        return;
    }

}

Vector3 RotateVector( const Vector3& v, float pitch, float yaw )
{
    Vector3 rotated = v;

    float cosYaw = cosf( yaw );
    float sinYaw = sinf( yaw );
    rotated = Vector3(
        rotated.x * cosYaw - rotated.z * sinYaw,
        rotated.y,
        rotated.x * sinYaw + rotated.z * cosYaw
    );


    float cosPitch = cosf( pitch );
    float sinPitch = sinf( pitch );
    rotated = Vector3(
        rotated.x,
        rotated.y * cosPitch - rotated.z * sinPitch,
        rotated.y * sinPitch + rotated.z * cosPitch
    );

    return rotated.Normalized( );
}

Vector3 ApplySpread( const Vector3& forward, float spread )
{
    float angle = spread * ( 3.14159265f / 180.f );
    float yaw = randomRange( -angle, angle );
    float pitch = randomRange( -angle, angle );
    return RotateVector( forward, pitch, yaw );
}

Vector3 AngleToForward( const Vector3& angles )
{
    float pitch = angles.x * ( 3.14159265f / 180.f );
    float yaw = angles.y * ( 3.14159265f / 180.f );

    float cp = cosf( pitch );
    float sp = sinf( pitch );
    float cy = cosf( yaw );
    float sy = sinf( yaw );

    Vector3 forward;
    forward.x = cp * cy;
    forward.y = sp;
    forward.z = cp * sy;
    return forward.Normalized( );
}

void DrawMuzzlePosition( )
{
    BaseProjectile* Weapon = reinterpret_cast< BaseProjectile* >( Core::LocalPlayer->GetHeldEntity( ) );
    if ( Memory::IsValidCheck( Weapon ) )
    {
        Vector3 MuzPos = Weapon->GetMuzzlePosition( );
        if ( MuzPos.Empty( ) )
            return;

        Vector2 muzzlePos;
        if ( Core::MainCamera->WorldToScreen( MuzPos, muzzlePos ) )
        {
            ImGui::GetBackgroundDrawList( )->AddCircleFilled( ImVec2( muzzlePos.x, muzzlePos.y ), 5.f, ImColor( 255, 255, 255, 255 ) );
        }
    }
}
struct BoneConnection {
    BoneList parent;
    BoneList child;
};

// Left hand skeleton connections
BoneConnection leftHandSkeleton[ ] = {
    { BoneList::l_hand, BoneList::l_thumb1 },
    { BoneList::l_thumb1, BoneList::l_thumb2 },
    { BoneList::l_thumb2, BoneList::l_thumb3 },

    { BoneList::l_hand, BoneList::l_index1 },
    { BoneList::l_index1, BoneList::l_index2 },
    { BoneList::l_index2, BoneList::l_index3 },

    { BoneList::l_hand, BoneList::l_middle1 },
    { BoneList::l_middle1, BoneList::l_middle2 },
    { BoneList::l_middle2, BoneList::l_middle3 },

    { BoneList::l_hand, BoneList::l_ring1 },
    { BoneList::l_ring1, BoneList::l_ring2 },
    { BoneList::l_ring2, BoneList::l_ring3 },

    { BoneList::l_hand, BoneList::l_little1 },
    { BoneList::l_little1, BoneList::l_little2 },
    { BoneList::l_little2, BoneList::l_little3 }
};

inline float RemapClamped( float value, float inputStart, float inputEnd, float outputStart, float outputEnd )
{
    float t = ( value - inputStart ) / ( inputEnd - inputStart );
    if ( t > 1.f )
        return outputEnd;
    if ( t < 0.f )
        return outputStart;
    return outputStart + ( outputEnd - outputStart ) * t;
}


void Other( )
{
    if ( !Core::IsConnected )
        return;

    if ( !Memory::IsValidCheck( Core::LocalPlayer ) || !Memory::IsValidCheck( Core::MainCamera ) )
        return;

    if ( Settings::Local::Teleport )
    {
        if ( !Core::positions.empty( ) )
        {

            char buf[ 256 ];
            sprintf_s( buf, _( "%dm/5m" ), ( int )Core::teleportdistance );

            // Calculate text size
            auto size = ImGui::CalcTextSize( buf );

            // Adjust position dynamically based on teleport distance
            ImVec2 centerPos = {
                ( Screen::GetWidth( ) / 2.f ) - ( size.x / 2.f ),
                ( Screen::GetHeight( ) / 2.f ) - ( size.y / 2.f )
            };

            // Draw centered text
            float clr = ImColor( CColor::rainbow( 0.5f ).r, CColor::rainbow( 0.5f ).g, CColor::rainbow( 0.5f ).b, CColor::rainbow( 0.5f ).a );
            Renderer::RenderTextOutline( centerPos, clr, ImColor( 0, 0, 0, 255 ), buf );

            Vector2 W2SPosition1, W2SPosition2;
            for ( int i = 0; i < Core::positions.size( ) - 1; i++ )
            {
                Vector3 position1 = Core::positions[ i ];
                Vector3 position2 = Core::positions[ i + 1 ];

                if ( Core::MainCamera->WorldToScreen( position1, W2SPosition1 ) && Core::MainCamera->WorldToScreen( position2, W2SPosition2 ) )
                {
                    ImDrawList* drawList = ImGui::GetBackgroundDrawList( );
                    float time = ( float )( i ) / ( float )( Core::positions.size( ) ); // Use the index to generate a "rainbow" effect
                    ImColor rainbowColor = ImColor::HSV( time, 1.0f, 1.0f ); // Convert the time to a color on the HSV color wheel

                    // Draw main line on top
                    drawList->AddLine( { W2SPosition1.x, W2SPosition1.y }, { W2SPosition2.x, W2SPosition2.y }, rainbowColor, 1.5f );
                    //ImGui::GetBackgroundDrawList()->AddLine({ W2SPosition1.x, W2SPosition1.y }, { W2SPosition2.x, W2SPosition2.y }, ImColor{ 255,0,0,255 }, 1.5);
                }
            }
        }
    }

    if ( DebugCamera::isDebugCameraEnabled )
    {
        std::string bu2f = _( "Debugging" );
        ImVec2 screenSize = ImGui::GetIO( ).DisplaySize; // Screen width & height
        ImVec2 textSize = ImGui::CalcTextSize( bu2f.c_str( ) );    // Text width & height

        // Offset from the center (negative Y moves it up)
        float offsetY = -20.0f;

        ImVec2 pos = {
            ( screenSize.x - textSize.x ) * 0.5f,       // Center X
            ( screenSize.y - textSize.y ) * 0.5f + offsetY // Center Y with upward offset
        };

        Renderer::RenderTextOutline( pos, ImColor( 255, 0, 0, 255 ), ImColor( 0, 0, 0 ), bu2f.c_str( ) );
    }


    if ( Settings::Local::AntiFlyKick )
    {
        auto screenWidth = Screen::GetWidth( );
        auto screenHeight = Screen::GetHeight( );
        auto screenCenter = ImVec2( screenWidth / 2.f, screenHeight / 6.f ); // Top center position
        float barHeight = 10.f; // Adjustable bar height
        float maxBarWidth = 250.f; // Adjustable max width
        float outlineThickness = 1.f; // Thickness of the black outline

        if ( flyhackDistanceHorizontal > 0.f || flyhackDistanceVertical > 0.f )
        {
            float percentage1 = flyhackDistanceHorizontal / 6.5f;
            float percentage2 = flyhackDistanceVertical / 3.f;

            auto color1 = ImGui::GetColorU32( ImLerp( ImColor( 32, 243, 32 ).Value, ImColor( 243, 32, 32 ).Value, percentage1 ) );
            auto color2 = ImGui::GetColorU32( ImLerp( ImColor( 32, 243, 32 ).Value, ImColor( 243, 32, 32 ).Value, percentage2 ) );

            auto barWidth1 = RemapClamped( percentage1, 0.f, 1.f, 2.f, maxBarWidth );
            auto barWidth2 = RemapClamped( percentage2, 0.f, 1.f, 2.f, maxBarWidth );

            auto* drawList = ImGui::GetBackgroundDrawList( );

            // Anchor bar to left of center
            float barStartX = screenCenter.x - ( maxBarWidth / 2.f );

            // Adjusted spacing values
            float bar1Y = screenCenter.y - 15.f; // moved closer to center
            float bar2Y = screenCenter.y + 5.f;  // moved closer to center

            // First bar (Horizontal)
            ImVec2 barPos1Min = { barStartX, bar1Y };
            ImVec2 barPos1Max = { barStartX + barWidth1, bar1Y + barHeight };

            // Outline
            ImVec2 outline1Min = { barPos1Min.x - outlineThickness, barPos1Min.y - outlineThickness };
            ImVec2 outline1Max = { barPos1Max.x + outlineThickness, barPos1Max.y + outlineThickness };
            drawList->AddRectFilled( outline1Min, outline1Max, IM_COL32( 0, 0, 0, 255 ) );

            // Bar
            drawList->AddRectFilled( barPos1Min, barPos1Max, color1 );

            // Second bar (Vertical)
            ImVec2 barPos2Min = { barStartX, bar2Y };
            ImVec2 barPos2Max = { barStartX + barWidth2, bar2Y + barHeight };

            // Outline
            ImVec2 outline2Min = { barPos2Min.x - outlineThickness, barPos2Min.y - outlineThickness };
            ImVec2 outline2Max = { barPos2Max.x + outlineThickness, barPos2Max.y + outlineThickness };
            drawList->AddRectFilled( outline2Min, outline2Max, IM_COL32( 0, 0, 0, 255 ) );

            // Bar
            drawList->AddRectFilled( barPos2Min, barPos2Max, color2 );
        }
    }

    //for (auto& conn : leftHandSkeleton)
    //{
    //    Vector3 parentPos = Core::LocalPlayer->GetBoneTransform(conn.parent)->GetLocalPosition();
    //    Vector3 childPos = Core::LocalPlayer->GetBoneTransform(conn.child)->GetLocalPosition();

    //    Vector2 parentScreen, childScreen;
    //    if (Core::MainCamera->WorldToScreen(parentPos, parentScreen) &&
    //        Core::MainCamera->WorldToScreen(childPos, childScreen))
    //    {
    //        ImGui::GetBackgroundDrawList()->AddLine(
    //            ImVec2(parentScreen.x, parentScreen.y),
    //            ImVec2(childScreen.x, childScreen.y),
    //            IM_COL32(0, 255, 0, 255), // green
    //            1.5f
    //        );
    //    }
    //}
}

void Drawing::DrawRaid()
{
    if (!Core::IsConnected)
        return;

    if (!Memory::IsValidCheck(Core::MainCamera))
        return;

    if (!Settings::Raid::Enabled)
        return;

    Vector3 currentLocalPosition = Core::LocalPlayer->GetTransform()->GetPosition();
    int fontSize = 12.f;
    char tmpStr[64]{};
    Vector2 screenPos{};

    const float iconSize = 20.f;
    const float iconSpacing = 4.f;

    for (const auto raid : Cache::raids)
    {
        auto dist = currentLocalPosition.Distance(raid.position);

        if (dist > Settings::Raid::Distance)
            continue;

        if (Core::MainCamera->WorldToScreen(raid.position, screenPos) == false)
            continue;

        bool hasAnyIcons = false;
        float totalIconWidth = 0;
        int iconCount = 0;

        for (int i = 0; i < (int)EffectType::Count; i++)
        {
            int effectCount = raid.effects[i].count;
            if (effectCount < 1)
                continue;

            bool shouldShow = false;
            switch ((EffectType)i)
            {
            case EffectType::C4:
                shouldShow = Settings::Raid::C4;
                break;
            case EffectType::Satchel:
                shouldShow = Settings::Raid::Satchel;
                break;
            case EffectType::Rocket:
                shouldShow = Settings::Raid::Rocket;
                break;
            case EffectType::RocketIncen:
                shouldShow = Settings::Raid::RocketIncendiary;
                break;
            case EffectType::ExplosiveAmmo:
                shouldShow = Settings::Raid::ExplosiveAmmo;
                break;
            case EffectType::MLRS:
                shouldShow = Settings::Raid::MLRS;
                break;
            case EffectType::Molotov:
                shouldShow = Settings::Raid::Molotov;
                break;
            case EffectType::HighVelocityRocket:
                shouldShow = Settings::Raid::HighVelocityRocket;
                break;
            default:
                shouldShow = false;
                break;
            }

            if (!shouldShow)
                continue;

            Texture2D* icon = RaidIcons::GetIcon((EffectType)i);
            if (icon && Memory::IsValidCheck(icon)) {
                totalIconWidth += iconSize;
                if (iconCount > 0) totalIconWidth += iconSpacing;
                iconCount++;
            }
        }

        Vector2 centerPos = screenPos;

        Vector2 infoPos = centerPos;
        infoPos.y += iconSize + 2;

        if (Settings::Raid::ShowGrid)
        {
            sprintf_s(tmpStr, _("%dm | G:%s"), (int)dist, TerrainMeta::GetGridFromPosTest(raid.position).c_str());
        }
        else
        {
            sprintf_s(tmpStr, _("%dm"), (int)dist);

        }
        float textWidth = ImGui::CalcTextSize(tmpStr).x;
        Vector2 centeredPos = { centerPos.x - textWidth / 2, infoPos.y };
        Renderer::RenderTextOutline({ centeredPos.x, centeredPos.y }, ImColor(255, 255, 255, 255), ImColor(0, 0, 0), tmpStr);


        Vector2 timingPos = infoPos;
        timingPos.y += fontSize - 2;

        if (Settings::Raid::ShowWhenStarted) {
            float secondsSinceStart = Time::GetRealtimeSinceStartup() - raid.startTime;
            if (secondsSinceStart >= 60.0f) {
                int minutes = (int)(secondsSinceStart / 60.0f);
                int seconds = (int)(secondsSinceStart) % 60;
                sprintf_s(tmpStr, _("Start %dm %ds ago"), minutes, seconds);
            }
            else {
                sprintf_s(tmpStr, _("Start %ds ago"), (int)secondsSinceStart);
            }

            float textWidth = ImGui::CalcTextSize(tmpStr).x;
            Vector2 centeredTimingPos = { centerPos.x - textWidth / 2, timingPos.y };
            Renderer::RenderTextOutline({ centeredTimingPos.x, centeredTimingPos.y }, ImColor(255, 255, 255, 255), ImColor(0, 0, 0), tmpStr);
            timingPos.y += fontSize - 2;
        }

        if (Settings::Raid::ShowLastExplosion) {
            float secondsSinceLastExpl = Time::GetRealtimeSinceStartup() - raid.lastExplosionTime;
            if (secondsSinceLastExpl >= 60.0f) {
                int minutes = (int)(secondsSinceLastExpl / 60.0f);
                int seconds = (int)(secondsSinceLastExpl) % 60;
                sprintf_s(tmpStr, _("Last Explo %dm %ds ago"), minutes, seconds);
            }
            else {
                sprintf_s(tmpStr, _("Last Explo %ds ago"), (int)secondsSinceLastExpl);
            }

            float textWidth = ImGui::CalcTextSize(tmpStr).x;
            Vector2 centeredTimingPos = { centerPos.x - textWidth / 2, timingPos.y };
            Renderer::RenderTextOutline({ centeredTimingPos.x, centeredTimingPos.y }, ImColor(255, 255, 255, 255), ImColor(0, 0, 0), tmpStr);
        }

        Vector2 currentIconPos = centerPos;
        if (iconCount > 0) {
            currentIconPos.x -= totalIconWidth / 2;
        }
        else {
            currentIconPos.x -= iconSize / 2;
        }

        for (int i = 0; i < (int)EffectType::Count; i++)
        {
            int effectCount = raid.effects[i].count;
            if (effectCount < 1)
                continue;

            bool shouldShow = false;
            switch ((EffectType)i)
            {
            case EffectType::C4:
                shouldShow = Settings::Raid::C4;
                break;
            case EffectType::Satchel:
                shouldShow = Settings::Raid::Satchel;
                break;
            case EffectType::Rocket:
                shouldShow = Settings::Raid::Rocket;
                break;
            case EffectType::RocketIncen:
                shouldShow = Settings::Raid::RocketIncendiary;
                break;
            case EffectType::ExplosiveAmmo:
                shouldShow = Settings::Raid::ExplosiveAmmo;
                break;
            case EffectType::MLRS:
                shouldShow = Settings::Raid::MLRS;
                break;
            case EffectType::Molotov:
                shouldShow = Settings::Raid::Molotov;
                break;
            case EffectType::HighVelocityRocket:
                shouldShow = Settings::Raid::HighVelocityRocket;
                break;
            default:
                shouldShow = true;
                break;
            }

            if (!shouldShow)
                continue;

            Texture2D* icon = RaidIcons::GetIcon((EffectType)i);
            if (icon && Memory::IsValidCheck(icon)) {
                ImGui::GetBackgroundDrawList()->AddImage(
                    (ImTextureID)icon,
                    ImVec2(currentIconPos.x, currentIconPos.y),
                    ImVec2(currentIconPos.x + iconSize, currentIconPos.y + iconSize),
                    ImVec2(0, 0),
                    ImVec2(1, 1),
                    ImColor(255, 255, 255, 255)
                );

                // how many of this explosion the raid has taken
                sprintf_s(tmpStr, _("x%d"), effectCount);
                Renderer::RenderTextOutline({ currentIconPos.x + (iconSize - ImGui::CalcTextSize(tmpStr).x) / 2, currentIconPos.y - fontSize }, ImColor(255, 255, 255, 255), ImColor(0, 0, 0), tmpStr);

                currentIconPos.x += iconSize + iconSpacing;
                hasAnyIcons = true;
            }
        }

        if (!hasAnyIcons) {
            Renderer::RenderTextOutline({ centerPos.x, centerPos.y }, *Settings::Raid::RaidColor.value.ToImColor(), ImColor(0, 0, 0), _("Raid"));
        }
    }

    static Timer timer{};

    if (timer.Expired(20.f))
    {
        decltype(Cache::raids)::iterator iter;

        for (iter = Cache::raids.begin(); iter != Cache::raids.end();)
        {
            float secondsSinceStart = Time::GetRealtimeSinceStartup() - iter->startTime;
            int   nSecondsSinceStart = (int)secondsSinceStart;

            int seconds = nSecondsSinceStart % 60;
            int minutes = (nSecondsSinceStart - seconds) / 60;

            if (Settings::Raid::MaxShowTime < minutes)
                iter = Cache::raids.erase(iter);
            else
                ++iter;
        }
    }
}

void Drawing::DrawDroppedItems( )
{
    if ( !Core::IsConnected )
        return;

    if ( !Settings::DroppedItems::Enabled )
        return;

    if ( !Memory::IsValidCheck( Core::LocalPlayer ) || !Memory::IsValidCheck( Core::MainCamera ) )
        return;
    char buf[ 48 ];

    for ( const auto& item : Cache::items )
    {
        if ( !Memory::IsValidCheck( item.entity ) )
            continue;

        if ( !Memory::IsValidCheck( item.namePool ) )
            continue;

        if ( item.distance > Settings::DroppedItems::Distance )
            continue;
        auto category = item.category;

        if ( category == ItemCategory::Weapon && !Settings::DroppedItems::ShowWeapons )
            continue;

        if ( category == ItemCategory::Ammunition && !Settings::DroppedItems::ShowAmmo )
            continue;

        if ( category == ItemCategory::Attire && !Settings::DroppedItems::ShowAttire )
            continue;

        if ( category == ItemCategory::Common && !Settings::DroppedItems::ShowCommon )
            continue;

        if ( category == ItemCategory::Food && !Settings::DroppedItems::ShowFood )
            continue;

        if ( category == ItemCategory::Items && !Settings::DroppedItems::ShowItems )
            continue;

        if ( category == ItemCategory::Medical && !Settings::DroppedItems::ShowMedical )
            continue;

        if ( category == ItemCategory::Misc && !Settings::DroppedItems::ShowMisc )
            continue;

        if ( category == ItemCategory::Resources && !Settings::DroppedItems::ShowResource )
            continue;

        if ( category == ItemCategory::Tool && !Settings::DroppedItems::ShowTool )
            continue;

        if ( category == ItemCategory::Traps && !Settings::DroppedItems::ShowTraps )
            continue;

        if ( category == ItemCategory::_Component && !Settings::DroppedItems::ShowComps )
            continue;

        if ( item.amount > 1 )
        {
            sprintf_s( buf, _( "%s (%dx)" ), item.namePool->c_str( ).c_str( ), item.amount );
            DrawDefault( buf, item.position,
                ( item.category == ItemCategory::Weapon ? *Settings::DroppedItems::WeaponColor.value.ToImColor( ) : *Settings::DroppedItems::OtherColor.value.ToImColor( ) ),
                item.distance );
        }
        else
        {
            DrawDefault( item.namePool->c_str( ).c_str( ), item.position,
                ( item.category == ItemCategory::Weapon ? *Settings::DroppedItems::WeaponColor.value.ToImColor( ) : *Settings::DroppedItems::OtherColor.value.ToImColor( ) ),
                item.distance );
        }
    }
}

void DesyncBar( )
{
    if ( !Core::IsConnected )
        return;

    const auto& LocalPlayer = Core::LocalPlayer;
    if ( !Memory::IsValidCheck( LocalPlayer ) )
        return;

    if ( Settings::Combat::Desync )
    {
        if ( Settings::Combat::DesyncKey.value.Active( ) )
        {
            auto desyncTime = Core::LocalPlayer->GetDesyncTimeClamped( 0.74f );
            auto desyncPercentage = std::clamp( desyncTime / 0.74f, 0.0f, 1.0f );

            if ( desyncPercentage > 0.0f ) {
                float red = 0.f, green = 0.f, blue = 0.f;

                // Determine color based on desync percentage
                if ( desyncPercentage < 0.5f ) {
                    red = std::clamp( desyncPercentage * 2.0f * 255.0f, 0.f, 255.f );
                    green = 255.0f;
                }
                else {
                    red = 255.0f;
                    green = std::clamp( ( 2.0f - desyncPercentage * 2.0f ) * 255.0f, 0.f, 255.f );
                }

                // Clamp percentage just in case
                desyncPercentage = std::min( desyncPercentage, 1.f );

                // Screen center for horizontal alignment
                Vector2 screenCenter = { Screen::GetWidth( ) / 2.f, 0.f };

                // Bar position & size (thin and long)
                float barWidth = 200.f;   // Make it longer
                float barHeight = 4.f;    // Thin bar
                float xPos = screenCenter.x - barWidth / 2.f;
                float yPos = 40.f;        // Distance from top of screen

                float roundingRadius = 2.f; // Small rounding

                // Black background
                ImGui::GetBackgroundDrawList( )->AddRectFilled(
                    ImVec2( xPos, yPos ),
                    ImVec2( xPos + barWidth, yPos + barHeight ),
                    IM_COL32( 0, 0, 0, 255 ),
                    roundingRadius
                );

                // Colored progress bar
                ImGui::GetBackgroundDrawList( )->AddRectFilled(
                    ImVec2( xPos, yPos ),
                    ImVec2( xPos + ( barWidth * desyncPercentage ), yPos + barHeight ),
                    IM_COL32( static_cast< int >( red ), static_cast< int >( green ), static_cast< int >( blue ), 255 ),
                    roundingRadius
                );
            }
        }
    }
}


void ChamHandler::Clear( )
{
    this->DiffuseShader = nullptr;
    this->DiffuseMat = nullptr;
    this->RainbowShader = nullptr;
    this->RainbowMat = nullptr;
    this->PinkShader = nullptr;
    this->PinkMat = nullptr;
    this->PinkOrangeShader = nullptr;
    this->PinkOrangeMat = nullptr;
    this->RedPinkShader = nullptr;
    this->RedPinkMat = nullptr;
}

void ChamHandler::SetIfNotExist( )
{
    if ( !this->DiffuseMat )
        this->DiffuseMat = Core::AetherChamsBundle->LoadAsset_2<Material>( ( _( "assets/export/diffuse.mat" ) ), ( void* )il2cpp::FindTypeObject( _( "Material" ), _( "UnityEngine" ) ) );

    if ( !this->DiffuseShader )
        this->DiffuseShader = Core::AetherChamsBundle->LoadAsset_2<Shader>( ( _( "assets/export/diffuse.shader" ) ), ( void* )il2cpp::FindTypeObject( _( "Shader" ), _( "UnityEngine" ) ) );

    // the rest carry their shader on the material
    auto cham = [ ]( const char* name, Material*& material, Shader*& shader )
    {
        if ( material )
            return;
        material = Core::AetherChamsBundle->LoadAsset_2<Material>( name, ( void* )il2cpp::FindTypeObject( _( "Material" ), _( "UnityEngine" ) ) );
        shader = Memory::IsValidCheck( material ) ? material->get_Shader( ) : nullptr;
    };

    cham( _( "assets/shaders/rainbow wireframe.mat" ), this->RainbowMat, this->RainbowShader );
    cham( _( "assets/shaders/pink.mat" ), this->PinkMat, this->PinkShader );
    cham( _( "assets/shaders/pinkorange.mat" ), this->PinkOrangeMat, this->PinkOrangeShader );
    cham( _( "assets/shaders/redpink.mat" ), this->RedPinkMat, this->RedPinkShader );
}

void ChamHandler::Pick( int type, Shader*& shader, Material*& material )
{
    switch ( type )
    {
    case 0: shader = RainbowShader; material = RainbowMat; break;
    case 1: shader = DiffuseShader; material = DiffuseMat; break;
    case 2: shader = PinkShader; material = PinkMat; break;
    case 3: shader = PinkOrangeShader; material = PinkOrangeMat; break;
    case 4: shader = RedPinkShader; material = RedPinkMat; break;
    default: shader = nullptr; material = nullptr; break;
    }
}

void DrawChams::DrawPlayers( BasePlayer* player )
{
    if ( !Memory::IsValidCheck( player ) )
        return;

    if ( !Memory::IsValidCheck( Core::AetherChamsBundle ) )
        return;

    if ( !Core::IsConnected )
        return;

    m_chamHandler->SetIfNotExist( );

    auto playerModel = player->get_playerModle( );
    if ( !Memory::IsValidCheck( playerModel ) )
        return;

    auto RendererList = playerModel->get_multiMesh( )->getrenderers( );

    for ( int i = 0; i < RendererList->GetSize( ); i++ ) {

        auto renderer = RendererList->GetArray( i );
        if ( !Memory::IsValidCheck( renderer ) )
            continue;

        auto material = renderer->get_material( );
        if ( !Memory::IsValidCheck( material ) )
            continue;

        if ( material->get_name( )->Contains2( _( L"night.vision.goggles" ) ) || material->get_name( )->Contains2( _( L"hat.miner" ) ) )
            continue;

        //Log("\n %ls", material->GetName()->m_buffer);

        auto shader = material->get_Shader( );
        if ( !Memory::IsValidCheck( shader ) )
            continue;


        Shader* chamShader = nullptr;
        Material* chamMaterial = nullptr;
        m_chamHandler->Pick( Settings::Chams::ChamsType, chamShader, chamMaterial );
        if ( !Memory::IsValidCheck( chamShader ) || !Memory::IsValidCheck( chamMaterial ) )
            continue;

        renderer->set_material( chamMaterial );
        material->set_Shader( chamShader );

        material->SetInt( UnityString::New( _( "_Cull" ) ), 0 );
        material->SetInt( UnityString::New( _( "_ZWrite" ) ), 1 );
        material->SetInt( UnityString::New( _( "_ZTest" ) ), 8 );
        //material->SetInt(UnityString::New(_("_OutlineWidth")), Settings::Players::Chams::OutlineWidth);

    }
}

void DrawChams::DrawHandChams( )
{
    if ( !Settings::Chams::HandChams )
        return;

    if ( !Memory::IsValidCheck( Core::AetherChamsBundle ) )
        return;

    if ( !Core::IsConnected )
        return;

    m_chamHandler->SetIfNotExist( );


    auto viewModel = BaseViewModel::Get( );
    if ( !Memory::IsValidCheck( viewModel ) )
        return;

    *( bool* )( reinterpret_cast< uintptr_t >( viewModel ) + Offsets::Field::BaseViewModel_useViewModelCamera ) = false;

    auto viewModelComponent = reinterpret_cast< Component* >( viewModel )->GetComponentsInChildren( il2cpp::FindTypeObject( _( "Renderer" ), _( "UnityEngine" ) ) );
    if ( !Memory::IsValidCheck( viewModelComponent ) )
        return;

    for ( int i = 0; i < viewModelComponent->GetSize( ); i++ )
    {
        auto Renderer__ = ( Renderer_* )viewModelComponent->Get( i );
        if ( !Memory::IsValidCheck( Renderer__ ) )
            continue;

        auto material = Renderer__->get_material( );
        if ( !Memory::IsValidCheck( material ) )
            continue;


        auto parts = [ & ]( const wchar_t* name ) {
            return material->get_name( )->Contains2( name );
            };


        bool ignore = parts( _( L"muzzle" ) ) || parts( _( L"vfx" ) ) || parts( _( L"pfx" ) ) || parts( _( L"flame" ) ) || parts( _( L"dot" ) ) || parts( _( L"sight" ) ) || parts( _( L"georeticle" ) )
            || parts( _( L"flashlight" ) ) || parts( _( L"laser" ) ) || parts( _( L"8x" ) ) || parts( _( L"beam" ) );
        if ( ignore )
            continue;

        bool isHands = parts( _( L"Hand" ) ) || parts( _( L"Arm" ) ) || parts( _( L"Glove" ) ) || parts( _( L"hoodie" ) ) || parts( _( L"glove" ) ) || parts( _( L"shirt" ) ) ||
            parts( _( L"Wetsuit" ) ) || parts( _( L"Hazmat" ) ) || parts( _( L"Nomad" ) ) || parts( _( L"Bunny" ) ) || parts( _( L"Surge" ) ) || parts( _( L"suit" ) ) || parts( _( L"Dracula" ) ) || parts( _( L"jacket" ) );


        if ( isHands && Settings::Chams::IgnoreHands )
            continue;

        Shader* chamShader = nullptr;
        Material* chamMaterial = nullptr;
        m_chamHandler->Pick( Settings::Chams::HandChamsType, chamShader, chamMaterial );
        if ( !Memory::IsValidCheck( chamShader ) || !Memory::IsValidCheck( chamMaterial ) )
            continue;

        Renderer__->set_material( chamMaterial );
        material->set_Shader( chamShader );
    }
}

void Drawing::DrawPlayers( )
{
    if ( !Core::IsConnected )
        return;

    if ( !Memory::IsValidCheck( Core::LocalPlayer ) || !Memory::IsValidCheck( Core::MainCamera ) )
        return;

    if ( isMapOpen )
        return;

    DrawSilentReload( );
    Other( );
    DesyncBar( );
    Drawing::DrawRaid( );
    Drawing::DrawDroppedItems( );
    MapRadar::DrawRadar( );
    MapRadar::DrawMinimap( );
    DrawPlayers::Draw( );
    DrawCorpses::Draw( );
    DrawOres::Draw( );
    DrawCollectable::Draw( );
    DrawVehicle::Draw( );
    DrawInventory::Draw( );
}