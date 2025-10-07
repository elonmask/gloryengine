// src/editor.c
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "editor.h"
#include "include/raylib.h"
#include "include/raymath.h"
#include "include/raygui.h"
#include "include/rlgl.h"
#include "include/tinyfiledialogs.h"

static char locX[32] = "\0";
static char locY[32] = "\0";
static char locZ[32] = "\0";
static char rotX[32] = "\0";
static char rotY[32] = "\0";
static char rotZ[32] = "\0";
static char scaleX[32] = "\0";
static char scaleY[32] = "\0";
static char scaleZ[32] = "\0";
static bool editLocX = false;
static bool editLocY = false;
static bool editLocZ = false;
static bool editRotX = false;
static bool editRotY = false;
static bool editRotZ = false;
static bool editScaleX = false;
static bool editScaleY = false;
static bool editScaleZ = false;

static int dragAxis = -1;
static Vector3 dragStartPos;
static Vector2 dragStartMouse;
static Quaternion dragStartRot;

static bool IsRayCircleHit(Ray ray, Vector3 center, float radius, Vector3 normal, float thickness) {
    float den = Vector3DotProduct(ray.direction, normal);
    if (fabs(den) < 0.0001f) return false;

    Vector3 toCenter = Vector3Subtract(center, ray.position);
    float t = Vector3DotProduct(toCenter, normal) / den;
    if (t < 0) return false;

    Vector3 hitPoint = Vector3Add(ray.position, Vector3Scale(ray.direction, t));
    float dist = Vector3Distance(hitPoint, center);
    return (dist >= radius - thickness && dist <= radius + thickness);
}

static void validate_float_string(char *str) {
    char temp[32] = {0};
    int j = 0;
    bool hasDot = false;
    bool hasMinus = false;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            temp[j++] = str[i];
        } else if (str[i] == '.' && !hasDot) {
            temp[j++] = str[i];
            hasDot = true;
        } else if (str[i] == '-' && j == 0 && !hasMinus) {
            temp[j++] = str[i];
            hasMinus = true;
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

void UpdateSelection(Object** objects, int numObjects, Camera3D camera, Object** selected) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        Rectangle panelRect = { (float)GetScreenWidth() - 600.0f, 40.0f, 290.0f, 200.0f }; // Adjusted for outliner
        Rectangle outlinerRect = { (float)GetScreenWidth() - 300.0f, 80.0f, 290.0f, 400.0f };
        bool clickOnPanel = CheckCollisionPointRec(mousePos, panelRect);
        bool clickOnOutliner = CheckCollisionPointRec(mousePos, outlinerRect);
        if (!clickOnPanel && !clickOnOutliner) {
            Ray ray = GetMouseRay(mousePos, camera);
            *selected = NULL;
            float minDist = FLT_MAX;
            for (int i = 0; i < numObjects; i++) {
                Object* obj = objects[i];
                if (obj->GetRayCollision) {
                    RayCollision hit = obj->GetRayCollision(obj, ray);
                    if (hit.hit && hit.distance < minDist) {
                        minDist = hit.distance;
                        *selected = obj;
                    }
                }
            }
        }
        if (*selected) {
            sprintf(locX, "%.2f", (*selected)->position.x);
            sprintf(locY, "%.2f", (*selected)->position.y);
            sprintf(locZ, "%.2f", (*selected)->position.z);
            sprintf(rotX, "%.2f", (*selected)->rotation.x);
            sprintf(rotY, "%.2f", (*selected)->rotation.y);
            sprintf(rotZ, "%.2f", (*selected)->rotation.z);
            sprintf(scaleX, "%.2f", (*selected)->scale.x);
            sprintf(scaleY, "%.2f", (*selected)->scale.y);
            sprintf(scaleZ, "%.2f", (*selected)->scale.z);
        }
    }
}

