#pragma once

#include "Bezier.h"
#include "Waypoint.h"
#include <fstream>
#include <iomanip>
#include <filesystem>
#include <string>
#include <vector>
#include <cmath>

inline bool savePath(
    const Bezier& curve,
    const std::vector<Waypoint>& waypoints,
    const std::string& filename
) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << std::setprecision(17);

    for (int i = 0; i < 4; i++) {
        Point point = curve.getHandle(i);

        file << point.x << " "
             << point.y << "\n";
    }

    file << "WAYPOINTS " << waypoints.size() << "\n";

    for (const Waypoint& waypoint : waypoints) {
        file << waypoint.t << " "
             << std::quoted(waypoint.action) << "\n";
    }

    file.close();

    return !file.fail();
}

bool exportPath(
    const Bezier& curve,
    const std::vector<Waypoint>& waypoints,
    const std::string& filename
) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << std::setprecision(17);

    // Export the Bezier constructor.
    file << "Bezier bezier1(";

    for (int i = 0; i < 4; i++) {
        Point point = curve.getHandle(i);

        file << point.x << ", " << point.y;

        if (i != 3) {
            file << ", ";
        }
    }

    file << ");\n\n";

    file << "Bezier_Spline spline(bezier1);\n\n";

    // Export waypoint information.
    file << "std::vector<std::pair<double, std::string>> "
         << "waypoints = {\n";

    for (int i = 0; i < waypoints.size(); i++) {
        file << "    {"
             << waypoints[i].t << ", "
             << std::quoted(waypoints[i].action)
             << "}";

        if (i != waypoints.size() - 1) {
            file << ",";
        }

        file << "\n";
    }

    file << "};\n";

    file.close();

    return !file.fail();
}

inline bool loadPath(
    Bezier& curve,
    std::vector<Waypoint>& waypoints,
    const std::string& filename
) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    Point points[4];
    std::vector<Waypoint> loadedWaypoints;

    // Read the four Bezier control points.
    for (int i = 0; i < 4; i++) {
        if (!(file >> points[i].x >> points[i].y)) {
            return false;
        }

        if (!std::isfinite(points[i].x)
            || !std::isfinite(points[i].y)
            || points[i].x < 0 || points[i].x > 144
            || points[i].y < 0 || points[i].y > 144) {
            return false;
        }
    }

    file >> std::ws;

    // Older path files may not contain waypoints.
    if (!file.eof()) {
        std::string header;
        int count;

        if (!(file >> header >> count)
            || header != "WAYPOINTS"
            || count < 0) {
            return false;
        }

        for (int i = 0; i < count; i++) {
            Waypoint waypoint;

            if (!(file >> waypoint.t
                       >> std::quoted(waypoint.action))) {
                return false;
            }

            if (!std::isfinite(waypoint.t)
                || waypoint.t < 0
                || waypoint.t > 1
                || waypoint.action.empty()) {
                return false;
            }

            loadedWaypoints.push_back(waypoint);
        }
    }

    std::string extra;

    if (file >> extra || file.bad()) {
        return false;
    }

    // Only modify the current project after validation
    // so a corrupted file cannot partially replace it.
    curve.updatepoints(
        points[0].x, points[0].y,
        points[1].x, points[1].y,
        points[2].x, points[2].y,
        points[3].x, points[3].y
    );

    waypoints = loadedWaypoints;

    return true;
}