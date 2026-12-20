//#pragma once
//
//#include <vector>
//#include "search.h"
//#include "nt.h"
//
//enum KeyCode
//{
//	backspace = 8,
//	tab = 9,
//	clear = 12,
//	Return = 13,
//	pause = 19,
//	escape = 27,
//	space = 32,
//	exclaim = 33,
//	doublequote = 34,
//	hashh = 35,
//	dollar = 36,
//	percent = 37,
//	ampersand = 38,
//	quote = 39,
//	leftparen = 40,
//	rightparen = 41,
//	asterisk = 42,
//	plus = 43,
//	comma = 44,
//	minus = 45,
//	period = 46,
//	slash = 47,
//	zero = 48,
//	one = 49,
//	two = 50,
//	three = 51,
//	four = 52,
//	five = 53,
//	six = 54,
//	seven = 55,
//	eight = 56,
//	nine = 57,
//	colon = 58,
//	semicolon = 59,
//	less = 60,
//	equals = 61,
//	greater = 62,
//	question = 63,
//	at = 64,
//	leftbracket = 91,
//	backslash = 92,
//	rightbracket = 93,
//	caret = 94,
//	underscore = 95,
//	backquote = 96,
//	a = 97,
//	b = 98,
//	c = 99,
//	d = 100,
//	e = 101,
//	f = 102,
//	g = 103,
//	h = 104,
//	i = 105,
//	j = 106,
//	k = 107,
//	l = 108,
//	m = 109,
//	n = 110,
//	o = 111,
//	p = 112,
//	q = 113,
//	r = 114,
//	s = 115,
//	t = 116,
//	u = 117,
//	v = 118,
//	w = 119,
//	x = 120,
//	y = 121,
//	z = 122,
//	leftcurlybracket = 123,
//	pipe = 124,
//	rightcurlybracket = 125,
//	tilde = 126,
//	Delete = 127,
//	keypad0 = 256,
//	keypad1 = 257,
//	keypad2 = 258,
//	keypad3 = 259,
//	keypad4 = 260,
//	keypad5 = 261,
//	keypad6 = 262,
//	keypad7 = 263,
//	keypad8 = 264,
//	keypad9 = 265,
//	keypadperiod = 266,
//	keypaddivide = 267,
//	keypadmultiply = 268,
//	keypadminus = 269,
//	keypadplus = 270,
//	keypadenter = 271,
//	keypadequals = 272,
//	uparrow = 273,
//	downarrow = 274,
//	rightarrow = 275,
//	leftarrow = 276,
//	insert = 277,
//	home = 278,
//	end = 279,
//	pageup = 280,
//	pagedown = 281,
//	f1 = 282,
//	f2 = 283,
//	f3 = 284,
//	f4 = 285,
//	f5 = 286,
//	f6 = 287,
//	f7 = 288,
//	f8 = 289,
//	f9 = 290,
//	f10 = 291,
//	f11 = 292,
//	f12 = 293,
//	f13 = 294,
//	f14 = 295,
//	f15 = 296,
//	numlock = 300,
//	capslock = 301,
//	scrolllock = 302,
//	rightshift = 303,
//	leftshift = 304,
//	rightcontrol = 305,
//	leftcontrol = 306,
//	rightalt = 307,
//	leftalt = 308,
//	rightmeta = 309,
//	leftapple = 310,
//	leftwindows = 311,
//	rightwindows = 312,
//	altgr = 313,
//	help = 315,
//	print = 316,
//	sysreq = 317,
//	Break = 318,
//	menu = 319,
//	mouse0 = 323,
//	mouse1 = 324,
//	mouse2 = 325,
//	mouse3 = 326,
//	mouse4 = 327,
//	mouse5 = 328,
//	mouse6 = 329,
//	none = 0,
//};
//
//
//
//namespace uwd_engine {
//
//	using namespace uwd_private;
//
//	class uwd_builder {
//
//	public:
//
//		uwd_builder() = default;
//
//		void init() {
//			// No initialization needed - direct calls only
//		}
//
//		void init_unity() {
//			// No initialization needed - direct calls only
//		}
//
//		void init_ntdll() {
//			// No initialization needed - direct calls only
//		}
//
//		void init_steam()
//		{
//			// No initialization needed - direct calls only
//		}
//
//	private:
//
//		union argument_holder {
//
//			void* _ptr;
//			uintptr_t		_uintptr;
//			float			_float;
//			double			_double;
//			const char* _cstr;
//			int				_int;
//			unsigned int	_uint;
//			bool			_bool;
//			std::nullptr_t	_null;
//			KeyCode			_keycode;
//
//			argument_holder(void* ptr) : _ptr(ptr) {}
//			argument_holder(uintptr_t uint) : _uintptr(uint) {}
//			argument_holder(float f) : _float(f) {}
//			argument_holder(double d) : _double(d) {}
//			argument_holder(const char* cstr) : _cstr(cstr) {}
//			argument_holder(int i) : _int(i) {}
//			argument_holder(unsigned int i) : _uint(i) {}
//			argument_holder(bool b) : _bool(b) {}
//			argument_holder(std::nullptr_t null) : _null(null) {}
//			argument_holder(KeyCode i) : _keycode(i) {}
//			argument_holder() = default;
//
//		};
//
//		uwd_frames get_default_frames() {
//			// Not needed for direct calls
//			uwd_frames frames;
//			memset(&frames, 0, sizeof(frames));
//			return frames;
//		}
//
//	public:
//
//		template <typename T = uintptr_t>
//		auto generate(T dest, uwd_frames* frames = nullptr) {
//
//			unwind_cfg		config;
//			memset(&config, 0, sizeof(unwind_cfg));
//
//			// Just store the function pointer, no stack spoofing needed
//			config.spoof_ptr = reinterpret_cast <void*> (dest);
//
//			return config;
//
//		}
//		
//#define dont_use_spoofcall
//
//#ifdef dont_use_spoofcall
//		template <typename T = uintptr_t, typename... Args>
//			__forceinline T call(unwind_cfg* config, Args... args) {
//				constexpr auto args_cnt = sizeof...(Args);
//
//				if constexpr (args_cnt > 0) {
//					argument_holder args_arr[args_cnt] = { argument_holder(args)... };
//					bool float_arr[args_cnt] = { std::is_floating_point<Args>::value... };
//
//					memcpy(config->args, &args_arr, args_cnt * 9);
//					memcpy(config->is_floating, &float_arr, sizeof(config->is_floating));
//				}
//
//				static_assert(args_cnt < 9, "Exceeded maximum amount of arguments for spoofcall!");
//
//				config->args_cnt = args_cnt;
//				config->ret_addr = _AddressOfReturnAddress();
//
//				// Directly call the function instead of spoofing
//				using FunctionPointer = T(*)(Args...);
//				return reinterpret_cast<FunctionPointer>(config->spoof_ptr)(args...);
//			}
//#else
//		template <typename T = uintptr_t, typename... Args>
//		__forceinline T call(unwind_cfg* config, Args... args) {
//
//			// was built according to https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention?view=msvc-170.
//
//			constexpr auto	args_cnt = sizeof... (Args);
//
//			if constexpr (args_cnt > 0)
//			{
//				argument_holder args_arr[args_cnt] = { argument_holder(args)... };
//				bool			float_arr[args_cnt] = { std::is_floating_point <Args>::value... };
//
//				memcpy(config->args, &args_arr, args_cnt * 8);
//				memcpy(config->is_floating, &float_arr, sizeof(config->is_floating));
//			}
//
//			static_assert(args_cnt < 9, "Exceeded maximum amount of arguments for spoofcall!");
//			 //prepare to jmp.
//			config->args_cnt = args_cnt;
//			config->ret_addr = _AddressOfReturnAddress();
//
//			// do nothing, just a direct call to needed place.
//			if constexpr (std::is_same_v <T, void>) {
//
//				spoof_call(config);
//
//			}
//			else {
//
//				// floating points.
//				if constexpr (std::is_floating_point_v <T> || std::is_same_v<T, float>) {
//					spoof_call(config);
//					return sizeof(T) == sizeof(float) ? get_float_register() : get_double_register();
//				}
//
//				// and whatever else.
//				return (T)(spoof_call(config));
//
//			}
//
//		}
//#endif
//
//	private:
//
//		uint64_t m_kernel_base = 0;
//		uint32_t m_rt_table_size = 0;
//		PIMAGE_RUNTIME_FUNCTION_ENTRY m_entries = nullptr;
//
//	} inline gwd_nigger;
//
//}


