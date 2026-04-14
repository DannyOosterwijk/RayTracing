#pragma once

class Camera {
public:
    Camera(Vector3 position, float width, float height, float eyeDist);
    Ray GetRay(int x, int y);

    Vector3 position;

    const float width;
    const float height;
    const float eyeDist;

    float widthDiff;
    float heightDiff;
};