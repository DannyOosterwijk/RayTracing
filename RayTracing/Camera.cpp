#include "Precomp.h"

Camera::Camera(Vector3 position, float width, float height, float eyeDist) : width(width), height(height), eyeDist(eyeDist), position(position) {
    widthDiff = width / SCRWIDTH;
    heightDiff = height / SCRHEIGHT;
}

Ray Camera::GetRay(int x, int y) {
    return Ray(position, Normalize(Vector3(x * widthDiff - width / 2, -y * heightDiff + height / 2, eyeDist)));
}
