#pragma once

#include "Bezier.h"
#include <fstream>
#include <iomanip>
#include <filesystem>
#include <string>

bool savePath(
    const Bezier& curve,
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

    file.close();

    return !file.fail();
}
bool exportPath(
    const Bezier& curve,
    const std::string& filename
) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << std::setprecision(15);

    file << "Bezier bezier1(";

    for (int i = 0; i < 4; i++) {
        Point point = curve.getHandle(i);

        file << point.x << ", " << point.y;

        if (i != 3) {
            file << ", ";
        }
    }

    file << ");\n";

    file.close();

    return !file.fail();
}