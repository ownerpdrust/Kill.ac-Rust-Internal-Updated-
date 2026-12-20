#include "pch.h"

ImVector< std::string > activebinders;

static ImGuiID listening = 0;

bool Binder( std::string label, KeyButton* v )
{
    static float listened = 0.f;
    const ImGuiID id = ImGui::GetID( label.c_str( ) );
    std::string buf_display = listening == id ? std::string( _( "..." ) ) : GetKeyString( v->buttonData.key );

    char temp[ 128 ];
    ImFormatString( temp, sizeof( temp ), _( "##%s" ), label.c_str( ) );

    if ( ImGui::InvisibleButton( temp, { ImGui::CalcTextSize( buf_display.c_str( ) ).x + GImGui->Style.FramePadding.x * 2, ImGui::GetFrameHeight( ) } ) ) {
        listening = id;
        listened = 0.f;
    }

    ImRect bb = GImGui->LastItemData.Rect;
    bool bound = false;

    if ( listening == id )
    {
        listened += ImGui::GetIO( ).DeltaTime;
        if ( listened > 0.1f )
        {
            int key = 0;
            for ( int i = 0; i < 3 && !key; ++i )
                if ( ImGui::GetIO( ).MouseReleased[ i ] )
                    key = ( int )KeyCode::mouse0 + i;

            for ( int iu = ( int )KeyCode::backspace; iu < ( int )KeyCode::mouse0 && !key; iu++ )
                if ( Input::GetKeyDown( iu ) )
                    key = iu;

            if ( !key && Input::GetKeyDown( ( int )KeyCode::mouse3 ) )
                key = ( int )KeyCode::mouse3;
            if ( !key && Input::GetKeyDown( ( int )KeyCode::mouse4 ) )
                key = ( int )KeyCode::mouse4;

            if ( key )
            {
                // escape clears the bind
                v->buttonData.key = key == ( int )KeyCode::escape ? KeyCode::none : ( KeyCode )key;
                v->buttonData.isToggled = false;
                listening = 0;
                bound = true;
            }
        }
    }

    ImGui::GetWindowDrawList( )->AddText( bb.Min + GImGui->Style.FramePadding, ImGui::GetColorU32( ImGuiCol_Text ), buf_display.c_str( ) );

    if ( ImGui::CalcTextSize( label.c_str( ), 0, 1 ).x > 0 ) {
        ImGui::SameLine( );
        ImGui::Text( label.c_str( ) );
    }

    return bound;
}

// 640 x 600, lana pixel at its native 13. The reference pictures are 4:3 stretched to 16:9, so their pixels aren't these
static constexpr ImU32 col_window = IM_COL32( 5, 5, 5, 255 );
static constexpr ImU32 col_panel = IM_COL32( 11, 11, 11, 255 );
static constexpr ImU32 col_title = IM_COL32( 164, 20, 48, 255 );
static constexpr ImU32 col_title_text = IM_COL32( 228, 194, 202, 255 );
static constexpr ImU32 col_tab = IM_COL32( 141, 17, 51, 255 );
static constexpr ImU32 col_tab_active = IM_COL32( 163, 21, 64, 255 );
static constexpr ImU32 col_tab_hover = IM_COL32( 184, 24, 69, 255 );
static constexpr ImU32 col_tab_text = IM_COL32( 206, 166, 176, 255 );
static constexpr ImU32 col_line = IM_COL32( 51, 20, 28, 255 );
static constexpr ImU32 col_underline = IM_COL32( 70, 32, 42, 255 );
static constexpr ImU32 col_header = IM_COL32( 62, 62, 62, 255 );
static constexpr ImU32 col_off = IM_COL32( 104, 104, 102, 255 );
static constexpr ImU32 col_on = IM_COL32( 176, 176, 176, 255 );
static constexpr ImU32 col_box = IM_COL32( 47, 47, 45, 255 );
static constexpr ImU32 col_box_on = IM_COL32( 128, 20, 50, 255 );
static constexpr ImU32 col_frame = IM_COL32( 28, 28, 28, 255 );

struct column { float x, y; }; // panel left edge, centre of the next row

static float TextWidth( const char* text )
{
    return fonts::esp->CalcTextSizeA( 13.f, FLT_MAX, 0.f, text ).x;
}

static void Text( float x, float cy, ImU32 col, const char* text )
{
    ImGui::GetWindowDrawList( )->AddText( fonts::esp, 13.f, { floorf( x ), floorf( cy - 6.5f ) }, col, text );
}

static bool BeginList( const char* id, ImVec2 pos )
{
    ImGui::SetNextWindowPos( pos );
    ImGui::PushStyleVar( ImGuiStyleVar_WindowPadding, { 1.f, 1.f } );
    ImGui::PushStyleVar( ImGuiStyleVar_PopupBorderSize, 1.f );
    ImGui::PushStyleColor( ImGuiCol_PopupBg, col_panel );
    ImGui::PushStyleColor( ImGuiCol_Border, col_underline );
    const bool open = ImGui::BeginPopup( id );
    if ( !open )
    {
        ImGui::PopStyleColor( 2 );
        ImGui::PopStyleVar( 2 );
    }
    return open;
}

static void EndList( )
{
    ImGui::EndPopup( );
    ImGui::PopStyleColor( 2 );
    ImGui::PopStyleVar( 2 );
}

static bool ListRow( const char* text, float width, bool selected )
{
    const ImVec2 row = ImGui::GetCursorScreenPos( );
    const bool pressed = ImGui::InvisibleButton( text, { width, 19.f } );
    ImDrawList* draw = ImGui::GetWindowDrawList( );
    if ( ImGui::IsItemHovered( ) )
        draw->AddRectFilled( row, { row.x + width, row.y + 19.f }, col_tab );
    if ( selected )
        draw->AddRectFilled( row, { row.x + 3.f, row.y + 19.f }, col_tab_active );
    Text( row.x + 9.f, row.y + 9.5f, selected || ImGui::IsItemHovered( ) ? col_on : col_off, text );
    if ( pressed )
        ImGui::CloseCurrentPopup( );
    return pressed;
}

static bool Tab( const char* label, ImVec2 origin, float x0, float x1, float y0, float y1, bool selected )
{
    const ImVec2 min{ origin.x + x0, origin.y + y0 }, max{ origin.x + x1, origin.y + y1 };
    ImGui::SetCursorScreenPos( min );
    const bool pressed = ImGui::InvisibleButton( label, { x1 - x0, y1 - y0 } );
    const ImU32 col = ImGui::IsItemHovered( ) ? col_tab_hover : selected ? col_tab_active : col_tab;
    ImGui::GetWindowDrawList( )->AddRectFilled( min, max, col, 4.f, ImDrawFlags_RoundCornersTop );
    Text( ( min.x + max.x - TextWidth( label ) ) * 0.5f, ( min.y + max.y ) * 0.5f, col_tab_text, label );
    return pressed;
}

