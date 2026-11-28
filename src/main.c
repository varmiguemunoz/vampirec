#include "core/game.h"
#include "raylib.h"

int main(void)
{
  const int w = 800, h = 450;
  InitWindow(w, h, "vampirec");
  // ESC is handled by the game (pause/back), not as the window close key.
  SetExitKey(KEY_NULL);
  SetTargetFPS(60);
  // Assets are copied next to the executable, so paths work from any working directory.
  ChangeDirectory(GetApplicationDirectory());

  Game game;
  if (!GameInit(&game, w, h))
  {
    TraceLog(LOG_ERROR, "Failed to load assets from %s", GetWorkingDirectory());
    GameClose(&game);
    CloseWindow();
    return 1;
  }

  while (!WindowShouldClose() && !game.quit)
  {
    float dt = GetFrameTime();
    GameUpdate(&game, dt);

    BeginDrawing();
    GameDraw(&game);
    EndDrawing();
  }

  GameClose(&game);
  CloseWindow();
  return 0;
}
