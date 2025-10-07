// src/main.c
#include "include/raylib.h"
#include "include/raymath.h"
#include "include/rlgl.h"
#define RAYGUI_IMPLEMENTATION
#include "include/raygui.h"
#include "camera.h"
#include "directional_light.h"
#include "static_mesh.h"
#include "editor.h"
#include "outliner.h"

#define MAX_MESHES 100

int main(void) {
    const int screenWidth = 1920;
    const int screenHeight = 1080;

    InitWindow(screenWidth, screenHeight, "GloryEngine");

    Shader shader = LoadShader("src/shaders/lighting.vs", "src/shaders/lighting.fs");

    shader.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(shader, "viewPos");
    shader.locs[SHADER_LOC_MATRIX_NORMAL] = GetShaderLocation(shader, "matNormal");
    shader.locs[SHADER_LOC_COLOR_DIFFUSE] = GetShaderLocation(shader, "colDiffuse");

    int ambientLoc = GetShaderLocation(shader, "ambient");
    float ambient[4] = { 0.1f, 0.1f, 0.1f, 1.0f };
    SetShaderValue(shader, ambientLoc, ambient, SHADER_UNIFORM_VEC4);

    StaticMesh meshes[MAX_MESHES];
    int numMeshes = 4;
    StaticMeshInit(&meshes[0], "cube", shader, (Vector3){ -2.0f, 0.5f, 0.0f }, (Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ 1.0f, 1.0f, 1.0f }, WHITE);
    StaticMeshInit(&meshes[1], "sphere", shader, (Vector3){ 0.0f, 0.5f, 0.0f }, (Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ 1.0f, 1.0f, 1.0f }, WHITE);
    StaticMeshInit(&meshes[2], "cone", shader, (Vector3){ 2.0f, 0.5f, 0.0f }, (Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ 1.0f, 1.0f, 1.0f }, WHITE);
    StaticMeshInit(&meshes[3], "floor", shader, (Vector3){ 0.0f, -0.5f, 0.0f }, (Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ 15.0f, 1.0f, 15.0f }, WHITE);

    Object* objects[MAX_MESHES];
    for (int i = 0; i < numMeshes; i++) {
        objects[i] = (Object*)&meshes[i];
    }

    FreeCamera fc;
    FreeCameraInit(&fc, (Vector3){ 4.0f, 2.0f, 4.0f }, (Vector3){ 0.0f, 1.0f, 0.0f }, 60.0f);

    DirectionalLight dl;
    DirectionalLightInit(&dl, (Vector3){ -0.2f, -1.0f, -0.3f }, WHITE, 0.8f, shader);

    int isFreeCameraMode = 0;
    bool showGrid = true;
    Object* selected = NULL;
    GizmoMode gizmoMode = GIZMO_NONE;
    bool showMeshMenu = false;
    bool showOutliner = false;

    OutlinerInit();

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        if (IsKeyPressed(KEY_G)) showGrid = !showGrid;

        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            if (!isFreeCameraMode) {
                isFreeCameraMode = 1;
                DisableCursor();
            }
        } else {
            if (isFreeCameraMode) {
                isFreeCameraMode = 0;
                EnableCursor();
            }
        }

        if (isFreeCameraMode) {
            FreeCameraUpdate(&fc, deltaTime);
        } else {
            bool gizmoHandled = EditorUpdateGizmo(selected, &fc.camera, &gizmoMode);
            if (!gizmoHandled) {
                UpdateSelection(objects, numMeshes, fc.camera, &selected);
            }
            OutlinerUpdate(objects, numMeshes, &selected);
        }

        float cameraPos[3] = { fc.camera.position.x, fc.camera.position.y, fc.camera.position.z };
        SetShaderValue(shader, shader.locs[SHADER_LOC_VECTOR_VIEW], cameraPos, SHADER_UNIFORM_VEC3);

        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode3D(fc.camera);

                if (showGrid) {
                    float gridSize = 1.0f;
                    float gridRadius = 50.0f;
                    float halfGrid = gridRadius / gridSize;
                    float camX = fc.camera.position.x;
                    float camZ = fc.camera.position.z;
                    int startX = (int)floorf(camX / gridSize - halfGrid);
                    int endX = (int)ceilf(camX / gridSize + halfGrid);
                    int startZ = (int)floorf(camZ / gridSize - halfGrid);
                    int endZ = (int)ceilf(camZ / gridSize + halfGrid);

                    rlSetLineWidth(1.0f);
                    for (int i = startX; i <= endX; i++) {
                        DrawLine3D((Vector3){ i * gridSize, 0.0f, startZ * gridSize }, (Vector3){ i * gridSize, 0.0f, endZ * gridSize }, DARKGRAY);
                    }
                    for (int i = startZ; i <= endZ; i++) {
                        DrawLine3D((Vector3){ startX * gridSize, 0.0f, i * gridSize }, (Vector3){ endX * gridSize, 0.0f, i * gridSize }, DARKGRAY);
                    }
                }

                for (int i = 0; i < numMeshes; i++) {
                    objects[i]->Draw(objects[i], selected);
                }

                EditorDrawGizmo(selected, fc.camera, gizmoMode);

            EndMode3D();

            DirectionalLightUpdate(shader, &dl);

            // Mesh menu
            Rectangle meshButtonRect = { 10.0f, 10.0f, 80.0f, 30.0f };
            if (GuiButton(meshButtonRect, "Mesh")) showMeshMenu = !showMeshMenu;

            if (showMeshMenu) {
                Rectangle importButtonRect = { 10.0f, 40.0f, 80.0f, 30.0f };
                if (GuiButton(importButtonRect, "Import")) {
                    showMeshMenu = false;
                    EditorImportMesh(&meshes[numMeshes], shader, &numMeshes, objects, meshes, MAX_MESHES);
                }
            }

            EditorDrawSunSliders(&dl);
            DrawTransformGUI(selected, &gizmoMode, showOutliner);
            OutlinerDraw(objects, numMeshes, selected, &showOutliner);

            DrawFPS(10, 50);

        EndDrawing();
    }

    for (int i = 0; i < numMeshes; i++) {
        UnloadModel(meshes[i].model);
    }
    UnloadShader(shader);

    CloseWindow();

    return 0;
}