static void KeyText( const column& c, float cy, KeyButton* key, bool modes )
{
    ImGui::PushID( "key" );
    KeyButtonData& data = key->buttonData;
    const std::string shown = listening == ImGui::GetID( "##key" ) ? std::string( _( "..." ) )
        : data.type == TriggerType::ALWAYS_ON ? std::string( _( "on" ) ) : GetKeyString( data.key );
    ImGui::PushStyleColor( ImGuiCol_Text, col_off );
    const ImVec2 pos{ floorf( c.x + 286.f - TextWidth( shown.c_str( ) ) ), floorf( cy - 6.5f ) };
    ImGui::SetCursorScreenPos( pos );
    // Binder writes the bound key; "on" is written over its empty string
    if ( data.type == TriggerType::ALWAYS_ON && listening != ImGui::GetID( "##key" ) )
    {
        if ( ImGui::InvisibleButton( "##always", { TextWidth( shown.c_str( ) ), 13.f } ) )
            data.type = TriggerType::HOLD;
        Text( pos.x, cy, col_off, shown.c_str( ) );
    }
    else
        Binder( "##key", key );
    ImGui::PopStyleColor( );

    if ( modes )
    {
        if ( ImGui::IsItemClicked( ImGuiMouseButton_Right ) )
            ImGui::OpenPopup( "##mode" );
        if ( BeginList( "##mode", { c.x + 222.f, pos.y + 15.f } ) )
        {
            const struct { const char* name; TriggerType type; } choices[ ] = {
                { "Hold", TriggerType::HOLD }, { "Toggle", TriggerType::TOGGLE }, { "Always On", TriggerType::ALWAYS_ON } };
            for ( const auto& choice : choices )
                if ( ListRow( choice.name, 64.f, data.type == choice.type ) )
                {
                    data.type = choice.type;
                    data.isToggled = false;
                }
            EndList( );
        }
    }
    ImGui::PopID( );
}

static void Swatch( const column& c, float cy, CColor* color )
{
    float* rgba = color->to_array( );
    const ImVec2 min{ c.x + 255.f, floorf( cy ) - 6.f };
    ImGui::SetCursorScreenPos( min );
    if ( ImGui::InvisibleButton( "##color", { 24.f, 11.f } ) )
        ImGui::OpenPopup( "##pick" );
    ImGui::GetWindowDrawList( )->AddRectFilled( min, { min.x + 24.f, min.y + 11.f }, ImColor( rgba[ 0 ], rgba[ 1 ], rgba[ 2 ] ) );
    ImGui::PushStyleVar( ImGuiStyleVar_WindowPadding, { 6.f, 6.f } );
    if ( ImGui::BeginPopup( "##pick" ) )
    {
        ImGui::ColorPicker4( "##picker", rgba, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoInputs );
        ImGui::EndPopup( );
    }
    ImGui::PopStyleVar( );
}

static void Check( column& c, const char* label, bool* value, CColor* color = nullptr, KeyButton* key = nullptr, bool modes = true )
{
    const float cy = c.y;
    c.y += 19.f;
    ImGui::PushID( label );
    ImGui::SetCursorScreenPos( { c.x + 21.f, floorf( cy - 9.5f ) } );
    if ( ImGui::InvisibleButton( "##box", { 21.f + TextWidth( label ), 19.f } ) )
        *value = !*value;
    ImGui::GetWindowDrawList( )->AddRectFilled( { c.x + 21.f, floorf( cy ) - 5.f }, { c.x + 31.f, floorf( cy ) + 5.f }, *value ? col_box_on : col_box );
    Text( c.x + 42.f, cy, *value ? col_on : col_off, label );
    if ( key )
        KeyText( c, cy, key, modes );
    if ( color )
        Swatch( c, cy, color );
    ImGui::PopID( );
}

static void Slider( column& c, const char* label, float* value, float lo, float hi, const char* format )
{
    const float cy = c.y;
    c.y += 34.f;
    char shown[ 32 ];
    ImFormatString( shown, sizeof( shown ), format, *value );
    Text( c.x + 19.f, cy, col_off, label );
    Text( c.x + 217.f - TextWidth( shown ), cy, col_off, shown );

    const ImVec2 min{ c.x + 21.f, floorf( cy ) + 10.f };
    ImGui::PushID( label );
    ImGui::SetCursorScreenPos( min );
    ImGui::InvisibleButton( "##slider", { 196.f, 10.f } );
    if ( ImGui::IsItemActive( ) )
        *value = lo + ImClamp( ( ImGui::GetIO( ).MousePos.x - min.x ) / 196.f, 0.f, 1.f ) * ( hi - lo );
    ImGui::PopID( );

    const float t = ImClamp( ( *value - lo ) / ( hi - lo ), 0.f, 1.f );
    ImGui::GetWindowDrawList( )->AddRectFilled( min, { min.x + 196.f, min.y + 10.f }, col_frame );
    if ( t > 0.f )
        ImGui::GetWindowDrawList( )->AddRectFilled( min, { min.x + 196.f * t, min.y + 10.f }, col_box_on );
}

static void Slider( column& c, const char* label, int* value, int lo, int hi, const char* format )
{
    float f = static_cast< float >( *value );
    Slider( c, label, &f, static_cast< float >( lo ), static_cast< float >( hi ), format );
    *value = static_cast< int >( f + 0.5f );
}

// drawn here: this ImGui's own combo places its label and box itself. No picture of the
// original one exists, so it follows the rest of the menu: a flat bar with a red end
static void Combo( column& c, const char* label, int* value, const char* items )
{
    const float cy = c.y;
    c.y += 43.f;
    Text( c.x + 19.f, cy, col_off, label );

    std::vector< const char* > list;
    for ( const char* item = items; *item; item += strlen( item ) + 1 )
        list.push_back( item );

    const ImVec2 min{ c.x + 21.f, floorf( cy ) + 10.f };
    ImGui::PushID( label );
    ImGui::SetCursorScreenPos( min );
    if ( ImGui::InvisibleButton( "##combo", { 196.f, 20.f } ) )
        ImGui::OpenPopup( "##list" );

    const bool hot = ImGui::IsItemHovered( );
    ImDrawList* draw = ImGui::GetWindowDrawList( );
    draw->AddRectFilled( min, { min.x + 196.f, min.y + 20.f }, col_frame );
    draw->AddRectFilled( { min.x + 176.f, min.y }, { min.x + 196.f, min.y + 20.f }, hot ? col_tab_hover : col_tab );
    draw->AddTriangleFilled( { min.x + 182.f, min.y + 8.f }, { min.x + 190.f, min.y + 8.f }, { min.x + 186.f, min.y + 13.f }, col_tab_text );
    if ( *value >= 0 && *value < static_cast< int >( list.size( ) ) )
        Text( min.x + 8.f, min.y + 10.f, col_on, list[ *value ] );

    if ( BeginList( "##list", { min.x, min.y + 21.f } ) )
    {
        for ( int i = 0; i < static_cast< int >( list.size( ) ); ++i )
        {
            ImGui::PushID( i );
            if ( ListRow( list[ i ], 194.f, i == *value ) )
                *value = i;
            ImGui::PopID( );
        }
        EndList( );
    }
    ImGui::PopID( );
}

