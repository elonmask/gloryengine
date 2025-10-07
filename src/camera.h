// src/camera.h
#ifndef CAMERA_H
#define CAMERA_H

#include "include/raylib.h"

typedef struct FreeCamera {
    Camera3D camera;
    float yaw;
    float pitch;
    float speed;
} FreeCamera;

void FreeCameraInit(FreeCamera* fc, Vector3 position, Vector3 target, float fovy);
void FreeCameraUpdate(FreeCamera* fc, float deltaTime);

#endif // CAMERA_H