#include <Windows.h>
#include "script.h"
#include "natives.h"

namespace {
    bool menuOpen = false;
    bool godMode = false;
    int selected = 0;

    constexpr int ITEM_COUNT = 7;
    const char* labels[ITEM_COUNT] = {
        "Invincibility",
        "Restore health + armour",
        "Repair current vehicle",
        "Clean current vehicle",
        "Clear wanted level",
        "Set clear weather",
        "Set midday"
    };

    bool Pressed(int key) {
        return (GetAsyncKeyState(key) & 1) != 0;
    }

    void DrawText(const char* value, float x, float y, float scale, bool centered = false) {
        HUD::SET_TEXT_FONT(0);
        HUD::SET_TEXT_SCALE(0.0f, scale);
        HUD::SET_TEXT_COLOUR(245, 245, 245, 255);
        HUD::SET_TEXT_CENTRE(centered);
        HUD::BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
        HUD::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(value);
        HUD::END_TEXT_COMMAND_DISPLAY_TEXT(x, y, 0);
    }

    void DrawPanel(float x, float y, float w, float h,
                   int r, int g, int b, int a) {
        GRAPHICS::DRAW_RECT(x, y, w, h, r, g, b, a, false);
    }

    void Notify(const char* message) {
        HUD::BEGIN_TEXT_COMMAND_THEFEED_POST("STRING");
        HUD::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(message);
        HUD::END_TEXT_COMMAND_THEFEED_POST_TICKER(false, false);
    }

    void ActivateItem() {
        const Player player = PLAYER::PLAYER_ID();
        const Ped ped = PLAYER::PLAYER_PED_ID();
        const Vehicle vehicle = PED::GET_VEHICLE_PED_IS_IN(ped, false);

        switch (selected) {
        case 0:
            godMode = !godMode;
            PLAYER::SET_PLAYER_INVINCIBLE(player, godMode);
            Notify(godMode ? "VORTEX: Invincibility ON" : "VORTEX: Invincibility OFF");
            break;
        case 1:
            ENTITY::SET_ENTITY_HEALTH(ped, 200, 0, 0);
            PED::SET_PED_ARMOUR(ped, 100);
            Notify("VORTEX: Health and armour restored");
            break;
        case 2:
            if (vehicle != 0) {
                VEHICLE::SET_VEHICLE_FIXED(vehicle);
                VEHICLE::SET_VEHICLE_DEFORMATION_FIXED(vehicle);
                Notify("VORTEX: Vehicle repaired");
            } else {
                Notify("VORTEX: Enter a vehicle first");
            }
            break;
        case 3:
            if (vehicle != 0) {
                VEHICLE::SET_VEHICLE_DIRT_LEVEL(vehicle, 0.0f);
                Notify("VORTEX: Vehicle cleaned");
            } else {
                Notify("VORTEX: Enter a vehicle first");
            }
            break;
        case 4:
            PLAYER::CLEAR_PLAYER_WANTED_LEVEL(player);
            Notify("VORTEX: Wanted level cleared");
            break;
        case 5:
            MISC::SET_WEATHER_TYPE_NOW("EXTRASUNNY");
            Notify("VORTEX: Weather changed");
            break;
        case 6:
            CLOCK::SET_CLOCK_TIME(12, 0, 0);
            Notify("VORTEX: Time set to midday");
            break;
        }
    }

    void DrawMenu() {
        const float x = 0.19f;
        const float y = 0.23f;
        const float w = 0.31f;
        const float row = 0.039f;
        const float h = 0.078f + ITEM_COUNT * row;

        DrawPanel(x + w / 2.0f, y + h / 2.0f, w, h, 13, 16, 23, 225);
        DrawPanel(x + w / 2.0f, y + 0.028f, w, 0.056f, 35, 91, 150, 245);
        DrawText("VORTEX TRAINER", x + w / 2.0f, y + 0.010f, 0.34f, true);

        for (int i = 0; i < ITEM_COUNT; ++i) {
            const float itemY = y + 0.078f + i * row;
            if (i == selected) {
                DrawPanel(x + w / 2.0f, itemY + 0.014f,
                          w - 0.012f, row - 0.002f, 55, 105, 155, 210);
            }
            DrawText(labels[i], x + 0.014f, itemY + 0.003f, 0.28f);
            if (i == 0) {
                DrawText(godMode ? "ON" : "OFF",
                         x + w - 0.045f, itemY + 0.003f, 0.25f);
            }
        }
        DrawText("F5: close  |  UP/DOWN: move  |  ENTER: select",
                 x, y + h + 0.012f, 0.22f);
    }

    void Tick() {
        if (Pressed(VK_F5)) {
            menuOpen = !menuOpen;
        }

        if (!menuOpen) {
            return;
        }

        if (Pressed(VK_UP)) {
            selected = (selected - 1 + ITEM_COUNT) % ITEM_COUNT;
        }
        if (Pressed(VK_DOWN)) {
            selected = (selected + 1) % ITEM_COUNT;
        }
        if (Pressed(VK_RETURN)) {
            ActivateItem();
        }
        if (Pressed(VK_ESCAPE)) {
            menuOpen = false;
        }

        DrawMenu();
    }

    void ScriptMain() {
        while (true) {
            Tick();
            scriptWait(0);
        }
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        scriptRegister(module, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(module);
    }
    return TRUE;
}
