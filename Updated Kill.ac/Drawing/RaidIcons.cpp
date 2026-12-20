#include "pch.h"
#include "RaidIcons.h"

class RaidImageConversion {
public:
    static bool LoadImage_(Texture2D* tex, il2cppArray<unsigned char>* arr)
    {
        using FunctionPointer = bool (*)(Texture2D*, il2cppArray<unsigned char>*);
        // Use FindMethod_2 — it enforces argument_number via class_get_method_from_name.
        // The un-suffixed FindMethod only filters by argc when selected_argument >= 0, so
        // it would return whichever LoadImage overload it hit first (Unity 6 added a
        // ReadOnlySpan<byte> 3-arg variant; calling that with this 2-arg signature
        // corrupts the stack and silently returns false).
        static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<DWORD64>(il2cpp::FindMethod_2(_("ImageConversion"), _("LoadImage"), _("UnityEngine"), 2)));

        static auto func_info = detail::g_uwd_caller->generate(functionPointer);
        auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, tex, arr);
        unsigned char result = (unsigned char)(aaaaa & 0xFF);

        return result;
    }
};

namespace RaidIcons {
    Texture2D* C4Icon = nullptr;
    Texture2D* SatchelIcon = nullptr;
    Texture2D* RocketIcon = nullptr;
    Texture2D* RocketIncendiaryIcon = nullptr;
    Texture2D* ExplosiveAmmoIcon = nullptr;
    Texture2D* MLRSIcon = nullptr;
    Texture2D* MolotovIcon = nullptr;
    Texture2D* HighVelocityRocketIcon = nullptr;
    Texture2D* AKIcon = nullptr;
    Texture2D* MP5Icon = nullptr;



    bool LoadIconFromFile(const char* path, Texture2D** texture) {
        if (!File::Exists(path)) {
           // Log("[ERROR] Icon file missing: %s\n", path);
            return false;
        }

        auto byteArray = File::ReadAllBytes(path);
        if (!byteArray) {
           // Log("[ERROR] Failed to read bytes from: %s\n", path);
            return false;
        }
        

        *texture = Texture2D::New2(2, 2);
        if (!*texture) {
           // Log("[ERROR] Failed to allocate Texture2D for: %s\n", path);
            return false;
        }

        if (RaidImageConversion::LoadImage_(*texture, byteArray)) {
            ((Object*)*texture)->Keep();
           // Log("[SUCCESS] Loaded icon: %s\n", path);
            return true;
        }
        else {
            //Log("[ERROR] Failed to decode image: %s\n", path);
            return false;
        }
    }


    void InitializeIcons() {
        LoadIconFromFile(C4_PATH, &C4Icon);
        
        LoadIconFromFile(SATCHEL_PATH, &SatchelIcon);
        
        LoadIconFromFile(ROCKET_PATH, &RocketIcon);
        
        LoadIconFromFile(ROCKET_INCENDIARY_PATH, &RocketIncendiaryIcon);
        
        LoadIconFromFile(EXPLOSIVE_AMMO_PATH, &ExplosiveAmmoIcon);
        
        LoadIconFromFile(MLRS_PATH, &MLRSIcon);
        
        // Load Molotov icon
        LoadIconFromFile(MOLOTOV_PATH, &MolotovIcon);
        
        // Load High Velocity Rocket icon
        LoadIconFromFile(HIGH_VELOCITY_ROCKET_PATH, &HighVelocityRocketIcon);
        
        // Load AK and MP5 icons
    //    LoadIconFromFile(AK_PATH, &AKIcon);
  //      LoadIconFromFile(MP5_PATH, &MP5Icon);

      // Log("[SUCCESS] all expliosves loaded good! \n");

    }

    Texture2D* GetIcon(EffectType type) {
        switch (type) {
            case EffectType::C4:
                return C4Icon;
            case EffectType::Satchel:
                return SatchelIcon;
            case EffectType::Rocket:
                return RocketIcon;
            case EffectType::RocketIncen:
                return RocketIncendiaryIcon;
            case EffectType::ExplosiveAmmo:
                return ExplosiveAmmoIcon;
            case EffectType::MLRS:
                return MLRSIcon;
            case EffectType::Molotov:
                return MolotovIcon;
            case EffectType::HighVelocityRocket:
                return HighVelocityRocketIcon;
            case EffectType::AK:
                return AKIcon;
            case EffectType::MP5:
                return MP5Icon;
            default:
                return nullptr;
        }
    }

    void CleanupIcons() {
        C4Icon = nullptr;
        SatchelIcon = nullptr;
        RocketIcon = nullptr;
        RocketIncendiaryIcon = nullptr;
        ExplosiveAmmoIcon = nullptr;
        MLRSIcon = nullptr;
        MolotovIcon = nullptr;
        HighVelocityRocketIcon = nullptr;
        AKIcon = nullptr;
        MP5Icon = nullptr;
    }
   
}
