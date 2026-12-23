// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <Windows.h>
#undef min
#undef max

module wing.scroll_bar;

namespace wing {

ScrollBar::ScrollBar(Control* owner_, ScrollBarKind kind_) : owner(owner_), kind(kind_), min(0), max(0), page(1), pos(0), visible(true)
{
}

void ScrollBar::Show()
{
    int bar = SB_VERT;
    switch (kind)
    {
        case ScrollBarKind::horizontal:
        {
            bar = SB_HORZ;
            break;
        }
        case ScrollBarKind::vertical:
        {
            bar = SB_VERT;
            break;
        }
    }
    bool succeeded = ShowScrollBar(owner->Handle(), bar, true);
    if (!succeeded)
    {
        throw WindowsException(GetLastError());
    }
    SetVisible();
}

void ScrollBar::Hide()
{
    int bar = SB_VERT;
    switch (kind)
    {
    case ScrollBarKind::horizontal:
    {
        bar = SB_HORZ;
        break;
    }
    case ScrollBarKind::vertical:
    {
        bar = SB_VERT;
        break;
    }
    }
    bool succeeded = ShowScrollBar(owner->Handle(), bar, false);
    if (!succeeded)
    {
        throw WindowsException(GetLastError());
    }
    ResetVisible();
}

void ScrollBar::Set(int min_, int max_, unsigned page_, int pos_)
{
    min = min_;
    max = max_;
    page = page_;
    pos = pos_;
    SetInfo();
    GetInfo();
}

void ScrollBar::SetInfo()
{
    int bar = SB_VERT;
    switch (kind)
    {
    case ScrollBarKind::horizontal:
    {
        bar = SB_HORZ;
        break;
    }
    case ScrollBarKind::vertical:
    {
        bar = SB_VERT;
        break;
    }
    }
    SCROLLINFO scrollInfo;
    scrollInfo.cbSize = sizeof(SCROLLINFO);
    scrollInfo.fMask = SIF_PAGE | SIF_POS | SIF_RANGE;
    scrollInfo.nMin = min;
    scrollInfo.nMax = max;
    scrollInfo.nPage = page;
    scrollInfo.nPos = pos;
    scrollInfo.nTrackPos = 0;
    int result = SetScrollInfo(owner->Handle(), bar, &scrollInfo, true);
    pos = result;
}

void ScrollBar::GetInfo()
{
    int bar = SB_VERT;
    switch (kind)
    {
    case ScrollBarKind::horizontal:
    {
        bar = SB_HORZ;
        break;
    }
    case ScrollBarKind::vertical:
    {
        bar = SB_VERT;
        break;
    }
    }
    SCROLLINFO scrollInfo;
    scrollInfo.cbSize = sizeof(SCROLLINFO);
    scrollInfo.fMask = SIF_PAGE | SIF_POS | SIF_RANGE;
    bool succeeded = GetScrollInfo(owner->Handle(), bar, &scrollInfo);
    if (!succeeded)
    {
        throw WindowsException(GetLastError());
    }
    page = scrollInfo.nPage;
    pos = scrollInfo.nPos;
    min = scrollInfo.nMin;
    max = scrollInfo.nMax;
}

} // wing