#pragma once

#include <vector>
#include "search.h"
#include "nt.h"

enum KeyCode
{
	backspace = 8,
	tab = 9,
	clear = 12,
	Return = 13,
	pause = 19,
	escape = 27,
	space = 32,
	exclaim = 33,
	doublequote = 34,
	hashh = 35,
	dollar = 36,
	percent = 37,
	ampersand = 38,
	quote = 39,
	leftparen = 40,
	rightparen = 41,
	asterisk = 42,
	plus = 43,
	comma = 44,
	minus = 45,
	period = 46,
	slash = 47,
	zero = 48,
	one = 49,
	two = 50,
	three = 51,
	four = 52,
	five = 53,
	six = 54,
	seven = 55,
	eight = 56,
	nine = 57,
	colon = 58,
	semicolon = 59,
	less = 60,
	equals = 61,
	greater = 62,
	question = 63,
	at = 64,
	leftbracket = 91,
	backslash = 92,
	rightbracket = 93,
	caret = 94,
	underscore = 95,
	backquote = 96,
	a = 97,
	b = 98,
	c = 99,
	d = 100,
	e = 101,
	f = 102,
	g = 103,
	h = 104,
	i = 105,
	j = 106,
	k = 107,
	l = 108,
	m = 109,
	n = 110,
	o = 111,
	p = 112,
	q = 113,
	r = 114,
	s = 115,
	t = 116,
	u = 117,
	v = 118,
	w = 119,
	x = 120,
	y = 121,
	z = 122,
	leftcurlybracket = 123,
	pipe = 124,
	rightcurlybracket = 125,
	tilde = 126,
	Delete = 127,
	keypad0 = 256,
	keypad1 = 257,
	keypad2 = 258,
	keypad3 = 259,
	keypad4 = 260,
	keypad5 = 261,
	keypad6 = 262,
	keypad7 = 263,
	keypad8 = 264,
	keypad9 = 265,
	keypadperiod = 266,
	keypaddivide = 267,
	keypadmultiply = 268,
	keypadminus = 269,
	keypadplus = 270,
	keypadenter = 271,
	keypadequals = 272,
	uparrow = 273,
	downarrow = 274,
	rightarrow = 275,
	leftarrow = 276,
	insert = 277,
	home = 278,
	end = 279,
	pageup = 280,
	pagedown = 281,
	f1 = 282,
	f2 = 283,
	f3 = 284,
	f4 = 285,
	f5 = 286,
	f6 = 287,
	f7 = 288,
	f8 = 289,
	f9 = 290,
	f10 = 291,
	f11 = 292,
	f12 = 293,
	f13 = 294,
	f14 = 295,
	f15 = 296,
	numlock = 300,
	capslock = 301,
	scrolllock = 302,
	rightshift = 303,
	leftshift = 304,
	rightcontrol = 305,
	leftcontrol = 306,
	rightalt = 307,
	leftalt = 308,
	rightmeta = 309,
	leftapple = 310,
	leftwindows = 311,
	rightwindows = 312,
	altgr = 313,
	help = 315,
	print = 316,
	sysreq = 317,
	Break = 318,
	menu = 319,
	mouse0 = 323,
	mouse1 = 324,
	mouse2 = 325,
	mouse3 = 326,
	mouse4 = 327,
	mouse5 = 328,
	mouse6 = 329,
	none = 0,
};



