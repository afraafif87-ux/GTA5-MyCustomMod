#include <windows.h>
#include <string>
#include "inc/main.h"
#include "inc/natives.h"
#include "inc/types.h"
#include "inc/enums.h"
#define _SET_NOTIFICATION_TEXT_ENTRY(s) _SET_NOTIFICATION_TEXT_ENTRY((char*)(s))
#define ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(s) ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME((char*)(s))
#define SET_TIMECYCLE_MODIFIER(s) SET_TIMECYCLE_MODIFIER((char*)(s))
#define REQUEST_ANIM_DICT(s) REQUEST_ANIM_DICT((char*)(s))
#define HAS_ANIM_DICT_LOADED(s) HAS_ANIM_DICT_LOADED((char*)(s))
#define TASK_PLAY_ANIM(p, d, a, ...) TASK_PLAY_ANIM(p, (char*)(d), (char*)(a), __VA_ARGS__)
int enableVisuals = 1;
float filterStrength = 0.85f;
int assassinToggleKey = 0x4B; // حرف K
float meleeMultiplier = 5.0f;
int martialArtsKey = 0x4A;    // حرف J
bool isAssassinActive = false;

void ShowNotification(const char* text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME((char*)text);
    UI::_DRAW_NOTIFICATION(false, false);
}

void LoadSettings() {
    const char* iniPath = ".\\MyCustomMod.ini";
    enableVisuals = GetPrivateProfileIntA("Visuals", "EnableRealisticLighting", 1, iniPath);
    assassinToggleKey = GetPrivateProfileIntA("AssassinMode", "ToggleKey", 0x4B, iniPath);
    martialArtsKey = GetPrivateProfileIntA("MartialArts", "ComboKey", 0x4A, iniPath);

    char buffer[32];
    GetPrivateProfileStringA("Visuals", "FilterStrength", "0.85", buffer, sizeof(buffer), iniPath);
    filterStrength = std::stof(buffer);

    GetPrivateProfileStringA("AssassinMode", "MeleeDamageMultiplier", "5.0", buffer, sizeof(buffer), iniPath);
    meleeMultiplier = std::stof(buffer);
}

void ScriptMain() {
    LoadSettings();
    ShowNotification("~g~MyCustomMod v1.0 Loaded! ~w~Ready.");

    if (enableVisuals == 1) {
        GRAPHICS::SET_TIMECYCLE_MODIFIER("MP_corona_tournament_DOF");
        GRAPHICS::SET_TIMECYCLE_MODIFIER_STRENGTH(filterStrength);
    }

    while (true) {
        Player player = PLAYER::PLAYER_ID();
        Ped playerPed = PLAYER::PLAYER_PED_ID();

        // 1. وضع القاتل المحترف (حرف K)
        if (GetAsyncKeyState(assassinToggleKey) & 1) {
            isAssassinActive = !isAssassinActive;

            if (isAssassinActive) {
                PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(player, meleeMultiplier);
                AUDIO::SET_PED_FOOTSTEPS_SOUND_ENABLED(playerPed, false);
                PLAYER::SET_POLICE_IGNORE_PLAYER(player, true);
                ShowNotification("~r~Assassin Mode: ~g~ON");
            } else {
                PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(player, 1.0f);
                AUDIO::SET_PED_FOOTSTEPS_SOUND_ENABLED(playerPed, true);
                PLAYER::SET_POLICE_IGNORE_PLAYER(player, false);
                ShowNotification("~r~Assassin Mode: ~w~OFF");
            }
        }

        // 2. حركة الفنون القتالية (حرف J)
        if (GetAsyncKeyState(martialArtsKey) & 1) {
            const char* animDict = "melee@unarmed@streamed_core";
            const char* animName = "heavy_punch_b";

            STREAMING::REQUEST_ANIM_DICT(animDict);
            while (!STREAMING::HAS_ANIM_DICT_LOADED(animDict)) {
                WAIT(0);
            }
            AI::TASK_PLAY_ANIM(playerPed, animDict, animName, 8.0f, -8.0f, 900, 0, 0, false, false, false);
        }

        WAIT(0);
    }
}
