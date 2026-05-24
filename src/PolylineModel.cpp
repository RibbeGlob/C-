#include "PolylineModel.h"

PolylineModel::PolylineModel()
    : CurrentMode(DrawMode::Line),
      HasPreviewPoint(false),
      PolylineFinished(false)
{
}

PolylineModel::State PolylineModel::MakeState() const
{
    State state;
    state.points = Points;
    state.segments = Segments;
    state.currentMode = CurrentMode;
    state.polylineFinished = PolylineFinished;
    return state;
}

void PolylineModel::RestoreState(const State& state)
{
    Points = state.points;
    Segments = state.segments;
    CurrentMode = state.currentMode;
    PolylineFinished = state.polylineFinished;
    HasPreviewPoint = false;
}

void PolylineModel::SaveUndoState()
{
    UndoStack.push_back(MakeState());
    RedoStack.clear();
}

void PolylineModel::SetMode(DrawMode mode)
{
    if (CurrentMode == mode)
        return;

    CurrentMode = mode;
    HasPreviewPoint = false;
}

DrawMode PolylineModel::GetMode() const
{
    return CurrentMode;
}

void PolylineModel::AddPoint(const Vec2& p)
{
    if (PolylineFinished)
        return;

    if (!Points.empty())
    {
        if (Distance(Points.back(), p) < 5.0)
            return;
    }

    SaveUndoState();

    if (CurrentMode == DrawMode::Line)
    {
        AddLineTo(p);
    }
    else if (CurrentMode == DrawMode::Arc)
    {
        AddArcTo(p);
    }

    HasPreviewPoint = false;
}

bool PolylineModel::SetPreview(const Vec2& p)
{
    if (Points.empty())
        return false;

    if (PolylineFinished)
        return false;

    if (HasPreviewPoint)
    {
        if (Distance(PreviewPoint, p) < 3.0)
            return false;
    }

    PreviewPoint = p;
    HasPreviewPoint = true;

    return true;
}

void PolylineModel::AddLineTo(const Vec2& p)
{
    if (Points.empty())
    {
        Points.push_back(p);
        return;
    }

    Segment s;
    s.type = SegmentType::Line;
    s.line.p0 = Points.back();
    s.line.p1 = p;

    Segments.push_back(s);
    Points.push_back(p);
}

void PolylineModel::AddArcTo(const Vec2& p)
{
    if (Points.empty())
    {
        Points.push_back(p);
        return;
    }

    Segment s;
    s.type = SegmentType::Arc;

    bool ok = BuildTangentArc(
        Points.back(),
        p,
        GetLastTangent(),
        s.arc
    );

    if (ok)
    {
        Segments.push_back(s);
        Points.push_back(p);
    }
    else
    {
        AddLineTo(p);
    }
}

void PolylineModel::Undo()
{
    if (UndoStack.empty())
        return;

    RedoStack.push_back(MakeState());

    State previous = UndoStack.back();
    UndoStack.pop_back();

    RestoreState(previous);
}

void PolylineModel::Redo()
{
    if (RedoStack.empty())
        return;

    UndoStack.push_back(MakeState());

    State next = RedoStack.back();
    RedoStack.pop_back();

    RestoreState(next);
}

void PolylineModel::Clear()
{
    if (Points.empty() && Segments.empty())
        return;

    SaveUndoState();

    Points.clear();
    Segments.clear();

    HasPreviewPoint = false;
    PolylineFinished = false;
}

void PolylineModel::Finish()
{
    if (PolylineFinished)
        return;

    if (Points.empty())
        return;

    SaveUndoState();

    PolylineFinished = true;
    HasPreviewPoint = false;
}

void PolylineModel::ContinueDrawing()
{
    if (!PolylineFinished)
        return;

    SaveUndoState();

    PolylineFinished = false;
    HasPreviewPoint = false;
}

bool PolylineModel::CanUndo() const
{
    return !UndoStack.empty();
}

bool PolylineModel::CanRedo() const
{
    return !RedoStack.empty();
}

bool PolylineModel::IsFinished() const
{
    return PolylineFinished;
}

bool PolylineModel::HasPreview() const
{
    return HasPreviewPoint;
}

bool PolylineModel::HasAnyPoint() const
{
    return !Points.empty();
}

Vec2 PolylineModel::GetPreviewPoint() const
{
    return PreviewPoint;
}

Vec2 PolylineModel::GetLastPoint() const
{
    return Points.back();
}

Vec2 PolylineModel::GetLastTangent() const
{
    Vec2 tangent;
    tangent.x = 1.0;
    tangent.y = 0.0;

    if (Segments.empty())
        return tangent;

    const Segment& last = Segments.back();

    if (last.type == SegmentType::Line)
    {
        return Normalize(last.line.p1 - last.line.p0);
    }

    if (last.type == SegmentType::Arc)
    {
        Vec2 radiusEnd = Normalize(last.arc.p1 - last.arc.center);

        if (last.arc.clockwise)
            return PerpendicularRight(radiusEnd);

        return PerpendicularLeft(radiusEnd);
    }

    return tangent;
}

const std::vector<Vec2>& PolylineModel::GetPoints() const
{
    return Points;
}

const std::vector<Segment>& PolylineModel::GetSegments() const
{
    return Segments;
}

int PolylineModel::GetPointCount() const
{
    return static_cast<int>(Points.size());
}