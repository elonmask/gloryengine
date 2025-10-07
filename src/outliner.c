#include "outliner.h"
#include "include/raylib.h"
#include "include/raygui.h"
#include <stdio.h>
#include <string.h>

#define MAX_OBJECTS 100
#define MAX_NAME_LENGTH 64

static char objectNames[MAX_OBJECTS][MAX_NAME_LENGTH];
static int nameCounts[MAX_OBJECTS];

void OutlinerInit(void) {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        objectNames[i][0] = '\0';
        nameCounts[i] = 0;
    }
}

void OutlinerUpdate(Object** objects, int numObjects, Object** selected) {
    // Reset name counts
    for (int i = 0; i < MAX_OBJECTS; i++) {
        nameCounts[i] = 0;
        objectNames[i][0] = '\0';
    }

    // Generate unique names with prefixes and indices
    for (int i = 0; i < numObjects; i++) {
        Object* obj = objects[i];
        char baseName[64];
        // Check if object is a StaticMesh
        if (obj->Draw == StaticMeshDraw) {
            snprintf(baseName, sizeof(baseName), "sm_%s", obj->name);
        } else {
            snprintf(baseName, sizeof(baseName), "obj_%s", obj->name);
        }

        // Count occurrences to handle duplicates
        int count = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(objectNames[j], baseName) == 0) {
                count++;
            }
        }

        if (count == 0) {
            snprintf(objectNames[i], MAX_NAME_LENGTH, "%s", baseName);
        } else {
            snprintf(objectNames[i], MAX_NAME_LENGTH, "%s_%d", baseName, count);
        }
        nameCounts[i] = count;
    }

    // Handle clicking on outliner items
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        Rectangle outlinerRect = { (float)GetScreenWidth() - 300.0f, 80.0f, 290.0f, 400.0f };
        if (CheckCollisionPointRec(mousePos, outlinerRect)) {
            for (int i = 0; i < numObjects; i++) {
                Rectangle itemRect = { (float)GetScreenWidth() - 290.0f, 100.0f + i * 30.0f, 280.0f, 25.0f };
                if (CheckCollisionPointRec(mousePos, itemRect)) {
                    *selected = objects[i];
                    break;
                }
            }
        }
    }
}

void OutlinerDraw(Object** objects, int numObjects, Object* selected, bool* showOutliner) {
    // Toggle button
    Rectangle toggleButtonRect = { (float)GetScreenWidth() - 80.0f, 10.0f, 70.0f, 30.0f };
    if (GuiButton(toggleButtonRect, "Outliner")) {
        *showOutliner = !*showOutliner;
    }

    if (*showOutliner) {
        Rectangle outlinerRect = { (float)GetScreenWidth() - 300.0f, 80.0f, 290.0f, 400.0f };
        GuiPanel(outlinerRect, "World Outliner");

        for (int i = 0; i < numObjects; i++) {
            Rectangle itemRect = { (float)GetScreenWidth() - 290.0f, 100.0f + i * 30.0f, 280.0f, 25.0f };
            if (objects[i] == selected) {
                GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, 0xFFFF00FF); // Highlight selected
            }
            GuiButton(itemRect, objectNames[i]);
            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, 0x868686FF); // Reset style
        }
    }
}