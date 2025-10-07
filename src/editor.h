// src/editor.h
#ifndef EDITOR_H
#define EDITOR_H

#include "object.h"
#include "static_mesh.h"
#include "directional_light.h"

typedef enum {
    GIZMO_NONE,
    GIZMO_TRANSLATE,
    GIZMO_ROTATE
} GizmoMode;

void UpdateSelection(Object** objects, int numObjects, Camera3D camera, Object** selected);
void DrawTransformGUI(Object* obj, GizmoMode* mode, bool showOutliner);
void EditorImportMesh(StaticMesh* sm, Shader shader, int* numMeshes, Object** objects, StaticMesh* meshes, int maxMeshes);
void EditorDrawSunSliders(DirectionalLight* dl);
bool EditorUpdateGizmo(Object* selected, Camera3D* camera, GizmoMode* mode);
void EditorDrawGizmo(Object* selected, Camera3D camera, GizmoMode mode);

#endif // EDITOR_H