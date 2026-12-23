// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module intermediate.page;

import std;
import ps;
import wing;
import intermediate.shape;
import intermediate.graphic_tools;

export namespace intermediate {

constexpr float gapHeight = 16;
constexpr float lineHeight = 32;

wing::SizeF a4PaperSize(595.0f, 842.0f); // in points (1 point is 1/72 inch)

class Page : public wing::Control
{
public:
    Page(int number_, ps::Context& context_, const wing::Metrics& metrics, GraphicTools* tools_);
    int Number() const noexcept { return number; }
    void AddShape(std::unique_ptr<Shape>&& shape);
    void PushRegion(std::unique_ptr<wing::Region>&& region);
    std::unique_ptr<wing::Region> PopRegion();
protected:
    void OnPaint(wing::PaintEventArgs& args) override;
private:
    int number;
    ps::Context& context;
    GraphicTools* tools;
    std::vector<std::unique_ptr<Shape>> shapes;
    bool made;
    std::vector<std::unique_ptr<wing::Region>> regions;
};

} // intermediate