namespace uwd_engine {

	using namespace uwd_private;

	class uwd_builder {

	public:

		uwd_builder() = default;

		void init() {
			m_kernel_base = reinterpret_cast <uint64_t> (Memory::ModuleBase(_("GameAssembly.dll")));
			m_entries = reinterpret_cast <PIMAGE_RUNTIME_FUNCTION_ENTRY> (get_exception_dir(m_kernel_base, &m_rt_table_size));
		}

		void init_unity() {
			m_kernel_base = reinterpret_cast <uint64_t> (Memory::ModuleBase(_("UnityPlayer.dll")));
			m_entries = reinterpret_cast <PIMAGE_RUNTIME_FUNCTION_ENTRY> (get_exception_dir(m_kernel_base, &m_rt_table_size));
		}

		void init_ntdll() {
			m_kernel_base = reinterpret_cast <uint64_t> (Memory::ModuleBase(_("KERNEL32.dll")));
			m_entries = reinterpret_cast <PIMAGE_RUNTIME_FUNCTION_ENTRY> (get_exception_dir(m_kernel_base, &m_rt_table_size));
		}

		void init_steam()
		{
			m_kernel_base = reinterpret_cast <uint64_t> (Memory::ModuleBase(_("steam_api64.dll")));
			m_entries = reinterpret_cast <PIMAGE_RUNTIME_FUNCTION_ENTRY> (get_exception_dir(m_kernel_base, &m_rt_table_size));
		}

