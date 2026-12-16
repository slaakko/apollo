// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.graphics_state;

import std;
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
    void SetCurrentPath(Path&& currentPath_);
    void SetCurrentPoint(Point pt);
    Point CurrentPoint(Context* context, const std::string& opName);
    void SetCurrentPointUndefined() { currentPointDefined = false; }
    Path* CurrentPath() noexcept { return &currentPath; }
    void NewPath();
private:
    Context& context;
    std::unique_ptr<Array> ctm;
    bool currentPointDefined;
    Point currentPoint;
    Point prevMoveToPoint;
    float lineWidth;
    LineCap lineCap;
    LineJoin lineJoin;
    float miterLimit;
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
