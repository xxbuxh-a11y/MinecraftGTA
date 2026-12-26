#include "hud_renderer.h"

static volatile int hud_initialized = 0;
static volatile int hud_visible = 0;
static volatile int hud_image_loaded = 0;

static MinecraftHUDImage hud_image;
static uint32_t screen_width = 0;
static uint32_t screen_height = 0;

int MinecraftHUD_Initialize(void)
{
    hud_visible = 0;
    hud_image_loaded = 0;
    hud_initialized = 1;
    return 0;
}

void MinecraftHUD_Shutdown(void)
{
    hud_visible = 0;
    hud_image_loaded = 0;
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

int MinecraftHUD_LoadImage(const MinecraftHUDImage *image)
{
    if (!hud_initialized || !image || !image->pixels)
        return -1;

    if (!image->width || !image->height || image->stride < image->width * 4)
        return -1;

    hud_image = *image;
    hud_image_loaded = 1;
    return 0;
}

void MinecraftHUD_SetScreenSize(uint32_t width, uint32_t height)
{
    screen_width = width;
    screen_height = height;
}

int MinecraftHUD_IsImageLoaded(void)
{
    return hud_initialized && hud_image_loaded;
}
