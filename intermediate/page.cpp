// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module intermediate.page;

import intermediate.graphics;

namespace intermediate {

wing::ControlCreateParams PageCreateParams()
{
    wing::ControlCreateParams createParams;
    createParams.WindowClassName("page");
    return createParams;
}

Page::Page(int number_, ps::Context& context_, const wing::Metrics& metrics, GraphicTools* tools_) :
    wing::Control(PageCreateParams().Defaults()), number(number_), context(context_), tools(tools_), made(false)
{
    SetSize(wing::Size(int(wing::PointToPixels(float(a4PaperSize.Width), metrics.DPIX())) + 2, int(wing::PointToPixels(float(a4PaperSize.Height), metrics.DPIY())) + 2));
}

void Page::AddShape(std::unique_ptr<Shape>&& shape)
{
    shapes.push_back(std::move(shape));
}

void Page::PushRegion(std::unique_ptr<wing::Region>&& region) 
{ 
    regions.push_back(std::move(region)); 
}

std::unique_ptr<wing::Region> Page::PopRegion()
{
    std::unique_ptr<wing::Region> region = std::move(regions.back());
    regions.pop_back();
    return region;
}

void Page::OnPaint(wing::PaintEventArgs& args)
{
    wing::Graphics* graphics = &args.graphics;
    graphics->SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
    graphics->Clear(BackgroundColor());
    wing::Pen pen(wing::Color::Black, 0);
    wing::Rect rect(0, 0, GetSize().Width - 1, GetSize().Height - 1);
    graphics->DrawRectangle(&pen, rect);
    graphics->SetPageUnit(Gdiplus::UnitPoint);
    if (!made)
    {
        made = true;
        Graphics intermediategGraphics(graphics, tools);
        intermediategGraphics.SetCurrentPage(this);
        ps::Device* device = context.GetDevice();
        device->SetGraphics(&intermediategGraphics);
        ps::Interpreter* interpreter = context.GetInterpreter();
        interpreter->MakePage();
    }
    for (const auto& shape : shapes)
    {
        shape->Draw(graphics, this);
    }
    Control::OnPaint(args);
}

} // intermediate
