// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module intermediate.graphics;

import std;
import ps;
import wing;
import intermediate.page;
import intermediate.clip_region;
import intermediate.graphic_tools;

export namespace intermediate {

class Graphics : public ps::Graphics
{
public:
    Graphics(wing::Graphics* gdiplusGraphics_, GraphicTools* tools_);
    inline void SetCurrentPage(Page* currentPage_) noexcept { currentPage = currentPage_; }
    ps::Pen MakePen(ps::GraphicsState* graphicsState) override;
    ps::Brush MakeBrush(ps::GraphicsState* graphicsState) override;
    void DrawPath(ps::Path* psPath, ps::Pen* psPen) override;
    void FillPath(ps::Path* psPath, ps::Brush* psBrush) override;
    void SetClip(ps::Path* psPath) override;
    void ClipSave() override;
    void ClipRestore() override;
private:
    wing::Graphics* gdiplusGraphics;
    GraphicTools* tools;
    Page* currentPage;
};

} // intermediate
