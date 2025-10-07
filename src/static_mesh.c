// src/static_mesh.c
#include "static_mesh.h"
#include "include/raymath.h"
#include <string.h>

void StaticMeshDraw(Object* self, Object* selected) {
    StaticMesh* sm = (StaticMesh*)self;
    Matrix transform = MatrixIdentity();
    transform = MatrixMultiply(transform, MatrixScale(sm->base.scale.x, sm->base.scale.y, sm->base.scale.z));
    transform = MatrixMultiply(transform, MatrixRotateXYZ((Vector3){ sm->base.rotation.x * DEG2RAD, sm->base.rotation.y * DEG2RAD, sm->base.rotation.z * DEG2RAD }));
    sm->model.transform = transform;

    DrawModel(sm->model, sm->base.position, 1.0f, sm->color);

    if (self == selected) {
        DrawModelWires(sm->model, sm->base.position, 1.0f, YELLOW);
    }
}

RayCollision StaticMeshGetRayCollision(Object* self, Ray ray) {
    StaticMesh* sm = (StaticMesh*)self;
    Matrix scaleMat = MatrixScale(sm->base.scale.x, sm->base.scale.y, sm->base.scale.z);
    Matrix rotMat = MatrixRotateXYZ((Vector3){sm->base.rotation.x * DEG2RAD, sm->base.rotation.y * DEG2RAD, sm->base.rotation.z * DEG2RAD});
    Matrix transMat = MatrixTranslate(sm->base.position.x, sm->base.position.y, sm->base.position.z);
    Matrix fullMat = MatrixMultiply(MatrixMultiply(scaleMat, rotMat), transMat);
    return GetRayCollisionMesh(ray, sm->model.meshes[0], fullMat);
}

void StaticMeshInit(StaticMesh* sm, const char* meshType, Shader shader, Vector3 pos, Vector3 rot, Vector3 scl, Color col) {
    ObjectInit(&sm->base, pos, rot, scl, StaticMeshDraw, StaticMeshGetRayCollision);

    if (TextIsEqual(meshType, "cube") || TextIsEqual(meshType, "floor")) {
        sm->model = LoadModelFromMesh(GenMeshCube(1.0f, 1.0f, 1.0f));
        // Compute smooth normals for cube
        Mesh mesh = sm->model.meshes[0];
        if (mesh.normals && mesh.vertices) {
            for (int i = 0; i < mesh.vertexCount; i += 3) {
                Vector3 v0 = { mesh.vertices[i*3], mesh.vertices[i*3 + 1], mesh.vertices[i*3 + 2] };
                Vector3 v1 = { mesh.vertices[(i+1)*3], mesh.vertices[(i+1)*3 + 1], mesh.vertices[(i+1)*3 + 2] };
                Vector3 v2 = { mesh.vertices[(i+2)*3], mesh.vertices[(i+2)*3 + 1], mesh.vertices[(i+2)*3 + 2] };
                Vector3 normal = Vector3Normalize(Vector3CrossProduct(Vector3Subtract(v1, v0), Vector3Subtract(v2, v0)));
                mesh.normals[i*3] = normal.x; mesh.normals[i*3 + 1] = normal.y; mesh.normals[i*3 + 2] = normal.z;
                mesh.normals[(i+1)*3] = normal.x; mesh.normals[(i+1)*3 + 1] = normal.y; mesh.normals[(i+1)*3 + 2] = normal.z;
                mesh.normals[(i+2)*3] = normal.x; mesh.normals[(i+2)*3 + 1] = normal.y; mesh.normals[(i+2)*3 + 2] = normal.z;
            }
            UpdateMeshBuffer(mesh, 1, mesh.normals, mesh.vertexCount * 3 * sizeof(float), 0);
            sm->model.meshes[0] = mesh;
        }
        strcpy(sm->base.name, TextIsEqual(meshType, "floor") ? "Floor" : "Cube");
    } else if (TextIsEqual(meshType, "sphere")) {
        sm->model = LoadModelFromMesh(GenMeshSphere(0.5f, 32, 32));
        strcpy(sm->base.name, "Sphere");
    } else if (TextIsEqual(meshType, "cone")) {
        sm->model = LoadModelFromMesh(GenMeshCone(0.5f, 1.0f, 32));
        strcpy(sm->base.name, "Cone");
    } else {
        // Default to cube
        sm->model = LoadModelFromMesh(GenMeshCube(1.0f, 1.0f, 1.0f));
        Mesh mesh = sm->model.meshes[0];
        if (mesh.normals && mesh.vertices) {
            for (int i = 0; i < mesh.vertexCount; i += 3) {
                Vector3 v0 = { mesh.vertices[i*3], mesh.vertices[i*3 + 1], mesh.vertices[i*3 + 2] };
                Vector3 v1 = { mesh.vertices[(i+1)*3], mesh.vertices[(i+1)*3 + 1], mesh.vertices[(i+1)*3 + 2] };
                Vector3 v2 = { mesh.vertices[(i+2)*3], mesh.vertices[(i+2)*3 + 1], mesh.vertices[(i+2)*3 + 2] };
                Vector3 normal = Vector3Normalize(Vector3CrossProduct(Vector3Subtract(v1, v0), Vector3Subtract(v2, v0)));
                mesh.normals[i*3] = normal.x; mesh.normals[i*3 + 1] = normal.y; mesh.normals[i*3 + 2] = normal.z;
                mesh.normals[(i+1)*3] = normal.x; mesh.normals[(i+1)*3 + 1] = normal.y; mesh.normals[(i+1)*3 + 2] = normal.z;
                mesh.normals[(i+2)*3] = normal.x; mesh.normals[(i+2)*3 + 1] = normal.y; mesh.normals[(i+2)*3 + 2] = normal.z;
            }
            UpdateMeshBuffer(mesh, 1, mesh.normals, mesh.vertexCount * 3 * sizeof(float), 0);
            sm->model.meshes[0] = mesh;
        }
        strcpy(sm->base.name, "Cube");
    }

    sm->model.materials[0].shader = shader;
    sm->color = WHITE; // All meshes default to white
    sm->source[0] = '\0'; // No source file for hardcoded
}

void StaticMeshInitFromFile(StaticMesh* sm, const char* filePath, Shader shader, Vector3 pos, Vector3 rot, Vector3 scl, Color col) {
    ObjectInit(&sm->base, pos, rot, scl, StaticMeshDraw, StaticMeshGetRayCollision);

    sm->model = LoadModel(filePath);
    sm->model.materials[0].shader = shader;
    sm->color = WHITE; // Imported meshes default to white
    strcpy(sm->source, filePath);

    // Set name to filename without path and extension
    const char* filename = strrchr(filePath, '/');
    if (filename == NULL) filename = strrchr(filePath, '\\');
    if (filename == NULL) filename = filePath;
    else filename++;
    strcpy(sm->base.name, filename);
    char* dot = strrchr(sm->base.name, '.');
    if (dot) *dot = '\0';
}