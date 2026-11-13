
#include "raylib.h"
#include "Bezier.h"
#include <algorithm>
#include <string>
#include <sstream>
#include "PathEditor.h"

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

    //Bezier Editing Modifers
    bool editing = false;
    std::string coordinateInput;
    std::string status;

    std::error_code error;

    std::filesystem::create_directories("paths", error);
    while (!WindowShouldClose()) {
    Vector2 mouse = GetMousePosition();
    if (!editing) {
        if (IsKeyPressed(KEY_ONE)) activeHandle = 0;
        if (IsKeyPressed(KEY_TWO)) activeHandle = 1;
        if (IsKeyPressed(KEY_THREE)) activeHandle = 2;
        if (IsKeyPressed(KEY_FOUR)) activeHandle = 3;

        if (IsKeyPressed(KEY_N)) {
            editing = true;
            coordinateInput.clear();
        }
        if (IsKeyPressed(KEY_S)) {
            if (savePath(curve, "paths/default.path")) {
                status = "Path saved";
            } else {
                status = "Save failed";
            }
        }
        if (IsKeyPressed(KEY_E)) {
            if (exportPath(curve, "paths/export.csv")) {
                status = "Path exported";
            } else {
                status = "Export failed";
        }
}
    }

    if (editing) {
        int character = GetCharPressed();

        while (character > 0) {
            if ((character >= '0' && character <= '9')
                || character == '.'
                || character == ' '
                || character == ',') {

                coordinateInput += static_cast<char>(character);
            }

            character = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !coordinateInput.empty()) {

            coordinateInput.pop_back();
        }
        
        if (IsKeyPressed(KEY_ENTER)) {
            std::replace(coordinateInput.begin(), coordinateInput.end(), ',', ' ');

            std::stringstream input(coordinateInput);

            double x, y;
            std::string extra;

            if ((input >> x >> y) && !(input >> extra) && x >= 0 && x <= FIELD_SIZE && y >= 0 && y <= FIELD_SIZE) {
                curve.setHandle(activeHandle, x, y);

                status = "Point updated";
                editing = false;
            } else {
                status = "Invalid coordinates";
            }
        }
    }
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

            BeginDrawing();

        ClearBackground(DARKGRAY);

        // Draw the field image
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

        // Control point coordinates
        DrawText("Control Points", 740, 40, 22, WHITE);

        for (int i = 0; i < 4; i++) {
            Point point = curve.getHandle(i);

            DrawText(
                TextFormat(
                    "P%i: %.2f, %.2f",
                    i, point.x, point.y
                ),
                740,
                80 + i * 40,
                19,
                i == activeHandle ? YELLOW : WHITE
            );
        }

        // Path length
        DrawText(
            TextFormat("Length: %.2f in", curve.arc_length),
            740, 260, 20, GREEN
        );

        // Editing instructions
        DrawText("1-4: Select point", 740, 320, 18, WHITE);
        DrawText("N: Edit coordinates", 740, 350, 18, WHITE);

        if (editing) {
            DrawText("Enter X Y:", 740, 390, 18, WHITE);

            DrawRectangle(740, 420, 240, 35, BLACK);

            DrawText(
                coordinateInput.c_str(),
                750, 428, 18, WHITE
            );
        }

        DrawText(status.c_str(), 740, 490, 18, YELLOW);

        EndDrawing();
    }

    if (field.id != 0) {
        UnloadTexture(field);
    }

    CloseWindow();

    return 0;
}