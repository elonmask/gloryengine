// src/static_mesh.h
#ifndef STATIC_MESH_H
#define STATIC_MESH_H

#include "include/raylib.h"
#include "object.h"

typedef struct StaticMesh {
    Object base;
    Model model;
    Color color;
    char source[256];
} StaticMesh;

void StaticMeshInit(StaticMesh* sm, const char* meshType, Shader shader, Vector3 pos, Vector3 rot, Vector3 scl, Color col);
void StaticMeshInitFromFile(StaticMesh* sm, const char* filePath, Shader shader, Vector3 pos, Vector3 rot, Vector3 scl, Color col);
void StaticMeshDraw(Object* self, Object* selected);
RayCollision StaticMeshGetRayCollision(Object* self, Ray ray);

#endif // STATIC_MESH_H