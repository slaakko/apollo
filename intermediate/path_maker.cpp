// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module intermediate.path_maker;

namespace intermediate {

PathMaker::PathMaker()
{
}

void PathMaker::BeginVisit(ps::Path& psPath)
{
    path.reset(new Path());
    path->AddGraphicsPath(std::unique_ptr<wing::GraphicsPath>(new wing::GraphicsPath(Gdiplus::FillModeWinding)));
}

void PathMaker::Visit(ps::Line& line)
{
    ps::Point start = line.Start();
    ps::Point end = line.End();
    wing::CheckGraphicsStatus(path->GetGraphicsPath()->AddLine(start.x, start.y, end.x, end.y));
}

void PathMaker::Visit(ps::Arc& arc)
{
    ps::Point center = arc.Center();
    ps::Point leftTop = ps::Point(center.x - arc.Radius(), center.y - arc.Radius());
    ps::Point rightBottom = ps::Point(center.x + arc.Radius(), center.y + arc.Radius());
    float angle1 = -arc.Angle1();
    float angle2 = -arc.Angle2();
    float sweepAngle = angle2 - angle1;
    wing::CheckGraphicsStatus(path->GetGraphicsPath()->AddArc(leftTop.x, leftTop.y, rightBottom.x - leftTop.x, rightBottom.y - leftTop.y, angle1, sweepAngle));
}

} // intermediate
