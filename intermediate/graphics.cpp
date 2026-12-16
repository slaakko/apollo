// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module intermediate.graphics;

namespace intermediate {

class GraphicsPathMaker : public ps::PathMaker
{
public:
    GraphicsPathMaker();
    wing::GraphicsPath* GetGraphicsPath() { return graphicsPath.get(); }
    void BeginVisit(ps::Path& path) override;
    void EndVisit(ps::Path& path) override;
    void Visit(ps::Line& line) override;
private:
    std::vector<std::unique_ptr<wing::GraphicsPath>> graphicsPaths;
    std::unique_ptr<wing::GraphicsPath> graphicsPath;
};

GraphicsPathMaker::GraphicsPathMaker() : graphicsPaths(), graphicsPath()
{
}

void GraphicsPathMaker::BeginVisit(ps::Path& path)
{
    if (graphicsPath)
    {
        graphicsPaths.push_back(std::move(graphicsPath));
    }
    graphicsPath.reset(new wing::GraphicsPath());
}

void GraphicsPathMaker::EndVisit(ps::Path& path)
{
    if (!graphicsPaths.empty())
    {
        Gdiplus::Status status = graphicsPath->AddPath(graphicsPaths.back().get(), false);
        if (status != Gdiplus::Status::Ok)
        {
            throw wing::GdiPlusException(status);
        }
    }
}

void GraphicsPathMaker::Visit(ps::Line& line)
{
    ps::Point start = line.Start();
    ps::Point end = line.End();
    Gdiplus::Status status = graphicsPath->AddLine(start.x, start.y, end.x, end.y);
    if (status != Gdiplus::Status::Ok)
    {
        throw wing::GdiPlusException(status);
    }
}

Graphics::Graphics(wing::Graphics* gdiplusGraphics_) : ps::Graphics(), gdiplusGraphics(gdiplusGraphics_)
{
    gdiplusGraphics->SetPageUnit(Gdiplus::UnitPoint);
}

void Graphics::DrawPath(ps::Path* path)
{
    GraphicsPathMaker graphicsPathMaker;
    path->MakePath(graphicsPathMaker);
    wing::GraphicsPath* graphicsPath = graphicsPathMaker.GetGraphicsPath();
    if (graphicsPath)
    {
        Gdiplus::Pen pen(Gdiplus::Color::Black, 1.0f);
        Gdiplus::Status status = gdiplusGraphics->DrawPath(&pen, graphicsPath);
        if (status != Gdiplus::Status::Ok)
        {
            throw wing::GdiPlusException(status);
        }
    }
}

} // intermediate
