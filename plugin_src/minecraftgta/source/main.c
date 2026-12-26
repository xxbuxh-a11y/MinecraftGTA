#include <stdint.h>
#include <stdbool.h>

#include <orbis/Pad.h>
#include <orbis/libkernel.h>

#include "plugin_common.h"
#include "Utilities.h"

attr_public const char *g_pluginName = "MinecraftGTA";
attr_public const char *g_pluginDesc = "Minecraft-style GTA V Survival";
attr_public const char *g_pluginAuth = "xxbuxh-a11y";
attr_public uint32_t g_pluginVersion = 0x00000100;

static bool g_previous_combo = false;
static bool g_minecraft_mode = false;

HOOK_INIT(scePadReadState);

int32_t scePadReadState_hook(int32_t handle, OrbisPadData *data)
{
    int32_t result = HOOK_CONTINUE(
        scePadReadState,
        int32_t (*)(int32_t, OrbisPadData *),
        handle,
        data
    );

    if (result == 0 && data != NULL && data->connected)
    {
        uint32_t combo =
            ORBIS_PAD_BUTTON_UP | ORBIS_PAD_BUTTON_SQUARE;

        bool pressed = (data->buttons & combo) == combo;

        if (pressed && !g_previous_combo)
        {
            g_minecraft_mode = !g_minecraft_mode;

            if (g_minecraft_mode)
                NotifyStatic(TEX_ICON_SYSTEM, "MINECRAFT MODE ON");
            else
                NotifyStatic(TEX_ICON_SYSTEM, "MINECRAFT MODE OFF");
        }

        g_previous_combo = pressed;
    }
    else
    {
        g_previous_combo = false;
    }

    return result;
}

int32_t attr_public plugin_load(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;

    g_previous_combo = false;
    g_minecraft_mode = false;

    final_printf("[MinecraftGTA] Installing controller hook.\n");

    HOOK32(scePadReadState);

    NotifyStatic(TEX_ICON_SYSTEM, "MinecraftGTA controller hook installed!");

    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;

    UNHOOK(scePadReadState);

    final_printf("[MinecraftGTA] Plugin Unloaded.\n");

    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}
