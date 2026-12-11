#include "inc\natives.h"
#include "inc\types.h"
#include "inc\enums.h"
#include "inc\main.h"
#include <windows.h>
#include <string>

bool isAssassinActive = false;
int assassinToggleKey = 0x4B; // حرف K
int martialArtsKey = 0x4A;    // حرف J
int enableVisuals = 1;
float meleeMultiplier = 2.0f;

void ShowNotification(const char* text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text);
    UI::_DRAW_NOTIFICATION(false, false);
}

void LoadSettings() {
    char path[MAX_PATH];
    GetFullPathNameA("MyCustomMod.ini", MAX_PATH, path, NULL);

    assassinToggleKey = GetPrivateProfileIntA("Keys", "AssassinKey", 0x4B, path);
    martialArtsKey = GetPrivateProfileIntA("Keys", "MartialArtsKey", 0x4A, path);
    enableVisuals = GetPrivateProfileIntA("Visuals", "EnableFilter", 1, path);

    char buffer[32];
    GetPrivateProfileStringA("AssassinMode", "MeleeDamage", "2.0", buffer, 32, path);
    meleeMultiplier = std::stof(buffer);
}

void ScriptMain() {
    LoadSettings();
    ShowNotification("~g~MyCustomMod v1.0 Loaded!");

    if (enableVisuals == 1) {
        GRAPHICS::SET_TIMECYCLE_MODIFIER("cinema");
        GRAPHICS::SET_TIMECYCLE_MODIFIER_STRENGTH(0.3f);
    }

    while (true) {
        Player player = PLAYER::PLAYER_ID();
        Ped playerPed = PLAYER::PLAYER_PED_ID();

        // 1. وضع القاتل المحترف (حرف K)
        if (GetAsyncKeyState(assassinToggleKey) & 1) {
            isAssassinActive = !isAssassinActive;

            if (isAssassinActive) {
                PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(player, meleeMultiplier);
                PLAYER::SET_POLICE_IGNORE_PLAYER(player, true);
                ShowNotification("~r~Assassin Mode: ~g~ON");
            } else {
                PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(player, 1.0f);
                PLAYER::SET_POLICE_IGNORE_PLAYER(player, false);
                ShowNotification("~r~Assassin Mode: ~w~OFF");
            }
        }

        // 2. حركة الفنون القتالية (حرف J)
        if (GetAsyncKeyState(martialArtsKey) & 1) {
            const char* animDict = "melee@unarmed@streamed_core";
            const char* animName = "heavy_punch_a";

            STREAMING::REQUEST_ANIM_DICT(animDict);
            while (!STREAMING::HAS_ANIM_DICT_LOADED(animDict)) {
                WAIT(0);
            }
            AI::TASK_PLAY_ANIM(playerPed, animDict, animName, 8.0f, -8.0f, -1, 0, 0, false, false, false);
        }

        WAIT(0);
    }
}

void main() {
    ScriptMain();
}