void DrawTransformGUI(Object* obj, GizmoMode* mode, bool showOutliner) {
    if (obj) {
        float panelX = showOutliner ? (float)GetScreenWidth() - 600.0f : (float)GetScreenWidth() - 300.0f;
        Rectangle panelRect = { panelX, 40.0f, 290.0f, 200.0f };
        GuiPanel(panelRect, "Selected Object");

        GuiLabel((Rectangle){ panelX + 10.0f, 60.0f, 100.0f, 20.0f }, "Name:");
        GuiLabel((Rectangle){ panelX + 100.0f, 60.0f, 200.0f, 20.0f }, obj->name);

        GuiLabel((Rectangle){ panelX + 10.0f, 90.0f, 100.0f, 20.0f }, "Location:");
        GuiLabel((Rectangle){ panelX + 80.0f, 90.0f, 20.0f, 20.0f }, "X:");
        if (GuiTextBox((Rectangle){ panelX + 100.0f, 90.0f, 60.0f, 20.0f }, locX, 32, editLocX)) {
            if (editLocX) {
                obj->position.x = strtof(locX, NULL);
            }
            editLocX = !editLocX;
        } else if (editLocX) {
            validate_float_string(locX);
        }
        GuiLabel((Rectangle){ panelX + 150.0f, 90.0f, 20.0f, 20.0f }, "Y:");
        if (GuiTextBox((Rectangle){ panelX + 170.0f, 90.0f, 60.0f, 20.0f }, locY, 32, editLocY)) {
            if (editLocY) {
                obj->position.y = strtof(locY, NULL);
            }
            editLocY = !editLocY;
        } else if (editLocY) {
            validate_float_string(locY);
        }
        GuiLabel((Rectangle){ panelX + 220.0f, 90.0f, 20.0f, 20.0f }, "Z:");
        if (GuiTextBox((Rectangle){ panelX + 240.0f, 90.0f, 60.0f, 20.0f }, locZ, 32, editLocZ)) {
            if (editLocZ) {
                obj->position.z = strtof(locZ, NULL);
            }
            editLocZ = !editLocZ;
        } else if (editLocZ) {
            validate_float_string(locZ);
        }

        GuiLabel((Rectangle){ panelX + 10.0f, 120.0f, 100.0f, 20.0f }, "Rotation:");
        GuiLabel((Rectangle){ panelX + 80.0f, 120.0f, 20.0f, 20.0f }, "X:");
        if (GuiTextBox((Rectangle){ panelX + 100.0f, 120.0f, 60.0f, 20.0f }, rotX, 32, editRotX)) {
            if (editRotX) {
                obj->rotation.x = strtof(rotX, NULL);
            }
            editRotX = !editRotX;
        } else if (editRotX) {
            validate_float_string(rotX);
        }
        GuiLabel((Rectangle){ panelX + 150.0f, 120.0f, 20.0f, 20.0f }, "Y:");
        if (GuiTextBox((Rectangle){ panelX + 170.0f, 120.0f, 60.0f, 20.0f }, rotY, 32, editRotY)) {
            if (editRotY) {
                obj->rotation.y = strtof(rotY, NULL);
            }
            editRotY = !editRotY;
        } else if (editRotY) {
            validate_float_string(rotY);
        }
        GuiLabel((Rectangle){ panelX + 220.0f, 120.0f, 20.0f, 20.0f }, "Z:");
        if (GuiTextBox((Rectangle){ panelX + 240.0f, 120.0f, 60.0f, 20.0f }, rotZ, 32, editRotZ)) {
            if (editRotZ) {
                obj->rotation.z = strtof(rotZ, NULL);
            }
            editRotZ = !editRotZ;
        } else if (editRotZ) {
            validate_float_string(rotZ);
        }

        GuiLabel((Rectangle){ panelX + 10.0f, 150.0f, 100.0f, 20.0f }, "Scale:");
        GuiLabel((Rectangle){ panelX + 80.0f, 150.0f, 20.0f, 20.0f }, "X:");
        if (GuiTextBox((Rectangle){ panelX + 100.0f, 150.0f, 60.0f, 20.0f }, scaleX, 32, editScaleX)) {
            if (editScaleX) {
                obj->scale.x = strtof(scaleX, NULL);
            }
            editScaleX = !editScaleX;
        } else if (editScaleX) {
            validate_float_string(scaleX);
        }
        GuiLabel((Rectangle){ panelX + 150.0f, 150.0f, 20.0f, 20.0f }, "Y:");
        if (GuiTextBox((Rectangle){ panelX + 170.0f, 150.0f, 60.0f, 20.0f }, scaleY, 32, editScaleY)) {
            if (editScaleY) {
                obj->scale.y = strtof(scaleY, NULL);
            }
            editScaleY = !editScaleY;
        } else if (editScaleY) {
            validate_float_string(scaleY);
        }
        GuiLabel((Rectangle){ panelX + 220.0f, 150.0f, 20.0f, 20.0f }, "Z:");
        if (GuiTextBox((Rectangle){ panelX + 240.0f, 150.0f, 60.0f, 20.0f }, scaleZ, 32, editScaleZ)) {
            if (editScaleZ) {
                obj->scale.z = strtof(scaleZ, NULL);
            }
            editScaleZ = !editScaleZ;
        } else if (editScaleZ) {
            validate_float_string(scaleZ);
        }

        GuiLabel((Rectangle){ panelX + 10.0f, 180.0f, 100.0f, 20.0f }, "Gizmo:");
        int gizmoActive = (*mode == GIZMO_TRANSLATE) ? 0 : ((*mode == GIZMO_ROTATE) ? 1 : -1);
        GuiToggleGroup((Rectangle){ panelX + 100.0f, 180.0f, 140.0f, 20.0f }, "Translate;Rotate", &gizmoActive);
        if (gizmoActive == 0) *mode = GIZMO_TRANSLATE;
        else if (gizmoActive == 1) *mode = GIZMO_ROTATE;
        else *mode = GIZMO_NONE;
    }
}

