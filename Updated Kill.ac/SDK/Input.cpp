#include "pch.h"

namespace input_native
{

	static void* Keyboard()
	{
		ILCall(void*, void* (*)(), "Keyboard", "get_current", 0, "UnityEngine.InputSystem");
	}

	static void* Mouse()
	{
		ILCall(void*, void* (*)(), "Mouse", "get_current", 0, "UnityEngine.InputSystem");
	}

	static bool DeviceAlive(void* dev)
	{
		if (!Memory::IsValidCheck(dev)) return false;
		return Object().IsNativeObjectAlive((Object*)dev);
	}

	static void* MouseLeftButton(void* m)
	{
		ILCall(void*, void* (*)(void*), "Mouse", "get_leftButton", 0, "UnityEngine.InputSystem", m);
	}
	static void* MouseRightButton(void* m)
	{
		ILCall(void*, void* (*)(void*), "Mouse", "get_rightButton", 0, "UnityEngine.InputSystem", m);
	}
	static void* MouseMiddleButton(void* m)
	{
		ILCall(void*, void* (*)(void*), "Mouse", "get_middleButton", 0, "UnityEngine.InputSystem", m);
	}
	static void* MouseBackButton(void* m)
	{
		ILCall(void*, void* (*)(void*), "Mouse", "get_backButton", 0, "UnityEngine.InputSystem", m);
	}
	static void* MouseForwardButton(void* m)
	{
		ILCall(void*, void* (*)(void*), "Mouse", "get_forwardButton", 0, "UnityEngine.InputSystem", m);
	}
	//static void* PointerPositionControl(void* p)
	//{
	//	ILCall(void*, void* (*)(void*), "Pointer", "get_position", 0, "UnityEngine.InputSystem", p);
	//}

	static void* MouseButtonFor(int index)
	{
		void* m = Mouse();
		if (!DeviceAlive(m)) return nullptr;
		switch (index)
		{
		case 0: return MouseLeftButton(m);
		case 1: return MouseRightButton(m);
		case 2: return MouseMiddleButton(m);
		case 3: return MouseBackButton(m);
		case 4: return MouseForwardButton(m);
		default: return nullptr;
		}
	}

	static void* KeyboardKey(void* kb, int ukey)
	{
		ILCall(void*, void* (*)(void*, int), "Keyboard", "get_Item", 1, "UnityEngine.InputSystem", kb, ukey);
	}

	static void* KeyboardAnyKey(void* kb)
	{
		ILCall(void*, void* (*)(void*), "Keyboard", "get_anyKey", 0, "UnityEngine.InputSystem", kb);
	}

	static bool ButtonIsPressed(void* btn)
	{
		if (!Memory::IsValidCheck(btn)) return false;
		ILCall(bool, bool(*)(void*), "ButtonControl", "get_isPressed", 0, "UnityEngine.InputSystem.Controls", btn);
	}

	static bool ButtonWasPressedThisFrame(void* btn)
	{
		if (!Memory::IsValidCheck(btn)) return false;
		ILCall(bool, bool(*)(void*), "ButtonControl", "get_wasPressedThisFrame", 0, "UnityEngine.InputSystem.Controls", btn);
	}

	inline uintptr_t resolve_field_offset(const char* klass, const char* ns, const char* field)
	{
		auto k = il2cpp::FindClass(klass, ns);
		if (!k) return 0;
		auto f = detail::class_get_field_from_name(k, field);
		if (!f) return 0;
		return detail::field_get_offset(f);
	}

	inline uintptr_t pointer_position_offset()
	{
		static uintptr_t off = 0;
		static bool tried = false;
		if (!tried) {
			tried = true;
			off = resolve_field_offset(_("Pointer"), _("UnityEngine.InputSystem"),
				_("<position>k__BackingField"));
		}
		return off;
	}

