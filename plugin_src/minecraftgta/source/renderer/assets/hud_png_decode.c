#define STBI_NO_FAILURE_STRINGS
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#define STBI_NO_STDIO
#define STB_IMAGE_IMPLEMENTATION
#define assert(expression) ((void)0)

#include "stb_image.h"
#include "minecraft_hud_asset.h"
#include "hud_png_decode.h"

#include <limits.h>

int MinecraftHUD_DecodeEmbeddedPNG(
    uint8_t **pixels,
    uint32_t *width,
    uint32_t *height
)
{
    if (!pixels || !width || !height)
        return -1;

    *pixels = 0;
    *width = 0;
    *height = 0;

    if (minecraft_hud_png_size > INT_MAX)
        return -2;

    int w = 0;
    int h = 0;
    int channels = 0;

    unsigned char *decoded = stbi_load_from_memory(
        minecraft_hud_png,
        (int)minecraft_hud_png_size,
        &w,
        &h,
        &channels,
        4
    );

    if (!decoded)
        return -3;

    *pixels = decoded;
    *width = (uint32_t)w;
    *height = (uint32_t)h;

    return 0;
}

void MinecraftHUD_FreeDecodedPNG(uint8_t *pixels)
{
    if (pixels)
        stbi_image_free(pixels);
}