void EditorImportMesh(StaticMesh* sm, Shader shader, int* numMeshes, Object** objects, StaticMesh* meshes, int maxMeshes) {
    const char* filePath = tinyfd_openFileDialog("Select .obj File", "", 1, (const char*[]){"*.obj"}, "OBJ files", 0);
    if (filePath && *numMeshes < maxMeshes) {
        StaticMeshInitFromFile(&meshes[*numMeshes], filePath, shader, (Vector3){ 0.0f, 0.5f, 0.0f }, (Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ 1.0f, 1.0f, 1.0f }, RED);
        objects[*numMeshes] = (Object*)&meshes[*numMeshes];
        (*numMeshes)++;
    }
}

void EditorDrawSunSliders(DirectionalLight* dl) {
    float tempYaw = dl->yaw;
    float tempPitch = dl->pitch;

    Rectangle yawRect = { 120.0f, (float)GetScreenHeight() - 60.0f, 300.0f, 20.0f };
    GuiLabel((Rectangle){ 10.0f, (float)GetScreenHeight() - 60.0f, 100.0f, 20.0f }, "Sun Yaw");
    GuiSlider(yawRect, NULL, TextFormat("%.0f", tempYaw), &tempYaw, 0.0f, 360.0f);

    Rectangle pitchRect = { 120.0f, (float)GetScreenHeight() - 30.0f, 300.0f, 20.0f };
    GuiLabel((Rectangle){ 10.0f, (float)GetScreenHeight() - 30.0f, 100.0f, 20.0f }, "Sun Pitch");
    GuiSlider(pitchRect, NULL, TextFormat("%.0f", tempPitch), &tempPitch, 0.0f, 360.0f);

    DirectionalLightSetYawPitch(dl, tempYaw, tempPitch);
}

