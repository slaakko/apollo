// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.graphics;

namespace ps {

PathMaker::PathMaker()
{
}

PathMaker::~PathMaker()
{
}

PathSegment::PathSegment(Point start_) : start(start_)
{
}

PathSegment::~PathSegment()
{
}

Line::Line(Point start_, Point end_) : PathSegment(start_), end(end_)
{
}

void Line::Accept(PathMaker& pathMaker)
{
    pathMaker.Visit(*this);
}

Arc::Arc(Point start_, Point center_, float radius_, float angle1_, float angle2_) : 
    PathSegment(start_), center(center_), radius(radius_), angle1(angle1_), angle2(angle2_)
{
}

void Arc::Accept(PathMaker& pathMaker)
{
    pathMaker.Visit(*this);
}

Path::Path() : closed(false)
{
}

Path::Path(Path&& that) : subpaths(std::move(that.subpaths)), segments(std::move(that.segments)), closed(false)
{
}

Path& Path::operator=(Path&& that)
{
    std::swap(subpaths, that.subpaths);
    std::swap(segments, that.segments);
    std::swap(closed, that.closed);
    return *this;
}

void Path::MakePath(PathMaker& pathMaker)
{
    pathMaker.BeginVisit(*this);
    for (const auto& subpath : subpaths)
    {
        subpath->MakePath(pathMaker);
    }
    for (const auto& segment : segments)
    {
        segment->Accept(pathMaker);
    }
    pathMaker.EndVisit(*this);
}

void Path::AddSubpath()
{
    subpaths.push_back(std::unique_ptr<Path>(new Path()));
    subpaths.back()->segments = std::move(segments);
    segments.clear();
}

void Path::AddSegment(std::unique_ptr<PathSegment>&& segment)
{
    segments.push_back(std::move(segment));
}

Color::Color(float gray_) : red(gray_), green(gray_), blue(gray_)
{
}

Color::Color(float red_, float green_, float blue_) : red(red_), green(green_), blue(blue_)
{
}

Pen::Pen(LineCap lineCap_, LineJoin lineJoin_, float lineWidth_, float miterLimit_, const Color& color_) : 
    lineCap(lineCap_), lineJoin(lineJoin_), lineWidth(lineWidth_), miterLimit(miterLimit_), color(color_)
{
}

Brush::Brush(const Color& color_) : color(color_)
{
}

Graphics::Graphics()
{
}

Graphics::~Graphics()
{
}

} // ps
