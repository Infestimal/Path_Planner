#include <algorithm>
#include <string>
#include <sstream>
#include <filesystem>
#include <system_error>
#include <vector>

#include "raylib.h"
#include "Bezier.h"
#include "PathEditor.h"
#include "Waypoint.h"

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
void drawWaypoints(
    const Bezier& curve,
    const std::vector<Waypoint>& waypoints,
    int selectedWaypoint
) {
    for (int i = 0; i < waypoints.size(); i++) {
        Point point =
            curve.GeneratePoint(waypoints[i].t);

        Vector2 position = toScreen(point);

        Color color = ORANGE;

        if (i == selectedWaypoint) {
            color = YELLOW;

            DrawCircleLines(
                position.x,
                position.y,
                12,
                WHITE
            );
        }

        DrawCircleV(position, 7, color);

        DrawText(
            waypoints[i].action.c_str(),
            position.x + 10,
            position.y + 10,
            15,
            WHITE
        );
    }
}

int main() {
    ChangeDirectory(GetApplicationDirectory());
    InitWindow(1000, 760, "Path Planner");

    SetTargetFPS(60);

    Texture2D field = {};

    if (FileExists("assets/field.png")) {
        field = LoadTexture("assets/field.png");
    }

    // Bezier Handle Modifiers
    int selectedHandle = -1;
    int activeHandle = 0;

    // Bezier Editing Modifiers
    bool editing = false;
    std::string coordinateInput;
    std::string status;

    // Create directory for saved and exported paths
    std::error_code error;

    std::filesystem::create_directories("paths", error);

    // Waypoint vector that contains all t paramaterized waypoints.
    std::vector<Waypoint> waypoints;

    // Waypoint Editing Modifiers
    int selectedWaypoint = -1;
    bool editingWaypoint = false;
    std::string waypointInput;
    

    if (error) {
        status = "Directory creation failed";
    }

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();

        // Keyboard controls
        if (!editing && !editingWaypoint) {
            if (IsKeyPressed(KEY_ONE)) activeHandle = 0;
            if (IsKeyPressed(KEY_TWO)) activeHandle = 1;
            if (IsKeyPressed(KEY_THREE)) activeHandle = 2;
            if (IsKeyPressed(KEY_FOUR)) activeHandle = 3;

            // Enter coordinate editing mode
            if (IsKeyPressed(KEY_N)) {
                editing = true;
                coordinateInput.clear();
            }

            // Save path
            if (IsKeyPressed(KEY_S)) {

            if (savePath(curve, waypoints, "paths/default.path")) {
                status = "Path saved";
            } else {
                status = "Save failed";
            }
        }

            // Export path
            if (IsKeyPressed(KEY_E)) {
                if (exportPath(curve, waypoints, "paths/export.txt")) {
                    status = "Path exported";
                } else {
                    status = "Export failed";
                }
            }
            if (IsKeyPressed(KEY_L)) {
                if (loadPath(curve, waypoints, "paths/default.path")) {
                    status = "Path loaded";
                } else {
                  status = "Could not load path";
                }
            }
            if (IsKeyPressed(KEY_W)) {

            double t = findClosestT(
            curve,
            GetMousePosition()
            );

            waypoints.push_back({t, "Waypoint"});

            selectedWaypoint = 
                 static_cast<int>(waypoints.size()) - 1;

            waypointInput.clear();
            editingWaypoint = true;
            }
            if (!waypoints.empty()) {

                if (IsKeyPressed(KEY_DOWN)) {
                    selectedWaypoint++;
                    if (selectedWaypoint >= waypoints.size()) {
                        selectedWaypoint = 0;
                    }
                }

                if (IsKeyPressed(KEY_UP)) {
                    selectedWaypoint--;

                    if (selectedWaypoint < 0) {
                        selectedWaypoint =
                        static_cast<int>(waypoints.size()) - 1;
                    }
                }
                if (IsKeyPressed(KEY_A) && selectedWaypoint >= 0 && selectedWaypoint < waypoints.size()) {
                    waypointInput = waypoints[selectedWaypoint].action;
                    editingWaypoint = true;
                }
                if (IsKeyPressed(KEY_DELETE) && selectedWaypoint >= 0 && selectedWaypoint < waypoints.size()) {

                    waypoints.erase(
                        waypoints.begin() + selectedWaypoint
                    );
                    selectedWaypoint = -1;

                    status = "Waypoint deleted";
                }
            }
        }

        // Manual coordinate editing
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

            // Remove the last character
            if (IsKeyPressed(KEY_BACKSPACE)
                && !coordinateInput.empty()) {

                coordinateInput.pop_back();
            }

            // Submit coordinates
            if (IsKeyPressed(KEY_ENTER)) {
                std::replace(
                    coordinateInput.begin(),
                    coordinateInput.end(),
                    ',',
                    ' '
                );

                std::stringstream input(coordinateInput);

                double x, y;
                std::string extra;

                if ((input >> x >> y)
                    && !(input >> extra)
                    && x >= 0
                    && x <= FIELD_SIZE
                    && y >= 0
                    && y <= FIELD_SIZE) {

                    curve.setHandle(activeHandle, x, y);

                    status = "Point updated";
                    editing = false;
                } else {
                    status = "Invalid coordinates";
                }
            }
        }
        if (editingWaypoint) {
            int character = GetCharPressed();

            while (character > 0) {
                if (character >= 32 && character <= 126 && waypointInput.size() < 40) {
                    waypointInput += static_cast<char>(character);
                }
                character = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !waypointInput.empty()) {
                waypointInput.pop_back();
            }
            if (IsKeyPressed(KEY_ENTER)) {
                if (waypointInput.empty()) {
                    status = "Enter an action name";
                } else {
                    waypoints[selectedWaypoint].action =
                    waypointInput;
                    editingWaypoint = false;
                    status = "Waypoint updated";
                }
            }
        }

        // Mouse controls
        if (!editing) {
            // Select a control point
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

            // Drag the selected control point
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)
                && selectedHandle != -1) {

                Point position = toField(mouse);

                position.x = std::clamp(
                    position.x, 0.0, FIELD_SIZE
                );

                position.y = std::clamp(
                    position.y, 0.0, FIELD_SIZE
                );

                curve.setHandle(
                    selectedHandle,
                    position.x,
                    position.y
                );
            }
        }

        // Release the selected control point
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            selectedHandle = -1;
        }

        // Begin rendering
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

            DrawText(
                "Field image missing",
                40, 60, 20, WHITE
            );
        }

        // Draw the Bezier curve and control points
        drawCurve(curve);
        drawHandles(curve);
        drawWaypoints(curve, waypoints, selectedWaypoint);

        // Application title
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

        // Waypoints
        for (const Waypoint& waypoint : waypoints) {
            Point point = curve.GeneratePoint(waypoint.t);

            Vector2 screen = toScreen(point);

            DrawCircleV(screen, 7, ORANGE);

            DrawText(
                waypoint.action.c_str(),
                screen.x + 10,
                screen.y + 10,
                15,
                WHITE
            );
        }

        // Path length
        DrawText(
            TextFormat("Length: %.2f in", curve.arc_length),
            740, 260, 20, GREEN
        );

        // Editing instructions
        DrawText("Controls", 740, 300, 22, WHITE);

        DrawText("1-4: Select point", 740, 340, 18, WHITE);
        DrawText("N: Edit coordinates", 740, 370, 18, WHITE);
        DrawText("S: Save path", 740, 400, 18, WHITE);
        DrawText("E: Export path", 740, 430, 18, WHITE);
        DrawText("L: Load path", 740, 460, 18, WHITE);
        DrawText("W: Create Waypoint", 740, 490, 18, WHITE);
        DrawText("Up/Down: Select Waypoint", 740, 520, 18, WHITE);
        DrawText("A: Edit Waypoint", 740, 550, 18, WHITE);
        

        // Coordinate input box
        if (editing) {
            DrawText("Enter X Y:", 740, 580, 18, WHITE);

            DrawRectangle(740, 610, 610, 35, BLACK);

            DrawText(coordinateInput.c_str(), 750, 618, 18, WHITE);
        }
        if (editingWaypoint) {
            DrawText("Enter Waypoint Action:", 740, 580, 18, WHITE);
            DrawRectangle(740, 610, 240, 35, BLACK);   
            DrawText(waypointInput.c_str(), 750, 618, 18, WHITE);
        }

        // Status message
        DrawText(status.c_str(), 740, 660, 18, YELLOW);

        EndDrawing();
    }

    // Clean up the field texture
    if (field.id != 0) {
        UnloadTexture(field);
    }

    CloseWindow();

    return 0;
}