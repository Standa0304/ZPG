/**
 * @file plain.h
 * @brief Textured plain model
 *
 * Vertex format:
 * position (3) + normal (3) + UV (2) = 8 floats
 */

const float plain[] = {
    // position             normal          UV
     1.0f, 0.0f,  1.0f,    0.0f, 1.0f, 0.0f,    20.0f, 20.0f,
     1.0f, 0.0f, -1.0f,    0.0f, 1.0f, 0.0f,    20.0f,  0.0f,
    -1.0f, 0.0f, -1.0f,    0.0f, 1.0f, 0.0f,     0.0f,  0.0f,

    -1.0f, 0.0f,  1.0f,    0.0f, 1.0f, 0.0f,     0.0f, 20.0f,
     1.0f, 0.0f,  1.0f,    0.0f, 1.0f, 0.0f,    20.0f, 20.0f,
    -1.0f, 0.0f, -1.0f,    0.0f, 1.0f, 0.0f,     0.0f,  0.0f
};