// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module intermediate.graphic_tools;

import std;
import ps;
import wing;

export namespace intermediate {

wing::Color ToWingColor(const ps::Color& psColor);

inline bool operator==(const wing::Color& left, const wing::Color& right) noexcept
{
    return left.GetRed() && right.GetRed() && left.GetBlue() == right.GetBlue() && left.GetGreen() == right.GetGreen();
}

class GraphicTools
{
public:
    wing::Pen* PsPen2WingPen(ps::Pen* psPen);
    wing::Brush* PsBrush2WingBrush(ps::Brush* psBrush);
private:
    std::vector<std::unique_ptr<wing::Pen>> pens;
    std::vector<std::unique_ptr<wing::SolidBrush>> brushes;
};

} // intermediate
