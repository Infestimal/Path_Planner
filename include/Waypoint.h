#pragma once

#include "raylib.h"
#include "Bezier.h"
#include <string>
#include <vector>

Vector2 toScreen(Point point);

struct Waypoint {
    double t;
    std::string action;
};

inline double findClosestT(
    const Bezier& curve,
    Vector2 mouse
) {
    double closestT = 0;
    double closestDistance = 1e30;

    for (int i = 0; i <= 200; i++) {
        double t = i / 200.0;

        Vector2 position =
            toScreen(curve.GeneratePoint(t));

        double dx = mouse.x - position.x;
        double dy = mouse.y - position.y;

        double distance = dx * dx + dy * dy;

        if (distance < closestDistance) {
            closestDistance = distance;
            closestT = t;
        }
    }

    return closestT;
}