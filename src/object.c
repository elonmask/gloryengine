// src/object.c
#include "object.h"
#include <string.h>

void ObjectInit(Object* obj, Vector3 pos, Vector3 rot, Vector3 scl, DrawFunc draw, GetRayCollisionFunc getCollision) {
    obj->position = pos;
    obj->rotation = rot;
    obj->scale = scl;
    strcpy(obj->name, "Object");
    obj->Draw = draw;
    obj->GetRayCollision = getCollision;
}