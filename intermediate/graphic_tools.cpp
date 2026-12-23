// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <Windows.h>
#include <Gdiplus.h>

module intermediate.graphic_tools;

namespace intermediate {

wing::Color ToWingColor(const ps::Color& psColor)
{
    wing::Color color(255, std::uint8_t(255 * psColor.Red()), std::uint8_t(255 * psColor.Green()), std::uint8_t(255 * psColor.Blue()));
    return color;
}

wing::Pen* GraphicTools::PsPen2WingPen(ps::Pen* psPen)
{
    Gdiplus::LineCap startCap = Gdiplus::LineCap::LineCapFlat;
    Gdiplus::LineCap endCap = Gdiplus::LineCap::LineCapFlat;
    switch (psPen->GetLineCap())
    {
    case ps::LineCap::butt:
    {
        startCap = Gdiplus::LineCap::LineCapFlat;
        endCap = Gdiplus::LineCap::LineCapFlat;
        break;
    }
    case ps::LineCap::round:
    {
        startCap = Gdiplus::LineCap::LineCapRound;
        endCap = Gdiplus::LineCap::LineCapRound;
        break;
    }
    case ps::LineCap::square:
    {
        startCap = Gdiplus::LineCap::LineCapSquare;
        endCap = Gdiplus::LineCap::LineCapSquare;
        break;
    }
    }
    Gdiplus::LineJoin lineJoin = Gdiplus::LineJoin::LineJoinMiter;
    switch (psPen->GetLineJoin())
    {
    case ps::LineJoin::miter:
    {
        lineJoin = Gdiplus::LineJoin::LineJoinMiter;
        break;
    }
    case ps::LineJoin::bevel:
    {
        lineJoin = Gdiplus::LineJoinBevel;
        break;
    }
    case ps::LineJoin::round:
    {
        lineJoin = Gdiplus::LineJoin::LineJoinRound;
        break;
    }
    }
    float lineWidth = psPen->GetLineWidth();
    float miterLimit = psPen->GetMiterLimit();
    wing::Color color = ToWingColor(psPen->GetColor());
    for (const auto& p : pens)
    {
        wing::Color penColor;
        wing::CheckGraphicsStatus(p->GetColor(&penColor));
        if (p->GetStartCap() == startCap && p->GetEndCap() == endCap && p->GetLineJoin() == lineJoin && p->GetWidth() == lineWidth &&
            p->GetMiterLimit() == miterLimit && penColor == color)
        {
            return p.get();
        }
    }
    std::unique_ptr<wing::Pen> p(new wing::Pen(color, lineWidth));
    p->SetStartCap(startCap);
    p->SetEndCap(endCap);
    p->SetLineJoin(lineJoin);
    p->SetMiterLimit(miterLimit);
    wing::Pen* retVal = p.get();
    pens.push_back(std::move(p));
    return retVal;
}

wing::Brush* GraphicTools::PsBrush2WingBrush(ps::Brush* psBrush)
{
    wing::Color color = ToWingColor(psBrush->GetColor());
    for (const auto& b : brushes)
    {
        wing::Color brushColor;
        wing::CheckGraphicsStatus(b->GetColor(&brushColor));
        if (brushColor == color)
        {
            return b.get();
        }
    }
    std::unique_ptr<wing::SolidBrush> b(new wing::SolidBrush(color));
    wing::Brush* retVal = b.get();
    brushes.push_back(std::move(b));
    return retVal;
}

} // intermediate

