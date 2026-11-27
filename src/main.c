#include <stdio.h>
#include <sys/types.h>
#include "raylib.h"

int main(int argc, char *argv[]) {
    const int screenWidth = 800;
    const int screenHeight = 450;

    int playerX = 0;
    int playerY = 0;

    int playerSpeed = 4;

    int bulletX = 0;
    int bulletY = 0;

    bool isShooting = false;

    InitWindow(screenWidth, screenHeight, "raylib");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_RIGHT)) {
            playerX += playerSpeed;
        }
        if (IsKeyDown(KEY_LEFT)) {
            playerX -= playerSpeed;
        }
        if (IsKeyDown(KEY_UP)) {
            playerY -= playerSpeed;
        }
        if (IsKeyDown(KEY_DOWN)) {
            playerY += playerSpeed;
        }
        if (IsKeyPressed(KEY_SPACE) && !isShooting) {
            isShooting = true;
            bulletX = playerX + 10;
            bulletY = playerY;
        }

        BeginDrawing();

            ClearBackground(RAYWHITE);

            if(playerX >= screenWidth - 40) playerX = screenWidth - 40;
            if(playerX <= 0) playerX = 0;
            if(playerY >= screenHeight - 40) playerY = screenHeight - 40;
            if(playerY <= 0) playerY = 0;

            if (isShooting) {
             bulletY -= 6;
             if (bulletY < 0) {
                 isShooting = false;
             }
            }

            if (isShooting) {
                DrawRectangle(bulletX, bulletY, 20, 20, BLUE);
            }

            DrawRectangle(playerX, playerY, 40, 40, RED);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
