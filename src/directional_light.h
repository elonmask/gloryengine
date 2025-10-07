// src/directional_light.h
#ifndef DIRECTIONAL_LIGHT_H
#define DIRECTIONAL_LIGHT_H

#include "include/raylib.h"

typedef struct DirectionalLight {
    Vector3 direction;
    Color color;
    float intensity;
    float yaw;
    float pitch;
    int dirLoc;
    int colorLoc;
    int intensityLoc;
} DirectionalLight;

void DirectionalLightInit(DirectionalLight* dl, Vector3 dir, Color col, float inten, Shader shader);
void DirectionalLightUpdate(Shader shader, DirectionalLight* dl);
void DirectionalLightSetYawPitch(DirectionalLight* dl, float yaw, float pitch);

#endif // DIRECTIONAL_LIGHT_H