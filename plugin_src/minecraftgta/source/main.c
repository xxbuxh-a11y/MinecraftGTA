#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

#include "plugin_common.h"

attr_public const char *g_pluginName = "MinecraftGTA";
attr_public const char *g_pluginDesc = "Minecraft-style GTA V Survival";
attr_public const char *g_pluginAuth = "xxbuxh-a11y";
attr_public uint32_t g_pluginVersion = 0x00000100;

int32_t attr_public plugin_load(int32_t argc, const char *argv[])
{
    final_printf("[MinecraftGTA] Plugin Started.\n");

    char msg[128] = {0};
    snprintf(msg, sizeof(msg), "MinecraftGTA loaded successfully!");

    NotifyStatic(TEX_ICON_SYSTEM, msg);

    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char *argv[])
{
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
