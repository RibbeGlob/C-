#include "Renderer.h"

#include <GL/freeglut.h>

#include <cmath>
#include <vector>

namespace
{
    constexpr double kPi = 3.14159265358979323846;

    int ViewportWidth = 700;
    int ViewportHeight = 500;
}

void DrawGrid()
{
    const int gridSize = 25;

    glLineWidth(1.0f);
    glColor3f(0.88f, 0.88f, 0.88f);

    glBegin(GL_LINES);

    for (int x = 0; x <= ViewportWidth; x += gridSize)
    {
        glVertex2d(x, 0);
        glVertex2d(x, ViewportHeight);
    }

    for (int y = 0; y <= ViewportHeight; y += gridSize)
    {
        glVertex2d(0, y);
        glVertex2d(ViewportWidth, y);
    }

    glEnd();
}

void DrawArc(const ArcSegment& arc)
{
    double start = arc.startAngle;
    double end = arc.endAngle;

    if (arc.clockwise)
    {
        if (end > start)
            end -= 2.0 * kPi;
    }
    else
    {
        if (end < start)
            end += 2.0 * kPi;
    }

    double angleSpan = std::abs(end - start);

    int steps = static_cast<int>(arc.radius * angleSpan / 4.0);

    if (steps < 32)
        steps = 32;

    if (steps > 256)
        steps = 256;

    glBegin(GL_LINE_STRIP);

    for (int i = 0; i <= steps; ++i)
    {
        double t = static_cast<double>(i) / static_cast<double>(steps);
        double angle = start + (end - start) * t;

        double x = arc.center.x + std::cos(angle) * arc.radius;
        double y = arc.center.y + std::sin(angle) * arc.radius;

        glVertex2d(x, y);
    }

    glEnd();
}

void DrawArcMiddlePoint(const ArcSegment& arc)
{
    double start = arc.startAngle;
    double end = arc.endAngle;

    if (arc.clockwise)
    {
        if (end > start)
            end -= 2.0 * kPi;
    }
    else
    {
        if (end < start)
            end += 2.0 * kPi;
    }

    double middleAngle = (start + end) / 2.0;

    double x = arc.center.x + std::cos(middleAngle) * arc.radius;
    double y = arc.center.y + std::sin(middleAngle) * arc.radius;

    glPointSize(7.0f);

	glColor3f(1.0f, 0.0f, 0.0f);

    glBegin(GL_POINTS);
    glVertex2d(x, y);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
}

void DrawClickPoints(const PolylineModel& model)
{
    const std::vector<Vec2>& points = model.GetPoints();

    glPointSize(7.0f);
    glColor3f(0.0f, 0.0f, 0.0f);

    glBegin(GL_POINTS);

    for (size_t i = 0; i < points.size(); ++i)
    {
        glVertex2d(points[i].x, points[i].y);
    }

    glEnd();
}

void DrawSegment(const Segment& segment, bool showPoints)
{
    if (segment.type == SegmentType::Line)
    {
        glBegin(GL_LINES);
        glVertex2d(segment.line.p0.x, segment.line.p0.y);
        glVertex2d(segment.line.p1.x, segment.line.p1.y);
        glEnd();
    }
    else if (segment.type == SegmentType::Arc)
    {
        DrawArc(segment.arc);

        if (showPoints)
        {
            DrawArcMiddlePoint(segment.arc);
        }
    }
}

void DrawPreview(const PolylineModel& model)
{
    if (!model.HasPreview())
        return;

    if (!model.HasAnyPoint())
        return;

    if (model.IsFinished())
        return;

    Vec2 lastPoint = model.GetLastPoint();
    Vec2 previewPoint = model.GetPreviewPoint();

    glLineWidth(1.0f);
    glColor3f(0.0f, 0.2f, 1.0f);

    if (model.GetMode() == DrawMode::Line)
    {
        glBegin(GL_LINES);
        glVertex2d(lastPoint.x, lastPoint.y);
        glVertex2d(previewPoint.x, previewPoint.y);
        glEnd();
    }
    else if (model.GetMode() == DrawMode::Arc)
    {
        ArcSegment previewArc;

        if (BuildTangentArc(
                lastPoint,
                previewPoint,
                model.GetLastTangent(),
                previewArc))
        {
            DrawArc(previewArc);
        }
        else
        {
            glBegin(GL_LINES);
            glVertex2d(lastPoint.x, lastPoint.y);
            glVertex2d(previewPoint.x, previewPoint.y);
            glEnd();
        }
    }

    glColor3f(0.0f, 0.0f, 0.0f);
}

void InitializeRenderer()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);


    glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    glEnable(GL_POINT_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
}

void ResizeViewport(int width, int height)
{
    if (height <= 0)
        height = 1;

    ViewportWidth = width;
    ViewportHeight = height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(0.0, width, height, 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void RenderFrame(const PolylineModel& model, bool showGrid, bool showPoints)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (showGrid)
    {
        DrawGrid();
    }

    const std::vector<Segment>& segments = model.GetSegments();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);

    for (size_t i = 0; i < segments.size(); ++i)
    {
        DrawSegment(segments[i], showPoints);
    }

    if (showPoints)
    {
        DrawClickPoints(model);
    }

    DrawPreview(model);

    glutSwapBuffers();
}