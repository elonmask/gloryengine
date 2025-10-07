// src/camera.c
#include <math.h>
#include "camera.h"
#include "include/raymath.h"

void FreeCameraInit(FreeCamera* fc, Vector3 position, Vector3 target, float fovy) {
    fc->camera.position = position;
    fc->camera.target = target;
    fc->camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    fc->camera.fovy = fovy;
    fc->camera.projection = CAMERA_PERSPECTIVE;

    Vector3 dir = Vector3Subtract(target, position);
    dir = Vector3Normalize(dir);
    fc->yaw = atan2f(dir.z, dir.x) * RAD2DEG;
    fc->pitch = asinf(dir.y) * RAD2DEG;

    fc->speed = 5.0f;
}

void FreeCameraUpdate(FreeCamera* fc, float deltaTime) {
    // Camera rotation
    Vector2 mouseDelta = GetMouseDelta();
    fc->yaw += mouseDelta.x * 0.2f;
    fc->pitch -= mouseDelta.y * 0.2f;

    if (fc->pitch > 89.0f) fc->pitch = 89.0f;
    if (fc->pitch < -89.0f) fc->pitch = -89.0f;

    // Compute front
    float yawRad = fc->yaw * DEG2RAD;
    float pitchRad = fc->pitch * DEG2RAD;
    Vector3 front = {
        cosf(yawRad) * cosf(pitchRad),
        sinf(pitchRad),
        sinf(yawRad) * cosf(pitchRad)
    };
    front = Vector3Normalize(front);

    // Compute right and up
    Vector3 worldUp = { 0.0f, 1.0f, 0.0f };
    Vector3 right = Vector3Normalize(Vector3CrossProduct(front, worldUp));
    Vector3 up = Vector3Normalize(Vector3CrossProduct(right, front));

    // Camera movement
    float speed = fc->speed * deltaTime;
    Vector3 velocity = { 0.0f, 0.0f, 0.0f };

    if (IsKeyDown(KEY_W)) velocity = Vector3Add(velocity, front);
    if (IsKeyDown(KEY_S)) velocity = Vector3Subtract(velocity, front);
    if (IsKeyDown(KEY_D)) velocity = Vector3Add(velocity, right);
    if (IsKeyDown(KEY_A)) velocity = Vector3Subtract(velocity, right);
    if (IsKeyDown(KEY_E)) velocity = Vector3Add(velocity, worldUp);
    if (IsKeyDown(KEY_Q)) velocity = Vector3Subtract(velocity, worldUp);

    if (Vector3Length(velocity) > 0.0f) {
        velocity = Vector3Normalize(velocity);
        fc->camera.position = Vector3Add(fc->camera.position, Vector3Scale(velocity, speed));
    }

    // Update camera target and up
    fc->camera.target = Vector3Add(fc->camera.position, front);
    fc->camera.up = up;
}