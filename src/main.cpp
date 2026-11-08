
#include "raylib.h"
#include "Bezier.h"
#include <algorithm>

const double FIELD_SIZE = 144.0;
const double DISPLAY_SIZE = 700.0;

const int FIELD_X = 20;
const int FIELD_Y = 40;

Bezier curve(
    24, 24,
    36, 110,
    108, 110,
    120, 48
);

Vector2 toScreen(Point point) {
    return {
        static_cast<float>(
            FIELD_X + point.x * DISPLAY_SIZE / FIELD_SIZE
        ),
        static_cast<float>(
            FIELD_Y + DISPLAY_SIZE -
            point.y * DISPLAY_SIZE / FIELD_SIZE
        )
    };
}

Point toField(Vector2 point) {
    return {
        (point.x - FIELD_X) * FIELD_SIZE / DISPLAY_SIZE,
        (FIELD_Y + DISPLAY_SIZE - point.y)
            * FIELD_SIZE / DISPLAY_SIZE
    };
}

void drawCurve(const Bezier& curve) {
    std::vector<Point> path = curve.generatePath(100);

    for (int i = 1; i < path.size(); i++) {
        DrawLineEx(
            toScreen(path[i - 1]),
            toScreen(path[i]),
            3,
            GREEN
        );
    }
}

void drawHandles(const Bezier& curve) {
    for (int i = 0; i < 3; i++) {
        DrawLineEx(
            toScreen(curve.getHandle(i)),
            toScreen(curve.getHandle(i + 1)),
            1,
            LIGHTGRAY
        );
    }

    for (int i = 0; i < 4; i++) {
        Vector2 position = toScreen(curve.getHandle(i));

        Color color = YELLOW;

        if (i == 0) {
            color = BLUE;
        } else if (i == 3) {
            color = RED;
        }

        DrawCircleV(position, 8, color);

        DrawText(
            TextFormat("P%i", i),
            position.x + 12,
            position.y - 12,
            18,
            WHITE
        );
    }
}

int main() {
    InitWindow(1000, 760, "Path Planner");

    SetTargetFPS(60);

    Texture2D field = {};

    if (FileExists("assets/field.png")) {
        field = LoadTexture("assets/field.png");
    }

    // Bezier Handle Modifers
    int selectedHandle = -1;
    int activeHandle = 0;
    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        for (int i = 0; i < 4; i++) {
            if (CheckCollisionPointCircle(
                mouse,
                toScreen(curve.getHandle(i)),
                12)) {

            selectedHandle = i;
            activeHandle = i;
            break;
            }
        }   
    }   

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && selectedHandle != -1) {

    Point position = toField(mouse);

    position.x = std::clamp(position.x, 0.0, FIELD_SIZE);
    position.y = std::clamp(position.y, 0.0, FIELD_SIZE);

        curve.setHandle(
            selectedHandle,
            position.x,
            position.y
        );
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        selectedHandle = -1;
    }
    BeginDrawing();

    ClearBackground(DARKGRAY);
    //Checks if the field exists, draws it as a 700x700 image, and if not, it shows that field image is missing.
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
        drawCurve(curve);
        drawHandles(curve);

        DrawText("Path Planner", 20, 10, 25, WHITE);

        EndDrawing();
    }

    if (field.id != 0) {
        UnloadTexture(field);
    }

    CloseWindow();

    return 0;
}