#pragma once

#include <ostream>
#include <string>

struct Position {
    int x;
    int y;

    bool operator==(const Position&) const = default;
    std::string to_string() const {
        return "(" + std::to_string(x) + ", " + std::to_string(y) + ")";
    }
};

struct Size {
    int width;
    int height;

    std::string to_string() const {
        return "(" + std::to_string(width) + "x" + std::to_string(height) + ")";
    }
};
