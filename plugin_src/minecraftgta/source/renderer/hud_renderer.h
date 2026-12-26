#ifndef MINECRAFTGTA_HUD_RENDERER_H
#define MINECRAFTGTA_HUD_RENDERER_H

#include <stdint.h>

int MinecraftHUD_Initialize(void);
void MinecraftHUD_Shutdown(void);
void MinecraftHUD_SetVisible(int visible);
int MinecraftHUD_IsVisible(void);

#endif
