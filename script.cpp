#include "inc\natives.h"
#include "inc\types.h"
#include "inc\enums.h"
#include "inc\main.h"
#include <windows.h>

bool isAssassinActive = false;
const int assassinToggleKey = 0x4B; // حرف K
const int martialArtsKey = 0x4A;    // حرف J
const float meleeMultiplier = 2.5f;

void ShowNotification(const char* text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text);
    UI::_DRAW_NOTIFICATION(false, false);
}

void PlayMartialArtsMove(Ped playerPed) {
    const char* animDict = "melee@unarmed@streamed_core";
    const char* animName = "short_0_punch";

    STREAMING::REQUEST_ANIM_DICT((char*)animDict);
    int timeout = 0;
    while (!STREAMING::HAS_ANIM_DICT_LOADED((char*)animDict) && timeout < 50) {
        WAIT(10);
        timeout++;
    }

    if (STREAMING::HAS_ANIM_DICT_LOADED((char*)animDict)) {
        AI::TASK_PLAY_ANIM(playerPed, (char*)animDict, (char*)animName, 8.0f, -8.0f, 600, 0, 0.0f, false, false, false);
        ShowNotification("~b~Martial Arts Strike!");
    }
}

void ScriptMain() {
    ShowNotification("~g~MyCustomMod Loaded! (K: Assassin | J: Martial Arts)");

    while (true) {
        Player player = PLAYER::PLAYER_ID();
        Ped playerPed = PLAYER::PLAYER_PED_ID();

        // 1. وضع القاتل المحترف (حرف K)
        if (GetAsyncKeyState(assassinToggleKey) & 1) {
            isAssassinActive = !isAssassinActive;
            if (isAssassinActive) {
                PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(player, meleeMultiplier);
                PLAYER::SET_POLICE_IGNORE_PLAYER(player, true);
                PLAYER::CLEAR_PLAYER_WANTED_LEVEL(player);
                ShowNotification("~g~Assassin Mode: ON");
            } else {
                PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(player, 1.0f);
                PLAYER::SET_POLICE_IGNORE_PLAYER(player, false);
                ShowNotification("~r~Assassin Mode: OFF");
            }
        }

        // تثبيت تجاهل الشرطة طالما الوضع مفعّل
        if (isAssassinActive) {
            if (PLAYER::GET_PLAYER_WANTED_LEVEL(player) > 0) {
                PLAYER::CLEAR_PLAYER_WANTED_LEVEL(player);
            }
        }

        // 2. حركة الفنون القتالية (حرف J)
        if (GetAsyncKeyState(martialArtsKey) & 1) {
            if (ENTITY::DOES_ENTITY_EXIST(playerPed) && !ENTITY::IS_ENTITY_DEAD(playerPed)) {
                PlayMartialArtsMove(playerPed);
            }
        }

        WAIT(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
        case DLL_PROCESS_ATTACH:
            scriptRegister(hInstance, ScriptMain);
            break;
        case DLL_PROCESS_DETACH:
            scriptUnregister(hInstance);
            break;
    }
    return TRUE;
}
