#include "raylib.h"

int main() {
    InitWindow(1000, 760, "Path Planner");

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(DARKGRAY);

        DrawText("Path Planner", 20, 20, 30, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}