	private:

		union argument_holder {

			void* _ptr;
			uintptr_t		_uintptr;
			float			_float;
			double			_double;
			const char* _cstr;
			int				_int;
			unsigned int	_uint;
			bool			_bool;
			std::nullptr_t	_null;
			KeyCode			_keycode;

			argument_holder(void* ptr) : _ptr(ptr) {}
			argument_holder(uintptr_t uint) : _uintptr(uint) {}
			argument_holder(float f) : _float(f) {}
			argument_holder(double d) : _double(d) {}
			argument_holder(const char* cstr) : _cstr(cstr) {}
			argument_holder(int i) : _int(i) {}
			argument_holder(unsigned int i) : _uint(i) {}
			argument_holder(bool b) : _bool(b) {}
			argument_holder(std::nullptr_t null) : _null(null) {}
			argument_holder(KeyCode i) : _keycode(i) {}
			argument_holder() = default;

		};

		uwd_frames get_default_frames() {

			uwd_frames frames;


			frames.modules[0] = reinterpret_cast <uintptr_t> (Memory::ModuleBase(_("KERNEL32.DLL")));
			frames.exp[0] = nt_get_export(reinterpret_cast <uint8_t*> (frames.modules[0]), _("BaseThreadInitThunk"));

			frames.modules[1] = reinterpret_cast <uintptr_t> (Memory::ModuleBase(_("ntdll.dll")));
			frames.exp[1] = nt_get_export(reinterpret_cast <uint8_t*> (frames.modules[1]), _("RtlUserThreadStart"));

			return frames;
		}

	public:

		template <typename T = uintptr_t>
		auto generate(T dest, uwd_frames* frames = nullptr) {
			// no stack spoofing: call() goes straight to the function, so no gadget search
			unwind_cfg config;
			memset(&config, 0, sizeof(unwind_cfg));
			config.spoof_ptr = reinterpret_cast <void*> (dest);
			return config;
		}


		template <typename T = uintptr_t, typename... Args>
		__forceinline T call(unwind_cfg* config, Args... args) {
			constexpr auto args_cnt = sizeof...(Args);

			if constexpr (args_cnt > 0) {
				argument_holder args_arr[args_cnt] = { argument_holder(args)... };
				bool float_arr[args_cnt] = { std::is_floating_point<Args>::value... };

				memcpy(config->args, &args_arr, args_cnt * 9);
				memcpy(config->is_floating, &float_arr, sizeof(config->is_floating));
			}

			static_assert(args_cnt < 9, "Exceeded maximum amount of arguments for spoofcall!");

			config->args_cnt = args_cnt;
			config->ret_addr = _AddressOfReturnAddress();

			// Directly call the function instead of spoofing
			using FunctionPointer = T(*)(Args...);
			return reinterpret_cast<FunctionPointer>(config->spoof_ptr)(args...);
		}

		//template <typename T = uintptr_t, typename... Args>
		//__forceinline T call(unwind_cfg* config, Args... args) {

		//	// was built according to https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention?view=msvc-170.


		//	constexpr auto	args_cnt = sizeof... (Args);

		//	if constexpr (args_cnt > 0)
		//	{
		//		argument_holder args_arr[args_cnt] = { argument_holder(args)... };
		//		bool			float_arr[args_cnt] = { std::is_floating_point <Args>::value... };

		//		memcpy(config->args, &args_arr, args_cnt * 8);
		//		memcpy(config->is_floating, &float_arr, sizeof(config->is_floating));
		//	}

		//	static_assert(args_cnt < 9, "Exceeded maximum amount of arguments for spoofcall!");
		//	// prepare to jmp.
		//	config->args_cnt = args_cnt;
		//	config->ret_addr = _AddressOfReturnAddress();

		//	// do nothing, just a direct call to needed place.
		//	if constexpr (std::is_same_v <T, void>) {

		//		spoof_call(config);

		//	}
		//	else {

		//		// floating points.
		//		if constexpr (std::is_floating_point_v <T> || std::is_same_v<T, float>) {
		//			spoof_call(config);
		//			return sizeof(T) == sizeof(float) ? get_float_register() : get_double_register();
		//		}

		//		// and whatever else.
		//		return (T)(spoof_call(config));

		//	}

		//}


	private:

		uint64_t m_kernel_base;
		uint32_t m_rt_table_size;
		PIMAGE_RUNTIME_FUNCTION_ENTRY m_entries;

	} inline gwd_nigger;

}