#pragma once
#include "pch.h"

namespace RaidIcons {
    extern Texture2D* C4Icon;
    extern Texture2D* SatchelIcon;
    extern Texture2D* RocketIcon;
    extern Texture2D* RocketIncendiaryIcon;
    extern Texture2D* ExplosiveAmmoIcon;
    extern Texture2D* MLRSIcon;
    extern Texture2D* MolotovIcon;
    extern Texture2D* HighVelocityRocketIcon;
    extern Texture2D* AKIcon;
    extern Texture2D* MP5Icon;

    constexpr const char* C4_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\explosive.timed.png";
    constexpr const char* SATCHEL_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\explosive.satchel.png";
    constexpr const char* ROCKET_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\ammo.rocket.basic.png";
    constexpr const char* ROCKET_INCENDIARY_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\ammo.rocket.fire.png";
    constexpr const char* EXPLOSIVE_AMMO_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\ammo.rifle.explosive.png";
    constexpr const char* MLRS_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\ammo.rocket.mlrs.png";
    constexpr const char* MOLOTOV_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\grenade.molotov.png";
    constexpr const char* HIGH_VELOCITY_ROCKET_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\ammo.rocket.hv.png";
    constexpr const char* AK_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\weapon.ak47u.png";
    constexpr const char* MP5_PATH = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Rust\\Bundles\\items\\weapon.smg.mp5.png";

    void InitializeIcons();
    
    Texture2D* GetIcon(EffectType type);
    
    void CleanupIcons();

    void InitializeWeaponIcons();
    Texture2D* GetWeaponIcon(const char* weaponName);
    Texture2D* GetWeaponIconByDisplayName(const char* displayName);
    void CleanupWeaponIcons();
}
