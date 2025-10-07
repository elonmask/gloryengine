// src/object.h
#ifndef OBJECT_H
#define OBJECT_H

#include "include/raylib.h"

typedef struct Object Object;

typedef void (*DrawFunc)(Object* self, Object* selected);
typedef RayCollision (*GetRayCollisionFunc)(Object* self, Ray ray);

struct Object {
    Vector3 position;
    Vector3 rotation;
    Vector3 scale;
    char name[64];
    DrawFunc Draw;
    GetRayCollisionFunc GetRayCollision;
};

void ObjectInit(Object* obj, Vector3 pos, Vector3 rot, Vector3 scl, DrawFunc draw, GetRayCollisionFunc getCollision);

#endif // OBJECT_H