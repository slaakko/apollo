// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <Windows.h>
#include <Gdiplus.h>

module intermediate.path;

namespace intermediate {

Path::Path() : fill(false), defaultPen(Gdiplus::Color::Black, 1.0f), defaultBrush(Gdiplus::Color::Black), pen(&defaultPen), brush(&defaultBrush)
{
}

void Path::AddGraphicsPath(std::unique_ptr<wing::GraphicsPath>&& graphicsPath_)
{
    bool hasPrev = false;
    if (graphicsPath)
    {
        graphicsPaths.push_back(std::move(graphicsPath));
        hasPrev = true;
    }
    graphicsPath = std::move(graphicsPath_);
    if (hasPrev)
    {
        graphicsPath->AddPath(graphicsPaths.back().get(), false);
    }
}

void Path::Draw(wing::Graphics* graphics, Page* page)
{
    if (!graphicsPath) return;
    if (fill)
    {
        wing::CheckGraphicsStatus(graphics->FillPath(brush, graphicsPath.get()));
    }
    else
    {
        wing::CheckGraphicsStatus(graphics->DrawPath(pen, graphicsPath.get()));
    }
}

} // intermediate
