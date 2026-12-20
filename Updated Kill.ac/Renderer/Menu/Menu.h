#pragma once

ImFont* ico_button = nullptr;
ImFont* ico_combo = nullptr;
ImFont* color_ico = nullptr;

inline float accent_color[ 4 ] = { 0.745f, 0.151f, 0.151f, 1.000f };
inline bool menu_open = true;
inline float window_alpha = 0.0f;
inline bool active = false;
inline int tab_count = 0, tabs = 0, sub_tab = 0, sub_tab1 = 0, sub_tab2 = 0;
inline float size_child = 0;

namespace GUI
{
	static int tabb = 0;
	static int tab2 = 0;
	inline ImFont* font;
	void Render( );
}