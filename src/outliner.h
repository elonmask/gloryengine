// src/outliner.h
#ifndef OUTLINER_H
#define OUTLINER_H

#include "object.h"
#include "static_mesh.h"

void OutlinerInit(void);
void OutlinerUpdate(Object** objects, int numObjects, Object** selected);
void OutlinerDraw(Object** objects, int numObjects, Object* selected, bool* showOutliner);

#endif // OUTLINER_H