static bool Button( column& c, const char* label )
{
    const float cy = c.y;
    c.y += 31.f;
    return Tab( label, { c.x, cy }, 21.f, 118.f, -10.f, 13.f, false );
}

static void BeginPanel( const char* id, ImVec2 pos, float width, const char* header, column& c, bool right )
{
    ImGui::GetWindowDrawList( )->AddRectFilled( pos, { pos.x + width, pos.y + 483.f }, col_panel );
    ImGui::SetCursorScreenPos( pos );
    ImGui::BeginChild( id, { width, 483.f }, false, ImGuiWindowFlags_NoBackground );
    const ImVec2 origin = ImGui::GetCursorScreenPos( ); // moves with the scroll
    c = { origin.x - ( right ? 1.f : 0.f ), origin.y + 47.5f };
    Text( c.x + 19.f, origin.y + 20.f, col_header, header );
    ImGui::GetWindowDrawList( )->AddLine( { c.x + 20.f, origin.y + 30.f }, { c.x + 287.f, origin.y + 30.f }, col_underline );
}

static void EndPanel( const column& c )
{
    ImGui::SetCursorScreenPos( { c.x, c.y - 10.f } ); // lets a long panel scroll
    ImGui::Dummy( { 1.f, 1.f } );
    ImGui::EndChild( );
}

// once a frame, so a toggle key flips once however often Active() is asked
static void UpdateToggleKeys( )
{
    TKO* binds[ ] = {
        &Settings::Combat::AimbotKey.value, &Settings::Combat::AutoShootKey.value, &Settings::Combat::DoubleTapKey.value,
        &Settings::Combat::DesyncKey.value, &Settings::Combat::SilentMeleeKey.value,
        &Settings::Local::FlyHackKey.value, &Settings::Local::InteractiveDebugKey.value, &Settings::Local::ZoomKey.value,
        &Settings::Local::AutoRefillJackHammerKey.value, &Settings::Local::TeleportKey.value,
        &Settings::Local::CorpseLooterKey.value, &Settings::Local::InstantLootBoxKey.value,
        &Settings::Movement::SpeedhackKey.value, &Settings::Movement::SilentWalkKey.value };

    bool typing = false;
    for ( TKO* bind : binds )
    {
        KeyButtonData& data = bind->key.buttonData;
        if ( data.type != TriggerType::TOGGLE || !Input::GetKeyDown( data.key ) )
            continue;
        // asked only on a press: the game's cursor being up means a menu or chat has the keys
        typing = typing || Cursor::get_visible( );
        if ( !typing )
            data.isToggled = !data.isToggled;
    }
}

// the player picked in the Players tab
static std::string selected_player;

static void PlayerRows( column& c )
{
    if ( Core::PlayerList.empty( ) )
    {
        Text( c.x + 21.f, c.y, col_off, _( "no players seen yet" ) );
        return;
    }

    for ( const PlayerListStruct& player : Core::PlayerList )
    {
        const float cy = c.y;
        c.y += 19.f;
        const bool picked = selected_player == player.steamId;
        const bool friended = Core::AimbotIgnoreList.count( player.steamId ) != 0;
        const bool priority = Core::AimbotPrioritySteamID == player.steamId;

        ImGui::PushID( player.steamId.c_str( ) );
        const ImVec2 min{ c.x + 21.f, floorf( cy - 9.5f ) };
        ImGui::SetCursorScreenPos( min );
        if ( ImGui::InvisibleButton( "##player", { 266.f, 19.f } ) )
            selected_player = player.steamId;

        ImDrawList* draw = ImGui::GetWindowDrawList( );
        if ( picked || ImGui::IsItemHovered( ) )
            draw->AddRectFilled( min, { min.x + 266.f, min.y + 19.f }, picked ? col_tab : col_frame );

        // a long name stops short of the columns on the right
        draw->PushClipRect( min, { min.x + 171.f, min.y + 19.f }, true );
        Text( min.x + 3.f, cy, picked ? col_on : col_off, player.name.c_str( ) );
        draw->PopClipRect( );

        const std::string tag = priority ? _( "priority" ) : friended ? _( "friend" ) : "";
        if ( !tag.empty( ) )
            Text( c.x + 240.f - TextWidth( tag.c_str( ) ), cy, col_on, tag.c_str( ) );
        Text( c.x + 286.f - TextWidth( player.lastSeenGrid.c_str( ) ), cy, picked ? col_on : col_off, player.lastSeenGrid.c_str( ) );
        ImGui::PopID( );
    }
}

static void PlayerOptions( column& c )
{
    const auto player = std::find_if( Core::PlayerList.begin( ), Core::PlayerList.end( ),
        [ ]( const PlayerListStruct& p ) { return p.steamId == selected_player; } );
    if ( player == Core::PlayerList.end( ) )
    {
        Text( c.x + 21.f, c.y, col_off, _( "pick a player on the left" ) );
        return;
    }

    auto line = [ &c ]( ImU32 col, const std::string& text )
    {
        Text( c.x + 21.f, c.y, col, text.c_str( ) );
        c.y += 19.f;
    };

    // how far off they are, if the client still has them
    std::string distance = _( "out of sight" );
    for ( const auto& seen : Cache::players )
        if ( seen.steamID == player->steamId )
            distance = std::to_string( static_cast< int >( seen.distance ) ) + "m";

    line( col_on, player->name );
    line( col_off, std::string( _( "Steam ID  " ) ) + player->steamId );
    line( col_off, std::string( _( "Last seen  " ) ) + player->lastSeenGrid );
    line( col_off, std::string( _( "Distance  " ) ) + distance );
    c.y += 9.f;

    bool friended = Core::AimbotIgnoreList.count( player->steamId ) != 0;
    bool priority = Core::AimbotPrioritySteamID == player->steamId;

    const bool was_friend = friended;
    Check( c, _( "Friend (never aimed at)" ), &friended );
    if ( friended != was_friend )
    {
        player->isFriend = friended;
        if ( friended )
        {
            Core::AimbotIgnoreList.insert( player->steamId );
            if ( priority )
                Core::AimbotPrioritySteamID.clear( );
            priority = false;
        }
        else
            Core::AimbotIgnoreList.erase( player->steamId );
    }

    const bool was_priority = priority;
    Check( c, _( "Priority Target" ), &priority );
    if ( priority != was_priority )
    {
        if ( priority )
        {
            Core::AimbotPrioritySteamID = player->steamId;
            Core::AimbotIgnoreList.erase( player->steamId );
            player->isFriend = false;
        }
        else
            Core::AimbotPrioritySteamID.clear( );
    }

    c.y += 9.f;
    if ( Button( c, _( "Copy SteamID" ) ) )
        ImGui::SetClipboardText( player->steamId.c_str( ) );
    if ( Button( c, _( "Copy Name" ) ) )
        ImGui::SetClipboardText( player->name.c_str( ) );
}

