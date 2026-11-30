#ifndef HELPERS_H
#define HELPERS_H

#include "raylib.h"
#include <algorithm> // Required for std::min and std::max

float Vector2Distance(Vector2 v1, Vector2 v2);
float ColorToFloat(Color color);

template<typename T>
T Clamp(T value, T min, T max) {
    return (value < min) ? min : (value > max) ? max : value;
}

#endif // HELPERS_H
