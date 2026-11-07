#include "raylib.h"

#include "raylib.h"

int main() {
    InitWindow(1000, 760, "Path Planner");

    SetTargetFPS(60);

    Texture2D field = {};

    if (FileExists("assets/field.png")) {
        field = LoadTexture("assets/field.png");
    }

    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(DARKGRAY);

        if (field.id != 0) {
            DrawTexturePro(
                field,
                Rectangle{
                    0, 0,
                    (float)field.width,
                    (float)field.height
                },
                Rectangle{20, 40, 700, 700},
                Vector2{0, 0},
                0,
                WHITE
            );
        } else {
            DrawRectangle(20, 40, 700, 700, GRAY);
            DrawText("Field image missing", 40, 60, 20, WHITE);
        }

        DrawText("Path Planner", 20, 10, 25, WHITE);

        EndDrawing();
    }

    if (field.id != 0) {
        UnloadTexture(field);
    }

    CloseWindow();

    return 0;
}