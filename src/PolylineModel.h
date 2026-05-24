#ifndef PolylineModelH
#define PolylineModelH

#include "Geometry.h"

#include <vector>

enum class DrawMode
{
    Line,
    Arc
};

enum class SegmentType
{
    Line,
    Arc
};

struct Segment
{
    SegmentType type;

    LineSegment line;
    ArcSegment arc;
};

class PolylineModel
{
private:
    struct State
    {
        std::vector<Vec2> points;
        std::vector<Segment> segments;
        DrawMode currentMode;
        bool polylineFinished;
    };

    std::vector<Vec2> Points;
    std::vector<Segment> Segments;

    std::vector<State> UndoStack;
    std::vector<State> RedoStack;

    DrawMode CurrentMode;

    bool HasPreviewPoint;
    Vec2 PreviewPoint;

    bool PolylineFinished;

    void SaveUndoState();
    State MakeState() const;
    void RestoreState(const State& state);

    void AddLineTo(const Vec2& p);
    void AddArcTo(const Vec2& p);

public:
    PolylineModel();

    void SetMode(DrawMode mode);
    DrawMode GetMode() const;

    void AddPoint(const Vec2& p);
    bool SetPreview(const Vec2& p);

    void Undo();
    void Redo();
    void Clear();

    void Finish();
    void ContinueDrawing();

    bool CanUndo() const;
    bool CanRedo() const;

    bool IsFinished() const;
    bool HasPreview() const;
    bool HasAnyPoint() const;

    Vec2 GetPreviewPoint() const;
    Vec2 GetLastPoint() const;
    Vec2 GetLastTangent() const;

    const std::vector<Vec2>& GetPoints() const;
    const std::vector<Segment>& GetSegments() const;

    int GetPointCount() const;
};

#endif