#ifndef MINECRAFTGTA_HUD_RENDERER_H
#define MINECRAFTGTA_HUD_RENDERER_H

#include <stdint.h>

typedef struct
{
    const uint8_t *pixels;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
} MinecraftHUDImage;

int MinecraftHUD_Initialize(void);
void MinecraftHUD_Shutdown(void);
void MinecraftHUD_SetVisible(int visible);
int MinecraftHUD_IsVisible(void);

int MinecraftHUD_LoadImage(const MinecraftHUDImage *image);
void MinecraftHUD_SetScreenSize(uint32_t width, uint32_t height);
int MinecraftHUD_IsImageLoaded(void);

#endif