// text with the thin black edge the reference has
static void OutlinedText( ImDrawList* draw, float x, float y, ImU32 col, const char* text )
{
    const ImVec2 offsets[ ] = { { -1.f, 0.f }, { 1.f, 0.f }, { 0.f, -1.f }, { 0.f, 1.f } };
    for ( const ImVec2& o : offsets )
        draw->AddText( fonts::esp, 13.f, { x + o.x, y + o.y }, IM_COL32( 0, 0, 0, 200 ), text );
    draw->AddText( fonts::esp, 13.f, { x, y }, col, text );
}

// watermark top left, what's switched on top right
static void DrawHud( )
{
    ImDrawList* draw = ImGui::GetBackgroundDrawList( );

    if ( Settings::Local::Watermark )
    {
        const std::string mark = _( "Rust Public" );
        OutlinedText( draw, 9.f, 11.f, IM_COL32( 255, 255, 255, 255 ), mark.c_str( ) );
    }

    if ( !Settings::Local::FeatureList )
        return;

    const std::pair< bool, std::string > features[ ] = {
        { Settings::Combat::SimulateProjectile, _( "SimulateProjectile" ) }, { Settings::Local::NoPlayerCollisions, _( "NoPlayerCollisions" ) },
        { Settings::Combat::IncreaseVelocity, _( "IncreaseVelocity" ) }, { Settings::Combat::SilentReloadIcon, _( "SilentReloadIcon" ) },
        { Settings::Combat::IgnoreSleepers, _( "IgnoreSleepers" ) }, { Settings::Combat::BulletTeleport, _( "BulletTeleport" ) },
        { Settings::Combat::BulletTracers, _( "BulletTracers" ) }, { Settings::Combat::VisibleCheck, _( "VisibleCheck" ) },
        { Settings::Combat::SilentReload, _( "SilentReload" ) }, { Settings::Combat::GlassHitBox, _( "GlassHitBox" ) },
        { Settings::Combat::Target360, _( "Target360" ) }, { Settings::Local::AdminFlags, _( "AdminFlags" ) },
        { Settings::Movement::OmniSprint, _( "OmniSprint" ) }, { Settings::Local::AntiFlyKick, _( "AntiFlyKick" ) },
        { Settings::Movement::InfiniteJump, _( "InfiniteJmp" ) }, { Settings::Movement::SpiderMan, _( "SpiderMan" ) },
        { Settings::Combat::DoubleTap, _( "DoubleTap" ) }, { Settings::Combat::AutoShoot, _( "AutoShoot" ) },
        { Settings::Combat::InstantHit, _( "InstantHit" ) }, { Settings::Local::FlyHack, _( "FlyHack" ) },
        { Settings::Combat::Desync, _( "Desync" ) }, { Settings::Combat::Aimbot, _( "Aimbot" ) },
        { Settings::Combat::Pierce, _( "Pierce" ) }, { Settings::Local::NoFall, _( "NoFall" ) },
        { Settings::Movement::Speedhack, _( "Speedhack" ) }, { Settings::Movement::SilentWalk, _( "SilentWalk" ) },
        { Settings::Local::WalkOnWater, _( "WalkOnWater" ) }, { Settings::Local::SpinBot, _( "Spinbot" ) },
        { Settings::Local::InstantLoot, _( "InstantLoot" ) }, { Settings::Weapon::InstantEoka, _( "InstantEoka" ) },
        { Settings::Weapon::Automatic, _( "Automatic" ) }, { Settings::Weapon::AlwaysShoot, _( "AlwaysShoot" ) },
        { Settings::Weapon::NoSpread, _( "SpreadChanger" ) }, { Settings::Combat::SilentMelee, _( "SilentMelee" ) },
        { Settings::Combat::PatrolMagic, _( "PatrolMagic" ) }, { Settings::Combat::MountedMagic, _( "MountedMagic" ) } };

    std::vector< std::pair< float, const char* > > on;
    for ( const auto& feature : features )
        if ( feature.first )
            on.push_back( { TextWidth( feature.second.c_str( ) ), feature.second.c_str( ) } );
    // longest first
    std::stable_sort( on.begin( ), on.end( ), [ ]( const auto& a, const auto& b ) { return a.first > b.first; } );

    const float right = ImGui::GetIO( ).DisplaySize.x - 12.f;
    const float flow = static_cast< float >( ImGui::GetTime( ) ) * 0.1f;
    for ( size_t i = 0; i < on.size( ); ++i )
    {
        const float hue = fmodf( flow + i * 0.055f, 1.f );
        OutlinedText( draw, floorf( right - on[ i ].first ), 9.f + i * 16.f, ImColor::HSV( hue, 0.85f, 0.95f ), on[ i ].second );
    }
}