	inline uintptr_t vector2control_cached_offset()
	{
		static uintptr_t off = 0;
		static bool tried = false;
		if (!tried) {
			tried = true;
			off = resolve_field_offset(_("Vector2Control"), _("UnityEngine.InputSystem.Controls"),
				_("m_CachedValue"));
		}
		return off;
	}

	/*static Vector2 V2Read(void* v2c)
	{
		if (!Memory::IsValidCheck(v2c)) return Vector2(0.f, 0.f);

		using Fn = Vector2(*)(void*);
		static Fn addr = reinterpret_cast<Fn>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Vector2Control"), _("ReadValue"), _("UnityEngine.InputSystem.Controls"), 0)));
		if (!Memory::IsValidCheck(addr))
			return Vector2(0.f, 0.f);

		static auto fi = detail::g_uwd_caller->generate(addr);
		Vector2 data;
		detail::g_uwd_caller->call<void>(&fi, &data, v2c);
		return data;
	}*/
}

static UKey TranslateKeyCode(int kc)
{
	using K = KeyCode;
	switch ((K)kc)
	{
	case K::space:        return UKey::Space;
	case K::Return:       return UKey::Enter;
	case K::tab:          return UKey::Tab;
	case K::backquote:    return UKey::Backquote;
	case K::quote:        return UKey::Quote;
	case K::semicolon:    return UKey::Semicolon;
	case K::comma:        return UKey::Comma;
	case K::period:       return UKey::Period;
	case K::slash:        return UKey::Slash;
	case K::backslash:    return UKey::Backslash;
	case K::leftbracket:  return UKey::LeftBracket;
	case K::rightbracket: return UKey::RightBracket;
	case K::minus:        return UKey::Minus;
	case K::equals:       return UKey::Equals;

	case K::a: return UKey::A; case K::b: return UKey::B; case K::c: return UKey::C;
	case K::d: return UKey::D; case K::e: return UKey::E; case K::f: return UKey::F;
	case K::g: return UKey::G; case K::h: return UKey::H; case K::i: return UKey::I;
	case K::j: return UKey::J; case K::k: return UKey::K; case K::l: return UKey::L;
	case K::m: return UKey::M; case K::n: return UKey::N; case K::o: return UKey::O;
	case K::p: return UKey::P; case K::q: return UKey::Q; case K::r: return UKey::R;
	case K::s: return UKey::S; case K::t: return UKey::T; case K::u: return UKey::U;
	case K::v: return UKey::V; case K::w: return UKey::W; case K::x: return UKey::X;
	case K::y: return UKey::Y; case K::z: return UKey::Z;

	case K::one:   return UKey::Digit1; case K::two:   return UKey::Digit2;
	case K::three: return UKey::Digit3; case K::four:  return UKey::Digit4;
	case K::five:  return UKey::Digit5; case K::six:   return UKey::Digit6;
	case K::seven: return UKey::Digit7; case K::eight: return UKey::Digit8;
	case K::nine:  return UKey::Digit9; case K::zero:  return UKey::Digit0;

	case K::leftshift:   return UKey::LeftShift;
	case K::rightshift:  return UKey::RightShift;
	case K::leftalt:     return UKey::LeftAlt;
	case K::rightalt:    return UKey::RightAlt;
	case K::leftcontrol: return UKey::LeftCtrl;
	case K::rightcontrol:return UKey::RightCtrl;
	case K::leftapple:   return UKey::LeftMeta;
	case K::leftwindows: return UKey::LeftMeta;
	case K::rightwindows:return UKey::RightMeta;
	case K::rightmeta:   return UKey::RightMeta;
	case K::menu:        return UKey::ContextMenu;
	case K::escape:      return UKey::Escape;
	case K::leftarrow:   return UKey::LeftArrow;
	case K::rightarrow:  return UKey::RightArrow;
	case K::uparrow:     return UKey::UpArrow;
	case K::downarrow:   return UKey::DownArrow;
	case K::backspace:   return UKey::Backspace;
	case K::pagedown:    return UKey::PageDown;
	case K::pageup:      return UKey::PageUp;
	case K::home:        return UKey::Home;
	case K::end:         return UKey::End;
	case K::insert:      return UKey::Insert;
	case K::Delete:      return UKey::Delete;
	case K::capslock:    return UKey::CapsLock;
	case K::numlock:     return UKey::NumLock;
	case K::print:       return UKey::PrintScreen;
	case K::scrolllock:  return UKey::ScrollLock;
	case K::pause:       return UKey::Pause;

	case K::keypadenter:    return UKey::NumpadEnter;
	case K::keypaddivide:   return UKey::NumpadDivide;
	case K::keypadmultiply: return UKey::NumpadMultiply;
	case K::keypadplus:     return UKey::NumpadPlus;
	case K::keypadminus:    return UKey::NumpadMinus;
	case K::keypadperiod:   return UKey::NumpadPeriod;
	case K::keypadequals:   return UKey::NumpadEquals;
	case K::keypad0: return UKey::Numpad0; case K::keypad1: return UKey::Numpad1;
	case K::keypad2: return UKey::Numpad2; case K::keypad3: return UKey::Numpad3;
	case K::keypad4: return UKey::Numpad4; case K::keypad5: return UKey::Numpad5;
	case K::keypad6: return UKey::Numpad6; case K::keypad7: return UKey::Numpad7;
	case K::keypad8: return UKey::Numpad8; case K::keypad9: return UKey::Numpad9;

	case K::f1:  return UKey::F1;  case K::f2:  return UKey::F2;  case K::f3:  return UKey::F3;
	case K::f4:  return UKey::F4;  case K::f5:  return UKey::F5;  case K::f6:  return UKey::F6;
	case K::f7:  return UKey::F7;  case K::f8:  return UKey::F8;  case K::f9:  return UKey::F9;
	case K::f10: return UKey::F10; case K::f11: return UKey::F11; case K::f12: return UKey::F12;
	default: return UKey::None;
	}
}

