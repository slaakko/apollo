// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.graphics;

import std;

export namespace ps {

struct Point
{
    inline Point() noexcept : x(), y() {}
    inline Point(float x_, float y_) noexcept : x(x_), y(y_) {}
    float x;
    float y;
};

enum class LineCap : int
{
    butt = 0, round = 1, square = 2
};

enum class LineJoin : int
{
    miter = 0, round = 1, bevel = 2
};

class Line;
class Path;

class PathMaker
{
public:
    PathMaker();
    virtual ~PathMaker();
    virtual void BeginVisit(Path& path) {}
    virtual void EndVisit(Path& path) {}
    virtual void Visit(Line& line) {}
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

class Graphics
{
public:
    Graphics();
    virtual ~Graphics();
    virtual void DrawPath(Path* path) = 0;
};

} // ps
