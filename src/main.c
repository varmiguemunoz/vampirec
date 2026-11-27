#include "core/game.h"
#include "raylib.h"

int main(void)
{
    const int w = 800, h = 450;
    InitWindow(w, h, "vampirec");
    SetTargetFPS(60);

    Game game;
    GameInit(&game, w, h);

    while (!WindowShouldClose())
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