static int MouseIndexFromKeyCode(int kc)
{
	if (kc >= KeyCode::mouse0 && kc <= KeyCode::mouse4)
		return kc - KeyCode::mouse0;
	return -1;
}

bool Input::GetMouseButton(int index)
{
	return input_native::ButtonIsPressed(input_native::MouseButtonFor(index));
}

bool Input::GetMouseButtonDown(int index)
{
	return input_native::ButtonWasPressedThisFrame(input_native::MouseButtonFor(index));
}

bool Input::GetKey(int key)
{
	int mb = MouseIndexFromKeyCode(key);
	if (mb >= 0)
		return GetMouseButton(mb);

	UKey k = TranslateKeyCode(key);
	if (k == UKey::None) return false;

	void* kb = input_native::Keyboard();
	if (!input_native::DeviceAlive(kb)) return false;
	return input_native::ButtonIsPressed(input_native::KeyboardKey(kb, (int)k));
}

bool Input::GetKeyInt(int key) { return GetKey(key); }

bool Input::GetKeyDown(int key)
{
	int mb = MouseIndexFromKeyCode(key);
	if (mb >= 0)
		return GetMouseButtonDown(mb);

	UKey k = TranslateKeyCode(key);
	if (k == UKey::None) return false;

	void* kb = input_native::Keyboard();
	if (!input_native::DeviceAlive(kb)) return false;
	return input_native::ButtonWasPressedThisFrame(input_native::KeyboardKey(kb, (int)k));
}

bool Input::GetAnyKey()
{
	void* kb = input_native::Keyboard();
	if (!input_native::DeviceAlive(kb)) return false;
	return input_native::ButtonIsPressed(input_native::KeyboardAnyKey(kb));
}

UnityString* Input::GetInputString()
{
	return nullptr;
}

float Input::GetAxis(UnityString* /*str*/)
{
	return 0.f;
}