bool EditorUpdateGizmo(Object* selected, Camera3D* camera, GizmoMode* mode) {
    if (selected == NULL) {
        *mode = GIZMO_NONE;
        return false;
    }

    Vector2 mousePos = GetMousePosition();
    Ray ray = GetMouseRay(mousePos, *camera);

    bool handled = false;

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        dragAxis = -1;

        // Translation gizmo handles (arrows)
        if (*mode == GIZMO_TRANSLATE) {
            Vector3 axes[3] = {
                (Vector3){ 1.0f, 0.0f, 0.0f },
                (Vector3){ 0.0f, 1.0f, 0.0f },
                (Vector3){ 0.0f, 0.0f, 1.0f }
            };

            for (int i = 0; i < 3; i++) {
                Vector3 arrowStart = selected->position;
                Vector3 arrowEnd = Vector3Add(arrowStart, Vector3Scale(axes[i], 2.0f));
                BoundingBox arrowBox = {
                    (Vector3){ fmin(arrowStart.x, arrowEnd.x) - 0.2f, fmin(arrowStart.y, arrowEnd.y) - 0.2f, fmin(arrowStart.z, arrowEnd.z) - 0.2f },
                    (Vector3){ fmax(arrowStart.x, arrowEnd.x) + 0.2f, fmax(arrowStart.y, arrowEnd.y) + 0.2f, fmax(arrowStart.z, arrowEnd.z) + 0.2f }
                };
                RayCollision hit = GetRayCollisionBox(ray, arrowBox);
                if (hit.hit) {
                    dragAxis = i;
                    dragStartPos = selected->position;
                    dragStartMouse = mousePos;
                    handled = true;
                    break;
                }
            }
        }

        // Rotation gizmo handles (rings)
        if (*mode == GIZMO_ROTATE) {
            Vector3 normals[3] = {
                (Vector3){ 1.0f, 0.0f, 0.0f }, // X-axis rotation (YZ plane)
                (Vector3){ 0.0f, 1.0f, 0.0f }, // Y-axis rotation (XZ plane)
                (Vector3){ 0.0f, 0.0f, 1.0f }  // Z-axis rotation (XY plane)
            };

            float closestDist = FLT_MAX;
            int closestAxis = -1;

            for (int i = 0; i < 3; i++) {
                if (IsRayCircleHit(ray, selected->position, 1.5f, normals[i], 0.3f)) {
                    Vector3 hitPoint = Vector3Add(ray.position, Vector3Scale(ray.direction, Vector3DotProduct(Vector3Subtract(selected->position, ray.position), normals[i]) / Vector3DotProduct(ray.direction, normals[i])));
                    float dist = Vector3Distance(hitPoint, selected->position);
                    if (dist < closestDist) {
                        closestDist = dist;
                        closestAxis = i;
                    }
                }
            }

            if (closestAxis != -1) {
                dragAxis = closestAxis;
                dragStartRot = QuaternionFromEuler(selected->rotation.x * DEG2RAD, selected->rotation.y * DEG2RAD, selected->rotation.z * DEG2RAD);
                dragStartMouse = mousePos;
                handled = true;
            }
        }
    }

    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && dragAxis != -1) {
        Vector2 mouseDelta = Vector2Subtract(mousePos, dragStartMouse);

        if (*mode == GIZMO_TRANSLATE) {
            float sensitivity = 0.01f;
            Vector3 delta = Vector3Zero();
            if (dragAxis == 0) delta.x = mouseDelta.x * sensitivity;
            if (dragAxis == 1) delta.y = -mouseDelta.y * sensitivity;
            if (dragAxis == 2) delta.z = mouseDelta.x * sensitivity;
            selected->position = Vector3Add(dragStartPos, delta);
            sprintf(locX, "%.2f", selected->position.x);
            sprintf(locY, "%.2f", selected->position.y);
            sprintf(locZ, "%.2f", selected->position.z);
            handled = true;
        }

        if (*mode == GIZMO_ROTATE) {
            float sensitivity = 0.5f;
            float angle = (dragAxis == 1) ? -mouseDelta.y * sensitivity : mouseDelta.x * sensitivity;
            Vector3 axis = (Vector3){ (dragAxis == 0) ? 1.0f : 0.0f, (dragAxis == 1) ? 1.0f : 0.0f, (dragAxis == 2) ? 1.0f : 0.0f };
            Quaternion deltaRot = QuaternionFromAxisAngle(axis, angle * DEG2RAD);
            Quaternion newRot = QuaternionMultiply(dragStartRot, deltaRot); // World space
            Vector3 euler = QuaternionToEuler(newRot);
            selected->rotation = (Vector3){
                fmodf(euler.x * RAD2DEG, 360.0f),
                fmodf(euler.y * RAD2DEG, 360.0f),
                fmodf(euler.z * RAD2DEG, 360.0f)
            };
            sprintf(rotX, "%.2f", selected->rotation.x);
            sprintf(rotY, "%.2f", selected->rotation.y);
            sprintf(rotZ, "%.2f", selected->rotation.z);
            handled = true;
        }
    }

    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        dragAxis = -1;
    }

    return handled;
}

void EditorDrawGizmo(Object* selected, Camera3D camera, GizmoMode mode) {
    if (selected == NULL || mode == GIZMO_NONE) return;

    Vector3 pos = selected->position;

    if (mode == GIZMO_TRANSLATE) {
        rlPushMatrix();
        rlSetLineWidth(5.0f);
        DrawLine3D(pos, Vector3Add(pos, (Vector3){ 2.0f, 0.0f, 0.0f }), RED);
        DrawLine3D(pos, Vector3Add(pos, (Vector3){ 0.0f, 2.0f, 0.0f }), GREEN);
        DrawLine3D(pos, Vector3Add(pos, (Vector3){ 0.0f, 0.0f, 2.0f }), BLUE);
        DrawSphere(Vector3Add(pos, (Vector3){ 2.0f, 0.0f, 0.0f }), 0.05f, RED);
        DrawSphere(Vector3Add(pos, (Vector3){ 0.0f, 2.0f, 0.0f }), 0.05f, GREEN);
        DrawSphere(Vector3Add(pos, (Vector3){ 0.0f, 0.0f, 2.0f }), 0.05f, BLUE);
        rlPopMatrix();
    }

    if (mode == GIZMO_ROTATE) {
        rlPushMatrix();
        rlSetLineWidth(8.0f);
        DrawCircle3D(pos, 1.5f, (Vector3){1,0,0}, 90.0f, RED);   // Around X
        DrawCircle3D(pos, 1.5f, (Vector3){0,1,0}, 90.0f, GREEN); // Around Y
        DrawCircle3D(pos, 1.5f, (Vector3){0,0,1}, 0.0f, BLUE);  // Around Z
        rlPopMatrix();
    }

    rlSetLineWidth(1.0f);
}