void GUI::Render( )
{
    DrawHud( );
    UpdateToggleKeys( );

    if ( Input::GetKeyDown( KeyCode::insert ) )
    {
        menu_open = !menu_open;
    }

    if ( !menu_open )
        return;

    static int tab = 0, combat_tab = 0, visual_tab = 0, misc_tab = 0;

    ImGui::PushStyleVar( ImGuiStyleVar_WindowPadding, { 0.f, 0.f } );
    ImGui::PushStyleVar( ImGuiStyleVar_WindowBorderSize, 0.f );
    ImGui::PushStyleVar( ImGuiStyleVar_WindowRounding, 0.f );
    ImGui::PushStyleVar( ImGuiStyleVar_ItemSpacing, { 0.f, 0.f } );
    ImGui::PushStyleVar( ImGuiStyleVar_FramePadding, { 0.f, 0.f } );
    ImGui::PushStyleVar( ImGuiStyleVar_ScrollbarSize, 5.f );
    ImGui::PushStyleColor( ImGuiCol_WindowBg, col_window );
    ImGui::PushStyleColor( ImGuiCol_ScrollbarBg, 0 );
    ImGui::PushStyleColor( ImGuiCol_ScrollbarGrab, col_line );
    ImGui::PushFont( fonts::esp );

    ImGui::SetNextWindowPos( { 108.f, 80.f }, ImGuiCond_FirstUseEver );
    ImGui::SetNextWindowSize( { 640.f, 600.f } );
    ImGui::Begin( _( "gui" ), 0, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollWithMouse );
    {
        const ImVec2 o = ImGui::GetWindowPos( );
        ImDrawList* draw = ImGui::GetWindowDrawList( );

        draw->AddRectFilled( o, { o.x + 640.f, o.y + 19.f }, col_title );
        const std::string title = _( "Rust Public" );
        Text( o.x + ( 640.f - TextWidth( title.c_str( ) ) ) * 0.5f, o.y + 9.5f, col_title_text, title.c_str( ) );

        const std::string tabs[ ] = { _( "Combat" ), _( "Visuals" ), _( "Misc" ), _( "Config" ), _( "Players" ), _( "Radar" ) };
        const float tab_x[ ][ 2 ] = { { 12, 68 }, { 77, 128 }, { 139, 179 }, { 190, 238 }, { 248, 302 }, { 313, 360 } };
        ImGui::PushID( "tabs" );
        for ( int i = 0; i < 6; ++i )
            if ( Tab( tabs[ i ].c_str( ), o, tab_x[ i ][ 0 ], tab_x[ i ][ 1 ], 27.f, 47.f, tab == i ) )
                tab = i;
        ImGui::PopID( );
        draw->AddLine( { o.x + 12.f, o.y + 50.f }, { o.x + 622.f, o.y + 50.f }, col_line );

        ImGui::PushID( "subtabs" );
        if ( tab == 0 )
        {
            const std::string names[ ] = { _( "Aimbot" ), _( "Other" ), _( "Exploits" ) };
            float x = 12.f;
            for ( int i = 0; i < 3; ++i )
            {
                const float width = TextWidth( names[ i ].c_str( ) ) + 11.f;
                if ( Tab( names[ i ].c_str( ), o, x, x + width, 60.f, 83.f, combat_tab == i ) )
                    combat_tab = i;
                x += width + 11.f;
            }
        }
        else if ( tab == 1 )
        {
            const std::string names[ ] = { _( "Players" ), _( "Chams" ), _( "World" ), _( "Vehicles" ), _( "Ore" ), _( "Collectable" ),
                                           _( "Base" ), _( "Raid" ), _( "Animals" ), _( "Crate" ), _( "Traps" ) };
            const float sub_x[ ][ 2 ] = { { 12, 58 }, { 67, 111 }, { 121, 158 }, { 169, 217 }, { 228, 256 }, { 266, 326 },
                                          { 337, 371 }, { 381, 413 }, { 422, 469 }, { 479, 518 }, { 528, 568 } };
            for ( int i = 0; i < 11; ++i )
                if ( Tab( names[ i ].c_str( ), o, sub_x[ i ][ 0 ], sub_x[ i ][ 1 ], 60.f, 83.f, visual_tab == i ) )
                    visual_tab = i;
        }
        else if ( tab == 2 )
        {
            if ( Tab( _( "Local" ), o, 12.f, 47.f, 60.f, 83.f, misc_tab == 0 ) )
                misc_tab = 0;
            if ( Tab( _( "Weapon" ), o, 58.f, 105.f, 60.f, 83.f, misc_tab == 1 ) )
                misc_tab = 1;
        }
        ImGui::PopID( );
        if ( tab < 3 )
            draw->AddLine( { o.x + 12.f, o.y + 87.f }, { o.x + 622.f, o.y + 87.f }, col_line );

        const int page = tab * 100 + ( tab == 0 ? combat_tab : tab == 1 ? visual_tab : tab == 2 ? misc_tab : 0 );
        const ImVec2 left{ o.x + 12.f, o.y + 100.f }, right{ o.x + 326.f, o.y + 100.f };
        column c;

        // ---- left panel
        ImGui::PushID( page );
        BeginPanel( "##left", left, 308.f, _( "Main" ), c, false );
        switch ( page )
        {
        case 0:
            Check( c, _( "Silent Aimbot" ), &Settings::Combat::Aimbot.value, nullptr, &Settings::Combat::AimbotKey.value.key );
            if ( Settings::Combat::Aimbot )
                Settings::Combat::MemoryAimbot.value = false;
            Combo( c, _( "Bones" ), &Settings::Combat::AimBone.value, _( "head\0neck\0spine\0pelvis\0" ) );
            Check( c, _( "Simulate Projectiles" ), &Settings::Combat::SimulateProjectile.value );
            Check( c, _( "Draw Fov" ), &Settings::Combat::FOVCircle.value, &Settings::Combat::FOVCircleColor.value );
            if ( Settings::Combat::FOVCircle )
                Slider( c, _( "Fov" ), &Settings::Combat::AimbotFOV.value, 0.f, 1000.f, _( "%.0f%%" ) );
            Slider( c, _( "Hitchance" ), &Settings::Combat::AimbotAccuracy.value, 0.f, 100.f, _( "%.0f%%" ) );
            Check( c, _( "Visible Check" ), &Settings::Combat::VisibleCheck.value );
            break;
        case 1:
            Check( c, _( "Ignore NPC" ), &Settings::Combat::IgnoreNPC.value );
            Check( c, _( "Ignore Sleeper" ), &Settings::Combat::IgnoreSleepers.value );
            Check( c, _( "Ignore Team" ), &Settings::Combat::IgnoreTeam.value );
            Check( c, _( "Ignore Wounded" ), &Settings::Combat::IgnoreWounded.value );
            break;
        case 2:
            Check( c, _( "Bullet Teleport" ), &Settings::Combat::BulletTeleport.value );
            if ( Settings::Combat::BulletTeleport )
            {
                Combo( c, _( "Bullet Teleport Hitbox" ), &Settings::Combat::BulletTPHixBox.value, _( "head\0neck\0chest\0spine\0random\0" ) );
                Check( c, _( "Custom Hit Material" ), &Settings::Combat::GlassHitBox.value );
            }
            Check( c, _( "Fast Bullets" ), &Settings::Combat::IncreaseVelocity.value );
            if ( Settings::Combat::IncreaseVelocity )
                Slider( c, _( "Bullets Speed" ), &Settings::Combat::projectilespeed.value, 0.f, 1.495f, _( "%.3f" ) );
            // Check( c, _( "Patrol Magic" ), &Settings::Combat::PatrolMagic.value );
            // Check( c, _( "Mounted Magic" ), &Settings::Combat::MountedMagic.value );
            Check( c, _( "Instant Hit" ), &Settings::Combat::InstantHit.value );
            Check( c, _( "Pierce" ), &Settings::Combat::Pierce.value );
            Check( c, _( "Silent Melee" ), &Settings::Combat::SilentMelee.value, nullptr, &Settings::Combat::SilentMeleeKey.value.key );
            break;
        case 100:
            Check( c, _( "Box" ), &Settings::Players::BoxEsp.value, &Settings::Players::BoxColor.value );
            Check( c, _( "Name" ), &Settings::Players::NameEsp.value, &Settings::Players::NameColor.value );
            Check( c, _( "Weapon" ), &Settings::Players::HeldEsp.value, &Settings::Players::WeaponColor.value );
            Check( c, _( "Skeleton" ), &Settings::Players::SkeletonEsp.value, &Settings::Players::SkeletonColor.value );
            Check( c, _( "Distance" ), &Settings::Players::DistanceEsp.value, &Settings::Players::DistanceColor.value );
            Check( c, _( "Steam ID" ), &Settings::Players::SteamID.value, &Settings::Players::SteamIDColor.value );
            // Check( c, _( "Team ID" ), &Settings::Players::TeamID.value ); // Reason Was removed in a update it stopped being networked
            Check( c, _( "Hotbar" ), &Settings::Players::PlayerInventory.value );
            if ( Settings::Players::PlayerInventory )
                Combo( c, _( "Hotbar Style" ), &Settings::Players::HotbarStyle.value, _( "New\0Classic\0" ) );
            {
                // a colour with no toggle of its own
                const float cy = c.y;
                c.y += 19.f;
                Text( c.x + 42.f, cy, col_off, _( "Visible Color" ) );
                Swatch( c, cy, &Settings::Players::ColorVisible.value );
            }
            break;
        case 101:
            Check( c, _( "Player Chams" ), &Settings::Chams::ChamsEnabled.value );
            if ( Settings::Chams::ChamsEnabled )
                Combo( c, _( "Player Chams Type" ), &Settings::Chams::ChamsType.value, _( "rainbow wireframe\0trippy\0pink\0pink orange\0red pink\0" ) );
            break;
        case 102:
            Check( c, _( "Corpses" ), &Settings::Corpse::Enabled.value, &Settings::Corpse::CorpseColor.value );
            if ( Settings::Corpse::Enabled )
            {
                Check( c, _( "Corpses Name" ), &Settings::Corpse::Name.value );
                Slider( c, _( "Corpses Distance" ), &Settings::Corpse::Distance.value, 0, 1000, _( "%.0fm" ) );
            }
            Check( c, _( "Backpacks" ), &Settings::Backpacks::Enabled.value, &Settings::Backpacks::BackpackColor.value );
            if ( Settings::Backpacks::Enabled )
                Slider( c, _( "Backpacks Distance" ), &Settings::Backpacks::Distance.value, 0, 1000, _( "%.0fm" ) );
            Check( c, _( "Dropped Iteems" ), &Settings::DroppedItems::Enabled.value );
            if ( Settings::DroppedItems::Enabled )
            {
                Check( c, _( "Show Weapons" ), &Settings::DroppedItems::ShowWeapons.value );
                Check( c, _( "Show Ammo" ), &Settings::DroppedItems::ShowAmmo.value );
                Check( c, _( "Show Attire" ), &Settings::DroppedItems::ShowAttire.value );
                Check( c, _( "Show Common" ), &Settings::DroppedItems::ShowCommon.value );
                Check( c, _( "Show Food" ), &Settings::DroppedItems::ShowFood.value );
                Check( c, _( "Show Items" ), &Settings::DroppedItems::ShowItems.value );
                Check( c, _( "Show Medical" ), &Settings::DroppedItems::ShowMedical.value );
                Check( c, _( "Show Misc" ), &Settings::DroppedItems::ShowMisc.value );
                Check( c, _( "Show Resource" ), &Settings::DroppedItems::ShowResource.value );
                Check( c, _( "Show Tool" ), &Settings::DroppedItems::ShowTool.value );
                Check( c, _( "Show Traps" ), &Settings::DroppedItems::ShowTraps.value );
                Check( c, _( "Show Comps" ), &Settings::DroppedItems::ShowComps.value );
                Slider( c, _( "Max Distance" ), &Settings::DroppedItems::Distance.value, 0, 1000, _( "%.0fm" ) );
            }
            break;
        case 103:
            Check( c, _( "Patrol Helicopter" ), &Settings::Vehicles::PatrolHelicopter.value, &Settings::Vehicles::PatrolColor.value );
            if ( Settings::Vehicles::PatrolHelicopter )
                Slider( c, _( "Patrol Distance" ), &Settings::Vehicles::PatrolDistance.value, 0, 5000, _( "%.0fm" ) );
            break;
        case 104:
            Check( c, _( "Enabled" ), &Settings::Ores::Enabled.value );
            if ( Settings::Ores::Enabled )
            {
                Check( c, _( "Stone Ore" ), &Settings::Ores::StoneEnabled.value, &Settings::Ores::StoneColor.value );
                Check( c, _( "Metal Ore" ), &Settings::Ores::MetalEnabled.value, &Settings::Ores::MetalColor.value );
                Check( c, _( "Sulfur Ore" ), &Settings::Ores::SulfurEnabled.value, &Settings::Ores::SulfurColor.value );
                Slider( c, _( "Max Distance" ), &Settings::Ores::Distance.value, 0, 1000, _( "%.0fm" ) );
            }
            break;
        case 105:
            Check( c, _( "Enabled" ), &Settings::Collectibles::Enabled.value );
            if ( Settings::Collectibles::Enabled )
            {
                Check( c, _( "Basic Blueprint Fragment" ), &Settings::Collectibles::BasicBlueprint.value, &Settings::Collectibles::BasicBlueprintColor.value );
                Check( c, _( "Advanced Blueprint Fragment" ), &Settings::Collectibles::AdvancedBlueprint.value, &Settings::Collectibles::AdvancedBlueprintColor.value );
                Check( c, _( "Hemp" ), &Settings::Collectibles::Hemp.value, &Settings::Collectibles::HempColor.value );
                Check( c, _( "Mushroom" ), &Settings::Collectibles::Mushroom.value, &Settings::Collectibles::MushroomColor.value );
                Check( c, _( "Corn" ), &Settings::Collectibles::Corn.value, &Settings::Collectibles::CornColor.value );
                Check( c, _( "Potato" ), &Settings::Collectibles::Potato.value, &Settings::Collectibles::PotatoColor.value );
                Check( c, _( "Pumpkin" ), &Settings::Collectibles::Pumpkin.value, &Settings::Collectibles::PumpkinColor.value );
                Slider( c, _( "Max Distance" ), &Settings::Collectibles::Distance.value, 0, 1000, _( "%.0fm" ) );
            }
            break;
        case 107:
            Check( c, _( "Enabled" ), &Settings::Raid::Enabled.value, &Settings::Raid::RaidColor.value );
            if ( Settings::Raid::Enabled )
            {
                Check( c, _( "C4" ), &Settings::Raid::C4.value );
                Check( c, _( "Rocket" ), &Settings::Raid::Rocket.value );
                Check( c, _( "Explosive Ammo" ), &Settings::Raid::ExplosiveAmmo.value );
                Check( c, _( "Incendiary Rocket" ), &Settings::Raid::RocketIncendiary.value );
                Check( c, _( "MLRS Rocket" ), &Settings::Raid::MLRS.value );
                Check( c, _( "Satchel" ), &Settings::Raid::Satchel.value );
                Check( c, _( "Molotov" ), &Settings::Raid::Molotov.value );
                Check( c, _( "High Velocity Rocket" ), &Settings::Raid::HighVelocityRocket.value );
            }
            break;
        case 200:
            Check( c, _( "Debug Camera" ), &Settings::Local::DebugCamera.value, nullptr, &Settings::Local::DebugCameraKey.value.key, false );
            if ( Settings::Local::DebugCamera )
                Check( c, _( "Crouch While Debugging" ), &Settings::Local::DebugCamCrouch.value );
            // Check( c, _( "Name Spoofer" ), &Settings::Local::NameSpoofer.value );
            Check( c, _( "Instant Loot" ), &Settings::Local::InstantLoot.value );
            Check( c, _( "Admin Flags" ), &Settings::Local::AdminFlags.value );
            Check( c, _( "Flyhack" ), &Settings::Local::FlyHack.value, nullptr, &Settings::Local::FlyHackKey.value.key );
            Check( c, _( "Interactive Debug" ), &Settings::Local::InteractiveDebug.value, nullptr, &Settings::Local::InteractiveDebugKey.value.key );
            Check( c, _( "AutoRefillJackHammer" ), &Settings::Local::AutoRefillJackHammer.value, nullptr, &Settings::Local::AutoRefillJackHammerKey.value.key );
            Check( c, _( "Spinbot" ), &Settings::Local::SpinBot.value );
            if ( Settings::Local::SpinBot )
            {
                Combo( c, _( "Spin Type" ), &Settings::Local::AAType.value, _( "none\0backwards\0backwards-down\0backwards-up\0left\0left-down\0left-up\0right\0right-down\0right-up\0hitter\0jitter-down\0jitter-Up\0spin\0spin-down\0spin-up\0random\0" ) );
                Slider( c, _( "Spin Speed" ), &Settings::Local::SpinSpeed.value, 0.f, 100.f, _( "%.2f" ) );
            }
            Check( c, _( "Zoom" ), &Settings::Local::Zoom.value, nullptr, &Settings::Local::ZoomKey.value.key );
            if ( Settings::Local::Zoom )
                Slider( c, _( "Zoom Amount" ), &Settings::Local::ZoomPercent.value, 0.f, 100.f, _( "%.2f" ) );
            Check( c, _( "FOV Changer" ), &Settings::Local::Fov.value );
            if ( Settings::Local::Fov )
                Slider( c, _( "Fov Amount" ), &Settings::Local::FovAmount.value, 90.f, 140.f, _( "%.2f" ) );
            Check( c, _( "Aspect Changer" ), &Settings::Local::AspectRatioChanger.value );
            if ( Settings::Local::AspectRatioChanger )
                Slider( c, _( "Aspect Ratio" ), &Settings::Local::AspectRatio.value, 1.f, 3.f, _( "%.2f" ) );
            Check( c, _( "AntiFlyKick" ), &Settings::Local::AntiFlyKick.value );
            Check( c, _( "Corpse Looter" ), &Settings::Local::CorpseLooter.value, nullptr, &Settings::Local::CorpseLooterKey.value.key );
            Check( c, _( "NoScreenShake" ), &Settings::Local::NoScreenShake.value );
            Check( c, _( "AntiAFK" ), &Settings::Local::AntiAFK.value );
            Check( c, _( "Auto Steal Codelock" ), &Settings::Local::AutoStealCodelock.value );
            Check( c, _( "Auto Auth Codelock" ), &Settings::Local::AutoAuthCodelock.value );
            Check( c, _( "InstantLootSupplyDrop" ), &Settings::Local::InstantLootSupplyDrop.value );
            Check( c, _( "Instant Loot Box" ), &Settings::Local::InstantLootBox.value, nullptr, &Settings::Local::InstantLootBoxKey.value.key );
            break;
        case 201:
            Slider( c, _( "Recoil" ), &Settings::Weapon::RecoilAmount.value, 0.f, 100.f, _( "%.0f%%" ) );
            Check( c, _( "Spread Changer" ), &Settings::Weapon::NoSpread.value );
            if ( Settings::Weapon::NoSpread )
                Slider( c, _( "Spread Amount" ), &Settings::Weapon::SpreadAmount.value, 0.f, 100.f, _( "%.0f%%" ) );
            Slider( c, _( "Fire Rate" ), &Settings::Weapon::FireRate.value, 1.f, 2.f, _( "%.0fx" ) );
            Check( c, _( "Automatic" ), &Settings::Weapon::Automatic.value );
            Check( c, _( "Instant Eoka" ), &Settings::Weapon::InstantEoka.value );
            Check( c, _( "Always Shoot" ), &Settings::Weapon::AlwaysShoot.value );
            break;
        case 300:
            if ( Button( c, _( "Load Config" ) ) )
                Settings::manager::load( );
            if ( Button( c, _( "Save Config" ) ) )
                Settings::manager::save( );
            break;
        case 400:
            PlayerRows( c );
            break;
        case 500:
            Check( c, _( "Radar" ), &Settings::Radar::Enabled.value );
            if ( Settings::Radar::Enabled )
                Slider( c, _( "Radar Size" ), &Settings::Radar::RadarSize.value, 100.f, 400.f, _( "%.0f" ) );
            break;
        }
        EndPanel( c );

        // ---- right panel
        BeginPanel( "##right", right, 306.f, _( "Other" ), c, true );
        switch ( page )
        {
        case 300:
            Check( c, _( "Watermark" ), &Settings::Local::Watermark.value );
            Check( c, _( "Feature List" ), &Settings::Local::FeatureList.value );
            break;
        case 0:
            Check( c, _( "Show Bullet Teleport Radius" ), &Settings::Combat::ShowBulletTeleportRadius.value, &Settings::Combat::BulletTPColor.value );
            Check( c, _( "Bullet Tracers" ), &Settings::Combat::BulletTracers.value, &Settings::Combat::TracerColor.value );
            if ( Settings::Combat::BulletTracers )
            {
                Combo( c, _( "Tracer Style" ), &Settings::Combat::TracerStyle.value, _( "ImGui\0DDraw\0both\0" ) );
                Slider( c, _( "Tracer Time" ), &Settings::Combat::TracerTime.value, 1.f, 10.f, _( "%.0fs" ) );
            }
            Check( c, _( "Double Tap" ), &Settings::Combat::DoubleTap.value, nullptr, &Settings::Combat::DoubleTapKey.value.key );
            Check( c, _( "Auto Shot" ), &Settings::Combat::AutoShoot.value, nullptr, &Settings::Combat::AutoShootKey.value.key );
            Check( c, _( "Desync" ), &Settings::Combat::Desync.value, nullptr, &Settings::Combat::DesyncKey.value.key );
            break;
        case 1:
            Check( c, _( "360 Degree Targeting" ), &Settings::Combat::Target360.value );
            Check( c, _( "Target Patrol Helicopter" ), &Settings::Combat::TargetPatrol.value );
            break;
        case 100:
            Check( c, _( "Draw Wounded" ), &Settings::Players::DrawWounded.value );
            Check( c, _( "Draw Safe Zone" ), &Settings::Players::DrawSafeZone.value );
            Check( c, _( "Draw NPC" ), &Settings::Players::DrawScientist.value );
            Check( c, _( "Draw Sleeper" ), &Settings::Players::DrawSleepers.value );
            Check( c, _( "Draw Team" ), &Settings::Players::DrawTeam.value );
            Check( c, _( "Limit Player Distance" ), &Settings::Players::LimitPlayerDistance.value );
            if ( Settings::Players::LimitPlayerDistance )
                Slider( c, _( "Player Distance" ), &Settings::Players::PlayerDistance.value, 0, 1000, _( "%.0fm" ) );
            Check( c, _( "Out Of Fov Indicator" ), &Settings::Players::OOFIndicators.value );
            if ( Settings::Players::OOFIndicators )
                Slider( c, _( "Out Of Fov Distance" ), &Settings::Players::OOFDist.value, 50, 300, _( "%.0f px" ) );
            break;
        case 101:
            Check( c, _( "Hand Chams" ), &Settings::Chams::HandChams.value );
            if ( Settings::Chams::HandChams )
                Combo( c, _( "Hand Chams Type" ), &Settings::Chams::HandChamsType.value, _( "rainbow wireframe\0trippy\0pink\0pink orange\0red pink\0" ) );
            break;
        case 102:
            Check( c, _( "Bright Night" ), &Settings::Sky::BrightNight.value );
            Check( c, _( "Bright Cave" ), &Settings::Sky::BrightCave.value );
            Check( c, _( "Ambient Changer" ), &Settings::Sky::AmbientChanger.value, &Settings::Sky::AimbientColor.value );
            Check( c, _( "SkyBox Changer" ), &Settings::Sky::SkyBox.value, &Settings::Sky::SkyBoxColor.value );
            Check( c, _( "Stars" ), &Settings::Sky::Stars.value );
            Check( c, _( "Custom Time" ), &Settings::Sky::CustomTime.value );
            if ( Settings::Sky::CustomTime )
                Slider( c, _( "Custom Time Value" ), &Settings::Sky::CustomTimeValue.value, 0.f, 24.f, _( "%.0f hours" ) );
            break;
        case 105:
            if ( Settings::Collectibles::Enabled )
            {
                Check( c, _( "Red Berry" ), &Settings::Collectibles::RedBerry.value, &Settings::Collectibles::RedBerryColor.value );
                Check( c, _( "White Berry" ), &Settings::Collectibles::WhiteBerry.value, &Settings::Collectibles::WhiteBerryColor.value );
                Check( c, _( "Blue Berry" ), &Settings::Collectibles::BlueBerry.value, &Settings::Collectibles::BlueBerryColor.value );
                Check( c, _( "Yellow Berry" ), &Settings::Collectibles::YellowBerry.value, &Settings::Collectibles::YellowBerryColor.value );
                Check( c, _( "Green Berry" ), &Settings::Collectibles::GreenBerry.value, &Settings::Collectibles::GreenBerryColor.value );
                Check( c, _( "Black Berry" ), &Settings::Collectibles::BlackBerry.value, &Settings::Collectibles::BlackBerryColor.value );
            }
            break;
        case 107:
            if ( Settings::Raid::Enabled )
            {
                Check( c, _( "Show When Started" ), &Settings::Raid::ShowWhenStarted.value );
                Check( c, _( "Show Last Explosion" ), &Settings::Raid::ShowLastExplosion.value );
                Check( c, _( "Show Grid" ), &Settings::Raid::ShowGrid.value );
                Slider( c, _( "Group By Distance" ), &Settings::Raid::GroupByDistance.value, 2, 20, _( "%.0f meters" ) );
                Slider( c, _( "Max Distance" ), &Settings::Raid::Distance.value, 50, 5000, _( "%.0f meters" ) );
                Slider( c, _( "Max Time" ), &Settings::Raid::MaxShowTime.value, 2, 60, _( "%.0f minutes" ) );
            }
            break;
        case 200:
            Check( c, _( "Omni Sprint" ), &Settings::Movement::OmniSprint.value );
            Check( c, _( "Speedhack" ), &Settings::Movement::Speedhack.value, nullptr, &Settings::Movement::SpeedhackKey.value.key );
            if ( Settings::Movement::Speedhack )
                Slider( c, _( "Speed" ), &Settings::Movement::timescaleScale.value, 0.f, 6.5f, _( "%.2f" ) );
            Check( c, _( "Silent Walk" ), &Settings::Movement::SilentWalk.value, nullptr, &Settings::Movement::SilentWalkKey.value.key );
            if ( Settings::Movement::SilentWalk )
                Combo( c, _( "Ladder Animation Type" ), &Settings::Movement::CustomWalkStyle.value, _( "normal\0rope\0" ) );
            Check( c, _( "Teleport" ), &Settings::Local::Teleport.value, nullptr, &Settings::Local::TeleportKey.value.key );
            Check( c, _( "NoFall" ), &Settings::Local::NoFall.value );
            Check( c, _( "WalkOnWater" ), &Settings::Local::WalkOnWater.value );
            Check( c, _( "NoPlayerCollisions" ), &Settings::Local::NoPlayerCollisions.value );
            Check( c, _( "SpiderMan" ), &Settings::Movement::SpiderMan.value );
            Check( c, _( "Infinite Jump" ), &Settings::Movement::InfiniteJump.value );
            Check( c, _( "Jump Shoot" ), &Settings::Movement::JumpShoot.value );
            break;
        case 201:
            Check( c, _( "Silent Reload" ), &Settings::Combat::SilentReload.value );
            if ( Settings::Combat::SilentReload )
                Check( c, _( "Silent Reload Icon" ), &Settings::Combat::SilentReloadIcon.value );
            break;
        case 400:
            PlayerOptions( c );
            break;
        case 500:
            Check( c, _( "Minimap" ), &Settings::Minimap::Enabled.value );
            if ( Settings::Minimap::Enabled )
            {
                Check( c, _( "Minimap Players" ), &Settings::Minimap::Players.value );
                Check( c, _( "Minimap Friends" ), &Settings::Minimap::Friends.value );
                Check( c, _( "Minimap Enemies" ), &Settings::Minimap::Enemies.value );
                Check( c, _( "Minimap NPCs" ), &Settings::Minimap::NPCs.value );
                Check( c, _( "Minimap Team Colors" ), &Settings::Minimap::TeamColors.value );
                Combo( c, _( "Minimap Orientation" ), &Settings::Minimap::Orientation.value, _( "north up\0follow camera\0" ) );
                Slider( c, _( "Minimap Size" ), &Settings::Minimap::Size.value, 150.f, 800.f, _( "%.0f" ) );
                Slider( c, _( "Minimap Zoom" ), &Settings::Minimap::Zoom.value, 1.f, 30.f, _( "%.1f" ) );
                Slider( c, _( "Minimap Marker Size" ), &Settings::Minimap::IndicatorScale.value, 0.5f, 3.f, _( "%.1f" ) );
            }
            break;
        }
        EndPanel( c );
        ImGui::PopID( );
    }
    ImGui::End( );

    ImGui::PopFont( );
    ImGui::PopStyleColor( 3 );
    ImGui::PopStyleVar( 6 );
}
