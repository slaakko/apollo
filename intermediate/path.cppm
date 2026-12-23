// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module intermediate.path;

import std;
import wing;
import intermediate.shape;

export namespace intermediate {

class Page;

class Path : public Shape
{
public:
    Path();
    void AddGraphicsPath(std::unique_ptr<wing::GraphicsPath>&& graphicsPath_);
    inline void SetPen(wing::Pen* pen_) noexcept { pen = pen_; }
    inline void SetBrush(wing::Brush* brush_) noexcept { brush = brush_; }
    inline void Fill() noexcept { fill = true; }
    inline wing::GraphicsPath* GetGraphicsPath() const noexcept { return graphicsPath.get(); }
    void Draw(wing::Graphics* graphics, Page* page) override;
private:
    std::vector<std::unique_ptr<wing::GraphicsPath>> graphicsPaths;
    std::unique_ptr<wing::GraphicsPath> graphicsPath;
    bool fill;
    wing::Pen defaultPen;
    wing::SolidBrush defaultBrush;
    wing::Pen* pen;
    wing::Brush* brush;
};

} // intermediate
