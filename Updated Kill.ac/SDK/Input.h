#pragma once


enum class UKey : int
{
	None = 0,
	Space = 1, Enter = 2, Tab = 3,
	Backquote = 4, Quote = 5, Semicolon = 6, Comma = 7, Period = 8,
	Slash = 9, Backslash = 10, LeftBracket = 11, RightBracket = 12,
	Minus = 13, Equals = 14,
	A = 15, B = 16, C = 17, D = 18, E = 19, F = 20, G = 21, H = 22, I = 23, J = 24,
	K = 25, L = 26, M = 27, N = 28, O = 29, P = 30, Q = 31, R = 32, S = 33, T = 34,
	U = 35, V = 36, W = 37, X = 38, Y = 39, Z = 40,
	Digit1 = 41, Digit2 = 42, Digit3 = 43, Digit4 = 44, Digit5 = 45,
	Digit6 = 46, Digit7 = 47, Digit8 = 48, Digit9 = 49, Digit0 = 50,
	LeftShift = 51, RightShift = 52,
	LeftAlt = 53, RightAlt = 54,
	LeftCtrl = 55, RightCtrl = 56,
	LeftMeta = 57, RightMeta = 58,
	ContextMenu = 59,
	Escape = 60,
	LeftArrow = 61, RightArrow = 62, UpArrow = 63, DownArrow = 64,
	Backspace = 65,
	PageDown = 66, PageUp = 67, Home = 68, End = 69,
	Insert = 70, Delete = 71,
	CapsLock = 72, NumLock = 73, PrintScreen = 74, ScrollLock = 75, Pause = 76,
	NumpadEnter = 77, NumpadDivide = 78, NumpadMultiply = 79,
	NumpadPlus = 80, NumpadMinus = 81, NumpadPeriod = 82, NumpadEquals = 83,
	Numpad0 = 84, Numpad1 = 85, Numpad2 = 86, Numpad3 = 87, Numpad4 = 88,
	Numpad5 = 89, Numpad6 = 90, Numpad7 = 91, Numpad8 = 92, Numpad9 = 93,
	F1 = 94, F2 = 95, F3 = 96, F4 = 97, F5 = 98, F6 = 99,
	F7 = 100, F8 = 101, F9 = 102, F10 = 103, F11 = 104, F12 = 105,
};


class Input {
public:
	// Held state. Accepts both keyboard KeyCodes and KeyCode::mouseN (auto-routed).
	static bool GetKey(int key);
	static bool GetKeyInt(int key); // legacy alias kept for callers

	// Rising-edge: true on the frame the key/button transitions to pressed.
	static bool GetKeyDown(int key);

	// Mouse-button helpers. Index: 0=L, 1=R, 2=M, 3=Back (XButton1), 4=Forward (XButton2).
	static bool GetMouseButton(int index);
	static bool GetMouseButtonDown(int index);

	static bool GetAnyKey();
	static UnityString* GetInputString();

	static float GetAxis(UnityString* str);
	static Vector2 GetMousePosition();

	// Translate a printable KeyCode + shift state into the ASCII character
	// that should be fed to ImGui's io.AddInputCharacter. Returns 0 for
	// non-character keys (function keys, arrows, modifiers, etc.). Used by
	// the ImGui text-input pump.
	static char TranslateCharFor(int keycode, bool shift);
};

