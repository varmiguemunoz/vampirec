#include "ui/ui.h"

#include <math.h>

float UiTextWidth(Font font, const char* text, float size)
{
  return MeasureTextEx(font, text, size, 0.0f).x;
}

void UiText(Font font, const char* text, float x, float y, float size, Color color)
{
  // One font pixel of drop shadow keeps text readable over the ground.
  float px = size / 14.0f;
  Vector2 pos = {roundf(x), roundf(y)};
  DrawTextEx(font, text, (Vector2){pos.x + px, pos.y + px}, size, 0.0f, UI_BG);
  DrawTextEx(font, text, pos, size, 0.0f, color);
}

void UiTextCentered(Font font, const char* text, float cx, float y, float size, Color color)
{
  UiText(font, text, cx - UiTextWidth(font, text, size) / 2.0f, y, size, color);
}

void UiTextRight(Font font, const char* text, float right, float y, float size, Color color)
{
  UiText(font, text, right - UiTextWidth(font, text, size), y, size, color);
}

void UiDimScreen(int w, int h, unsigned char alpha)
{
  Color c = UI_BG;
  c.a = alpha;
  DrawRectangle(0, 0, w, h, c);
}

void UiBar(int x, int y, int w, int h, float ratio, Color fill)
{
  if (ratio < 0.0f)
    ratio = 0.0f;
  if (ratio > 1.0f)
    ratio = 1.0f;
  DrawRectangle(x, y, w, h, UI_BG);
  DrawRectangle(x + 2, y + 2, (int)((w - 4) * ratio), h - 4, fill);
}

const char* UiFormatTime(float seconds)
{
  int total = (int)seconds;
  return TextFormat("%02d:%02d", total / 60, total % 60);
}
