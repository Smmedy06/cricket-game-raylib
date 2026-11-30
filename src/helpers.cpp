#include "helpers.h"
#include <cmath>

// Calculate distance between two Vector2 points
float Vector2Distance(Vector2 v1, Vector2 v2) {
    float dx = v2.x - v1.x;
    float dy = v2.y - v1.y;
    return sqrtf(dx * dx + dy * dy);
}

// Convert Color to float representation (assuming a grayscale approach)
float ColorToFloat(Color color) {
    return (0.299f * color.r + 0.587f * color.g + 0.114f * color.b) / 255.0f;
}
