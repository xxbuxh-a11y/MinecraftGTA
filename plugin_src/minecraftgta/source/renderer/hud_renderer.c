#include "hud_renderer.h"
#include "assets/hud_png_decode.h"

#include <stdint.h>
#include <limits.h>

static volatile int hud_initialized = 0;
static volatile int hud_visible = 0;
static volatile int hud_image_loaded = 0;

static MinecraftHUDImage hud_image;
static uint8_t *hud_owned_pixels = 0;

static uint32_t screen_width = 0;
static uint32_t screen_height = 0;

int MinecraftHUD_Initialize(void)
{
    hud_visible = 0;
    hud_image_loaded = 0;
    hud_initialized = 0;

    if (hud_owned_pixels)
    {
        MinecraftHUD_FreeDecodedPNG(hud_owned_pixels);
        hud_owned_pixels = 0;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    uint8_t *pixels = 0;

    int result = MinecraftHUD_DecodeEmbeddedPNG(
        &pixels,
        &width,
        &height
    );

    if (result != 0 || !pixels || width == 0 || height == 0)
        return -1;

    if (width > UINT32_MAX / 4)
    {
        MinecraftHUD_FreeDecodedPNG(pixels);
        return -2;
    }

    MinecraftHUDImage image;
    image.pixels = pixels;
    image.width = width;
    image.height = height;
    image.stride = width * 4;

    hud_initialized = 1;

    result = MinecraftHUD_LoadImage(&image);

    if (result != 0)
    {
        hud_initialized = 0;
        MinecraftHUD_FreeDecodedPNG(pixels);
        return -3;
    }

    hud_owned_pixels = pixels;
    return 0;
}

void MinecraftHUD_Shutdown(void)
{
    hud_visible = 0;
    hud_image_loaded = 0;
    hud_initialized = 0;

    if (hud_owned_pixels)
    {
        MinecraftHUD_FreeDecodedPNG(hud_owned_pixels);
        hud_owned_pixels = 0;
    }

    hud_image.pixels = 0;
    hud_image.width = 0;
    hud_image.height = 0;
    hud_image.stride = 0;
}

void MinecraftHUD_SetVisible(int visible)
{
    if (hud_initialized && hud_image_loaded)
        hud_visible = visible != 0;
}

int MinecraftHUD_IsVisible(void)
{
    return hud_initialized && hud_image_loaded && hud_visible;
}

int MinecraftHUD_LoadImage(const MinecraftHUDImage *image)
{
    if (!hud_initialized || !image || !image->pixels)
        return -1;

    if (!image->width || !image->height)
        return -1;

    if (image->width > UINT32_MAX / 4)
        return -1;

    if (image->stride < image->width * 4)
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
