#include "GamePCH.h"
#include "Camera.h"

    Camera::Camera(int x, int y, int width, int height)
    {
        glViewport(x, y, width, height);
    }