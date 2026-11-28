#ifndef VAMPIREC_UI_H
#define VAMPIREC_UI_H

#include "raylib.h"

// Multiples of the font's 14px base size stay crisp.
#define UI_FONT_SMALL 28.0f
#define UI_FONT_MEDIUM 42.0f
#define UI_FONT_LARGE 70.0f

// Palette built around the asset pack outline colour (#221830).
#define UI_BG (Color){34, 24, 48, 255}
#define UI_PANEL (Color){52, 38, 72, 235}
#define UI_PANEL_ACTIVE (Color){88, 64, 116, 245}
#define UI_TEXT (Color){240, 234, 222, 255}
#define UI_MUTED (Color){168, 154, 184, 255}
#define UI_RED (Color){222, 72, 82, 255}
#define UI_GOLD (Color){244, 196, 84, 255}
#define UI_XP (Color){84, 160, 255, 255}

float UiTextWidth(Font font, const char* text, float size);
void UiText(Font font, const char* text, float x, float y, float size, Color color);
void UiTextCentered(Font font, const char* text, float cx, float y, float size, Color color);
void UiTextRight(Font font, const char* text, float right, float y, float size, Color color);
void UiDimScreen(int w, int h, unsigned char alpha);
void UiBar(int x, int y, int w, int h, float ratio, Color fill);
const char* UiFormatTime(float seconds);

#endif
