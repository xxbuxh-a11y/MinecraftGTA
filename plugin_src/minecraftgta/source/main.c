#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <orbis/libkernel.h>

#include "plugin_common.h"
#include "renderer/hud_renderer.h"

attr_public const char *g_pluginName = "MinecraftGTA";
attr_public const char *g_pluginDesc = "Minecraft-style GTA V Survival";
attr_public const char *g_pluginAuth = "xxbuxh-a11y";
attr_public uint32_t g_pluginVersion = 0x00000100;

static volatile int g_input_running = 0;
static volatile int g_minecraft_mode = 0;
static volatile int g_inventory_open = 0;

static OrbisPthread g_input_thread;
static int g_input_thread_created = 0;

static void *MinecraftInputThread(void *args)
{
    int32_t userID = 0;
    int32_t padHandle = -1;

    OrbisUserServiceInitializeParams userParams;
    userParams.priority = ORBIS_KERNEL_PRIO_FIFO_LOWEST;

    sceUserServiceInitialize(&userParams);

    int32_t result = sceUserServiceGetInitialUser(&userID);

    if (result < 0) {
        final_printf("[MinecraftGTA] Cannot get user: 0x%08X\n", result);
        g_input_running = 0;
        return NULL;
    }

    while (g_input_running && padHandle < 0) {
        padHandle = scePadGetHandle(userID, 0, 0);

        if (padHandle < 0) {
            sceKernelUsleep(500000);
        }
    }

    if (!g_input_running) {
        return NULL;
    }

    if (padHandle < 0) {
        final_printf("[MinecraftGTA] Existing controller handle unavailable: 0x%08X\n", padHandle);
        return NULL;
    }

    final_printf("[MinecraftGTA] Controller listener started.\n");

    OrbisPadData padData;
    int previousModeCombo = 0;
    int previousTriangle = 0;

    while (g_input_running) {
        result = scePadReadState(padHandle, &padData);

        if (result >= 0 && padData.connected) {
            uint32_t buttons = padData.buttons;

            int modeCombo =
                (buttons & (ORBIS_PAD_BUTTON_UP |
                            ORBIS_PAD_BUTTON_SQUARE)) ==
                (ORBIS_PAD_BUTTON_UP | ORBIS_PAD_BUTTON_SQUARE);

            int triangle =
                (buttons & ORBIS_PAD_BUTTON_TRIANGLE) != 0;

            if (modeCombo && !previousModeCombo) {
                g_minecraft_mode = !g_minecraft_mode;
                MinecraftHUD_SetVisible(g_minecraft_mode);

                if (g_minecraft_mode) {
                    g_inventory_open = 0;
                    NotifyStatic(TEX_ICON_SYSTEM, "MINECRAFT MODE ON");
                } else {
                    g_inventory_open = 0;
                    NotifyStatic(TEX_ICON_SYSTEM, "MINECRAFT MODE OFF");
                }
            }

            if (triangle && !previousTriangle && g_minecraft_mode) {
                g_inventory_open = !g_inventory_open;

                if (g_inventory_open) {
                    NotifyStatic(TEX_ICON_SYSTEM, "CREATIVE INVENTORY OPEN");
                } else {
                    NotifyStatic(TEX_ICON_SYSTEM, "CREATIVE INVENTORY CLOSED");
                }
            }

            previousModeCombo = modeCombo;
            previousTriangle = triangle;
        }

        sceKernelUsleep(16000);
    }

    final_printf("[MinecraftGTA] Controller listener stopped.\n");
    return NULL;
}

int32_t attr_public plugin_load(int32_t argc, const char *argv[])
{
    final_printf("[MinecraftGTA] Plugin Started.\n");

    NotifyStatic(TEX_ICON_SYSTEM, "MinecraftGTA loaded successfully!");
    MinecraftHUD_Initialize();

    g_input_running = 1;

    int32_t result = scePthreadCreate(
        &g_input_thread,
        NULL,
        MinecraftInputThread,
        NULL,
        "MinecraftGTA_Input"
    );

    if (result == 0) {
        g_input_thread_created = 1;
    } else {
        g_input_running = 0;
        final_printf("[MinecraftGTA] Thread creation failed: 0x%08X\n", result);
    }

    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char *argv[])
{
    g_input_running = 0;

    if (g_input_thread_created) {
        scePthreadJoin(g_input_thread, NULL);
        g_input_thread_created = 0;
    }

    g_minecraft_mode = 0;
    g_inventory_open = 0;
    MinecraftHUD_Shutdown();

    final_printf("[MinecraftGTA] Plugin Unloaded.\n");
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args)
{
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args)
{
    return 0;
}
