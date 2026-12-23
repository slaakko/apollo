// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.graphics;

import std;
import ps.geometry;

export namespace ps {

enum class LineCap : int
{
    butt = 0, round = 1, square = 2
};

enum class LineJoin : int
{
    miter = 0, round = 1, bevel = 2
};

class Line;
class Arc;
class Path;

class PathMaker
{
public:
    PathMaker();
    virtual ~PathMaker();
    virtual void BeginVisit(Path& path) {}
    virtual void EndVisit(Path& path) {}
    virtual void Visit(Line& line) {}
    virtual void Visit(Arc& arc) {}
};

class PathSegment
{
public:
    PathSegment(Point start_);
    virtual ~PathSegment();
    virtual void Accept(PathMaker& pathMaker) = 0;
    inline Point Start() const noexcept { return start; }
private:
    Point start;
};

class Line : public PathSegment
{
public:
    Line(Point start_, Point end_);
    void Accept(PathMaker& pathMaker) override;
    inline Point End() const noexcept { return end; }
private:
    Point end;
};

class Arc : public PathSegment
{
public:
    Arc(Point start_, Point center_, float radius_, float angle1_, float angle2_);
    void Accept(PathMaker& pathMaker) override;
    inline Point Center() const noexcept { return center; }
    inline float Radius() const noexcept { return radius; }
    inline float Angle1() const noexcept { return angle1; }
    inline float Angle2() const noexcept { return angle2; }
private:
    Point center;
    float radius;
    float angle1;
    float angle2;
};

class Path
{
public:
    Path();
    Path(const Path&) = delete;
    Path(Path&& that);
    Path& operator=(const Path&) = delete;
    Path& operator=(Path&& that);
    void MakePath(PathMaker& pathMaker);
    inline const std::vector<std::unique_ptr<Path>>& Subpaths() const noexcept { return subpaths; }
    inline const std::vector<std::unique_ptr<PathSegment>>& Segments() const noexcept { return segments; }
    inline bool IsEmpty() const noexcept { return segments.empty(); }
    inline bool IsClosed() const noexcept { return closed; }
    inline void SetClosed() noexcept { closed = true; }
    inline void ResetClosed() noexcept { closed = false; }
    void AddSubpath();
    void AddSegment(std::unique_ptr<PathSegment>&& segment);
private:
    std::vector<std::unique_ptr<Path>> subpaths;
    std::vector<std::unique_ptr<PathSegment>> segments;
    bool closed;
};

class Color
{
public:
    Color(float gray_);
    Color(float red_, float green_, float blue_);
    inline float Red() const noexcept { return red; }
    inline float Green() const noexcept { return green; }
    inline float Blue() const noexcept { return blue; }
private:
    float red;
    float green;
    float blue;
};

class Pen
{
public:
    Pen(LineCap lineCap_, LineJoin lineJoin_, float lineWidth_, float miterLimit_, const Color& color_);
    inline LineCap GetLineCap() const noexcept { return lineCap; }
    inline LineJoin GetLineJoin() const noexcept { return lineJoin; }
    inline float GetLineWidth() const noexcept { return lineWidth; }
    inline float GetMiterLimit() const noexcept { return miterLimit; }
    inline const Color& GetColor() const noexcept { return color; }
private:
    LineCap lineCap;
    LineJoin lineJoin;
    float lineWidth;
    float miterLimit;
    Color color;
};

class Brush
{
public:
    Brush(const Color& color_);
    inline const Color& GetColor() const noexcept { return color; }
private:
    Color color;
};

class GraphicsState;

class Graphics
{
public:
    Graphics();
    virtual ~Graphics();
    virtual Pen MakePen(GraphicsState* graphicsState) = 0;
    virtual Brush MakeBrush(GraphicsState* graphicsState) = 0;
    virtual void DrawPath(Path* path, Pen* pen) = 0;
    virtual void FillPath(Path* path, Brush* brush) = 0;
    virtual void SetClip(Path* path) = 0;
    virtual void ClipSave() = 0;
    virtual void ClipRestore() = 0;
};

} // ps