Vector2 Input::GetMousePosition()
{
	auto m = input_native::Mouse();
	if (!Memory::IsValidCheck((void*)m)) return Vector2( 0, 0);

	static uintptr_t Method = 0;
	if (!Method)
		Method = il2cpp::FindMethod(_("Pointer"), _("get_position"), 0, _(""),
			_("UnityEngine.InputSystem"));

	uintptr_t posCtrl = 0;
	if (Method) {
		auto fn = reinterpret_cast<uintptr_t(*)(uintptr_t)>(Memory::read<uintptr_t>(Method));
		if (Memory::IsValidCheck((void*)fn)) {
			static auto info = detail::g_uwd_caller->generate(fn);
			posCtrl = detail::g_uwd_caller->call<uintptr_t>(&info, m);
		}
	}
	if (!Memory::IsValidCheck((void*)posCtrl)) {
		uintptr_t posOff = input_native::pointer_position_offset();
		if (posOff) posCtrl = Memory::read<uintptr_t>((uintptr_t)m + posOff);
	}
	if (!Memory::IsValidCheck((void*)posCtrl)) return { 0, 0 };

	uintptr_t cachedOff = input_native::vector2control_cached_offset();
	if (!cachedOff) return { 0, 0 };

	return Memory::read<Vector2>(posCtrl + cachedOff);
}
	/*void* mouse = input_native::Mouse();
	if (!input_native::DeviceAlive(mouse))
		return Vector3(0.f, 0.f, 0.f);

	void* v2c = input_native::PointerPositionControl(mouse);
	if (!Memory::IsValidCheck(v2c))
		return Vector3(0.f, 0.f, 0.f);

	Vector2 p = input_native::V2Read(v2c);
	return Vector3(p.x, p.y, 0.f);*/


char Input::TranslateCharFor(int keycode, bool shift)
{
	using K = KeyCode;
	switch ((K)keycode)
	{
	case K::a: case K::b: case K::c: case K::d: case K::e:
	case K::f: case K::g: case K::h: case K::i: case K::j:
	case K::k: case K::l: case K::m: case K::n: case K::o:
	case K::p: case K::q: case K::r: case K::s: case K::t:
	case K::u: case K::v: case K::w: case K::x: case K::y:
	case K::z:
		return (char)(shift ? (keycode - 'a' + 'A') : keycode);

	case K::zero:  return shift ? ')' : '0';
	case K::one:   return shift ? '!' : '1';
	case K::two:   return shift ? '@' : '2';
	case K::three: return shift ? '#' : '3';
	case K::four:  return shift ? '$' : '4';
	case K::five:  return shift ? '%' : '5';
	case K::six:   return shift ? '^' : '6';
	case K::seven: return shift ? '&' : '7';
	case K::eight: return shift ? '*' : '8';
	case K::nine:  return shift ? '(' : '9';

	case K::backquote:    return shift ? '~' : '`';
	case K::minus:        return shift ? '_' : '-';
	case K::equals:       return shift ? '+' : '=';
	case K::leftbracket:  return shift ? '{' : '[';
	case K::rightbracket: return shift ? '}' : ']';
	case K::backslash:    return shift ? '|' : '\\';
	case K::semicolon:    return shift ? ':' : ';';
	case K::quote:        return shift ? '"' : '\'';
	case K::comma:        return shift ? '<' : ',';
	case K::period:       return shift ? '>' : '.';
	case K::slash:        return shift ? '?' : '/';

	case K::space:          return ' ';
	case K::keypad0: case K::keypad1: case K::keypad2:
	case K::keypad3: case K::keypad4: case K::keypad5:
	case K::keypad6: case K::keypad7: case K::keypad8:
	case K::keypad9:        return (char)('0' + (keycode - K::keypad0));
	case K::keypadperiod:   return '.';
	case K::keypaddivide:   return '/';
	case K::keypadmultiply: return '*';
	case K::keypadminus:    return '-';
	case K::keypadplus:     return '+';
	case K::keypadequals:   return '=';

	default: return 0;
	}
}
