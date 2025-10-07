// src/directional_light.c
#include <math.h>
#include "directional_light.h"
#include "include/raymath.h"

void DirectionalLightInit(DirectionalLight* dl, Vector3 dir, Color col, float inten, Shader shader) {
    dl->direction = Vector3Normalize(dir);
    dl->color = col;
    dl->intensity = inten;
    dl->dirLoc = GetShaderLocation(shader, "lightDir");
    dl->colorLoc = GetShaderLocation(shader, "lightColor");
    dl->intensityLoc = GetShaderLocation(shader, "lightIntensity");

    dl->yaw = fmodf(atan2f(dl->direction.z, dl->direction.x) * RAD2DEG + 360.0f, 360.0f);
    dl->pitch = fmodf(asinf(dl->direction.y) * RAD2DEG + 360.0f, 360.0f);
}

void DirectionalLightUpdate(Shader shader, DirectionalLight* dl) {
    float dir[3] = { dl->direction.x, dl->direction.y, dl->direction.z };
    SetShaderValue(shader, dl->dirLoc, dir, SHADER_UNIFORM_VEC3);

    float col[3] = { (float)dl->color.r / 255.0f, (float)dl->color.g / 255.0f, (float)dl->color.b / 255.0f };
    SetShaderValue(shader, dl->colorLoc, col, SHADER_UNIFORM_VEC3);

    SetShaderValue(shader, dl->intensityLoc, &dl->intensity, SHADER_UNIFORM_FLOAT);
}

void DirectionalLightSetYawPitch(DirectionalLight* dl, float yaw, float pitch) {
    dl->yaw = fmodf(yaw, 360.0f);
    dl->pitch = fmodf(pitch, 360.0f);

    float yawRad = dl->yaw * DEG2RAD;
    float pitchRad = dl->pitch * DEG2RAD;
    Vector3 newDir = {
        cosf(yawRad) * cosf(pitchRad),
        sinf(pitchRad),
        sinf(yawRad) * cosf(pitchRad)
    };
    dl->direction = Vector3Normalize(newDir);
}