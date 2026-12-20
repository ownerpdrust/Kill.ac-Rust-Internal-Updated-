#pragma once
enum class TriggerType : uint32_t
{
    HOLD,
    TOGGLE,
    ALWAYS_ON
};

// struct that will be save in cfg
struct KeyButtonData
{
    KeyCode     key;
    TriggerType type;
    bool        isToggled;

    constexpr KeyButtonData(KeyCode     mKey = KeyCode::none,
        TriggerType mType = TriggerType::HOLD,
        bool        mIsToggled = false)
    {
        key = mKey;
        type = mType;
        isToggled = mIsToggled;
    }
};

// struct with additional data
struct KeyButton
{
    double        lastToggleTime;
    KeyButtonData buttonData;

    constexpr KeyButton(KeyCode     mKey = KeyCode::none,
        TriggerType mType = TriggerType::HOLD,
        bool        mIsToggled = false)
        : lastToggleTime(0), buttonData(mKey, mType, mIsToggled)
    {
    }
};

#define KEYNAMEENTRY(x)                                                        \
    {                                                                          \
        KeyCode::x, _(#x)                                                      \
    }
#define KEYNAMEENTRYEX(x, y)                                                   \
    {                                                                          \
        KeyCode::x, _(y)                                                       \
    }

static inline std::string GetKeyString(KeyCode key)
{
    static std::unordered_map<KeyCode, std::string> names = {
      KEYNAMEENTRY(none),
      KEYNAMEENTRY(backspace),
      KEYNAMEENTRY(tab),
      KEYNAMEENTRY(clear),
      KEYNAMEENTRY(Return),
      KEYNAMEENTRY(pause),
      KEYNAMEENTRY(escape),
      KEYNAMEENTRY(exclaim),
      KEYNAMEENTRY(doublequote),
      KEYNAMEENTRY(hashh),
      KEYNAMEENTRY(dollar),
      KEYNAMEENTRY(percent),
      KEYNAMEENTRY(ampersand),
      KEYNAMEENTRY(quote),
      KEYNAMEENTRY(leftparen),
      KEYNAMEENTRY(rightparen),
      KEYNAMEENTRY(asterisk),
      KEYNAMEENTRY(plus),
      KEYNAMEENTRY(comma),
      KEYNAMEENTRY(minus),
      KEYNAMEENTRY(period),
      KEYNAMEENTRY(slash),
      KEYNAMEENTRY(space),
      KEYNAMEENTRY(leftshift),
      KEYNAMEENTRY(leftcontrol),

      KEYNAMEENTRY(zero),
      KEYNAMEENTRY(one),
      KEYNAMEENTRY(two),
      KEYNAMEENTRY(three),
      KEYNAMEENTRY(four),
      KEYNAMEENTRY(five),
      KEYNAMEENTRY(six),
      KEYNAMEENTRY(seven),
      KEYNAMEENTRY(eight),
      KEYNAMEENTRY(nine),

      KEYNAMEENTRY(colon),
      KEYNAMEENTRY(semicolon),
      KEYNAMEENTRY(less),
      KEYNAMEENTRY(equals),
      KEYNAMEENTRY(greater),
      KEYNAMEENTRY(question),
      KEYNAMEENTRY(at),
      KEYNAMEENTRY(leftbracket),
      KEYNAMEENTRY(backslash),
      KEYNAMEENTRY(rightbracket),
      KEYNAMEENTRY(caret),
      KEYNAMEENTRY(underscore),
      KEYNAMEENTRY(backquote),
      KEYNAMEENTRY(a),
      KEYNAMEENTRY(b),
      KEYNAMEENTRY(c),
      KEYNAMEENTRY(d),
      KEYNAMEENTRY(e),
      KEYNAMEENTRY(f),
      KEYNAMEENTRY(g),
      KEYNAMEENTRY(h),
      KEYNAMEENTRY(i),
      KEYNAMEENTRY(j),
      KEYNAMEENTRY(k),
      KEYNAMEENTRY(l),
      KEYNAMEENTRY(m),
      KEYNAMEENTRY(n),
      KEYNAMEENTRY(o),
      KEYNAMEENTRY(p),
      KEYNAMEENTRY(q),
      KEYNAMEENTRY(r),
      KEYNAMEENTRY(s),
      KEYNAMEENTRY(t),
      KEYNAMEENTRY(u),
      KEYNAMEENTRY(v),
      KEYNAMEENTRY(w),
      KEYNAMEENTRY(x),
      KEYNAMEENTRY(y),
      KEYNAMEENTRY(z),
      KEYNAMEENTRY(leftcurlybracket),
      KEYNAMEENTRY(pipe),
      KEYNAMEENTRY(rightcurlybracket),
      KEYNAMEENTRY(tilde),
      KEYNAMEENTRY(Delete),
      KEYNAMEENTRYEX(keypad0, "0"),
      KEYNAMEENTRYEX(keypad1, "1"),
      KEYNAMEENTRYEX(keypad2, "2"),
      KEYNAMEENTRYEX(keypad3, "3"),
      KEYNAMEENTRYEX(keypad4, "4"),
      KEYNAMEENTRYEX(keypad5, "5"),
      KEYNAMEENTRYEX(keypad6, "6"),
      KEYNAMEENTRYEX(keypad7, "7"),
      KEYNAMEENTRYEX(keypad8, "8"),
      KEYNAMEENTRYEX(keypad9, "9"),
      KEYNAMEENTRYEX(keypadperiod, "."),
      KEYNAMEENTRYEX(keypaddivide, "/"),
      KEYNAMEENTRYEX(keypadmultiply, "*"),
      KEYNAMEENTRYEX(keypadminus, "-"),
      KEYNAMEENTRYEX(keypadplus, "+"),
      KEYNAMEENTRY(keypadenter),
      KEYNAMEENTRYEX(keypadequals, "="),
      KEYNAMEENTRY(uparrow),
      KEYNAMEENTRY(downarrow),
      KEYNAMEENTRY(rightarrow),
      KEYNAMEENTRY(leftarrow),
      KEYNAMEENTRY(insert),
      KEYNAMEENTRY(home),
      KEYNAMEENTRY(end),
      KEYNAMEENTRY(pageup),
      KEYNAMEENTRY(pagedown),
      KEYNAMEENTRY(f1),
      KEYNAMEENTRY(f2),
      KEYNAMEENTRY(f3),
      KEYNAMEENTRY(f4),
      KEYNAMEENTRY(f5),
      KEYNAMEENTRY(f6),
      KEYNAMEENTRY(f7),
      KEYNAMEENTRY(f8),
      KEYNAMEENTRY(f9),
      KEYNAMEENTRY(f10),
      KEYNAMEENTRY(f11),
      KEYNAMEENTRY(f12),
      KEYNAMEENTRY(menu),
      KEYNAMEENTRYEX(mouse0, "L Mouse"),
      KEYNAMEENTRYEX(mouse1, "R Mouse"),
      KEYNAMEENTRYEX(mouse2, "M Mouse"),
      KEYNAMEENTRYEX(mouse3, "Mouse 4"),
      KEYNAMEENTRYEX(mouse4, "Mouse 5"),
    };

    auto result = names.find(key);
    if (result == names.end())
        return std::string(_("Unknown"));

    return result->second;
}

static inline std::string GetKeyString(KeyButton& button)
{
    return GetKeyString(button.buttonData.key);
}

inline bool key_state[329];
inline bool prev_key_state[329];


inline void get_key_states() {
    for (int i{ 0 }; i < KeyCode::mouse6; i++) {
        prev_key_state[i] = key_state[i];
        key_state[i] = Input::GetKey((KeyCode)i);
    }
}

inline bool is_key_pressed(int key_code) {
    return key_state[key_code] && !prev_key_state[key_code]; //GetAsyncKeyState( key_code ) & 1;
}

inline bool is_key_held(int key_code) {
    return key_state[key_code];
}

class Cursor {
public:
    static bool get_visible()
    {
        using FunctionPointer = int (*)();
        static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod(_("Cursor"), _("get_visible"), 0, _(""), _("UnityEngine"))));

        // Generate function information using the function pointer.
        static auto func_info = detail::g_uwd_caller->generate(functionPointer);
        auto aaaaa = detail::g_uwd_caller->call<int>(&func_info);
        unsigned char result = (unsigned char)(aaaaa & 0xFF);

        return result;
    }
};


struct TKO
{
    bool      Enabled;
    KeyButton key;
    float     thisFrameTime{};
    TKO() : key(KeyCode::none), Enabled(true) {}
    constexpr TKO(KeyButton _key, bool enabled = false) : Enabled(enabled), key(_key) {}


    bool Active()
    {
        if (Cursor::get_visible())
            return false;

        switch (key.buttonData.type)
        {
        case TriggerType::ALWAYS_ON:
            return this->Enabled;
            break;
        case TriggerType::TOGGLE:
            return this->Enabled && key.buttonData.isToggled;
        case TriggerType::HOLD:
            if (this->Enabled)
                return Input::GetKey(key.buttonData.key);
            break;
        }

        return false;
    }

};


struct TCO
{
    ImColor Color;
    bool    Enable;

    TCO(int r = 0, int g = 0, int b = 0, int a = 255, bool enabled = false)
    {
        Color = ImColor(r, g, b, a);
        Enable = enabled;
    }
};