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

Graphics::Graphics()
{
}

Graphics::~Graphics()
{
}

} // ps
