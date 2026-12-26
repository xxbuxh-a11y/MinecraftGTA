#include "hud_renderer.h"

static volatile int hud_initialized = 0;
static volatile int hud_visible = 0;

int MinecraftHUD_Initialize(void)
{
    hud_visible = 0;
    hud_initialized = 1;
    return 0;
}

void MinecraftHUD_Shutdown(void)
{
    hud_visible = 0;
    hud_initialized = 0;
}

void MinecraftHUD_SetVisible(int visible)
{
    if (hud_initialized)
        hud_visible = visible != 0;
}

int MinecraftHUD_IsVisible(void)
{
    return hud_initialized && hud_visible;
}
