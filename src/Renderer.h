#ifndef RendererH
#define RendererH

#include "PolylineModel.h"

void InitializeRenderer();
void ResizeViewport(int width, int height);
void RenderFrame(const PolylineModel& model, bool showGrid, bool showPoints);

#endif