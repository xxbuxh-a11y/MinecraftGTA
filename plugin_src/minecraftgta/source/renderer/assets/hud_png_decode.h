#ifndef MINECRAFTGTA_HUD_PNG_DECODE_H
#define MINECRAFTGTA_HUD_PNG_DECODE_H

#include <stdint.h>

int MinecraftHUD_DecodeEmbeddedPNG(
    uint8_t **pixels,
    uint32_t *width,
    uint32_t *height
);

void MinecraftHUD_FreeDecodedPNG(uint8_t *pixels);

#endif
