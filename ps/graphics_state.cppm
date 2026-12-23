// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.graphics_state;

import std;
import ps.geometry;
import ps.graphics;
import ps.object;
import ps.shape;

export namespace ps {

struct GState
{
    GState();
    float a;
    float b;
    float c;
    float d;
    float tx;
    float ty;
    bool currentPointDefined;
    Point currentPoint;
    float lineWidth;
    LineCap lineCap;
    LineJoin lineJoin;
    float miterLimit;
    Path currentPath;
};

class GraphicsState
{
public:
    GraphicsState(Context& context_);
    void SetCtm(Array* ctm_);
    Array* Ctm() const { return ctm.get(); }
    GState GetGState();
    void SetGState(GState&& gstate);
    inline bool HasCurrentPoint() const noexcept { return currentPointDefined; }
    void SetCurrentPointUndefined() { currentPointDefined = false; }
    void SetCurrentPoint(Point pt);
    Point CurrentPoint(Context* context, const std::string& opName);
    void SetCurrentPath(Path&& currentPath_);
    Path* CurrentPath() noexcept { return &currentPath; }
    void NewPath();
    inline LineCap CurrentLineCap() const noexcept { return lineCap; }
    inline LineJoin CurrentLineJoin() const noexcept { return lineJoin; }
    inline float CurrentLineWidth() const noexcept { return lineWidth; }
    inline void SetLineWidth(float width) noexcept { lineWidth = width; }
    inline float CurrentMiterLimit() const noexcept { return miterLimit; }
    inline void SetRgbColor(float red, float green, float blue) noexcept { color = Color(red, green, blue); }
    inline void SetGray(float gray) noexcept { color = Color(gray); }
    inline const Color& CurrentColor() const noexcept { return color; }
private:
    Context& context;
    std::unique_ptr<Array> ctm;
    bool currentPointDefined;
    Point currentPoint;
    float lineWidth;
    LineCap lineCap;
    LineJoin lineJoin;
    float miterLimit;
    Color color;
    Path currentPath;
};

class GraphicsStateStack
{
public:
    GraphicsStateStack();
    void Push(GState&& gstate);
    GState Pop(Context* context);
private:
    std::vector<GState> stack;
};

} // ps
