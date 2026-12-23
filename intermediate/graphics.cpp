// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <Windows.h>
#include <Gdiplus.h>

module intermediate.graphics;

import intermediate.path;
import intermediate.path_maker;

namespace intermediate {

Graphics::Graphics(wing::Graphics* gdiplusGraphics_, GraphicTools* tools_) : ps::Graphics(), gdiplusGraphics(gdiplusGraphics_), tools(tools_), currentPage(nullptr)
{
    gdiplusGraphics->SetPageUnit(Gdiplus::UnitPoint);
}

ps::Pen Graphics::MakePen(ps::GraphicsState* graphicsState)
{
    ps::Pen pen(graphicsState->CurrentLineCap(), graphicsState->CurrentLineJoin(), graphicsState->CurrentLineWidth(), graphicsState->CurrentMiterLimit(), 
        graphicsState->CurrentColor());
    return pen;
}

ps::Brush Graphics::MakeBrush(ps::GraphicsState* graphicsState)
{
    ps::Brush brush(graphicsState->CurrentColor());
    return brush;
}

void Graphics::DrawPath(ps::Path* psPath, ps::Pen* psPen)
{
    PathMaker pathMaker;
    psPath->MakePath(pathMaker);
    std::unique_ptr<Path> path = pathMaker.GetPath();
    wing::Pen* pen = tools->PsPen2WingPen(psPen);
    path->SetPen(pen);
    if (currentPage)
    {
        currentPage->AddShape(std::move(path));
    }
}

void Graphics::FillPath(ps::Path* psPath, ps::Brush* psBrush)
{
    PathMaker pathMaker;
    psPath->MakePath(pathMaker);
    std::unique_ptr<Path> path = pathMaker.GetPath();
    wing::Brush* brush = tools->PsBrush2WingBrush(psBrush);
    path->SetBrush(brush);
    path->Fill();
    if (currentPage)
    {
        currentPage->AddShape(std::move(path));
    }
}

void Graphics::SetClip(ps::Path* psPath)
{
    PathMaker pathMaker;
    psPath->MakePath(pathMaker);
    std::unique_ptr<Path> path = pathMaker.GetPath();
    std::unique_ptr<wing::Region> region(new wing::Region(path->GetGraphicsPath()));
    ClipRegion clipRegion(std::move(region));
    std::unique_ptr<ClipRegionShape> clipRegionShape(new ClipRegionShape(std::move(clipRegion)));
    if (currentPage)
    {
        currentPage->AddShape(std::move(clipRegionShape));
    }
}

void Graphics::ClipSave()
{
    if (currentPage)
    {
        currentPage->AddShape(std::unique_ptr<Shape>(new intermediate::ClipSave()));
    }
}

void Graphics::ClipRestore()
{
    if (currentPage)
    {
        currentPage->AddShape(std::unique_ptr<Shape>(new intermediate::ClipRestore()));
    }
}

} // intermediate
