// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <Windows.h>
#include <Gdiplus.h>
#undef min
#undef max

module apsv.main_window;

import intermediate.graphics;

namespace apsv {

MainWindow::MainWindow(ps::Context& context_) : 
    wing::Window(wing::WindowCreateParams().Defaults().WindowStyle(wing::OverlappedWindowStyle() | wing::VScrollWindowStyle()).
    BackgroundColor(wing::Color::LightGray).Text("apsv")), context(context_),
    currentPage(nullptr), vpos(0), vpage(1), vline(0), vmax(0), vtrackpos(0)
{
    intermediate::Page* page = new intermediate::Page(0, context, metrics, &tools);
    page->SetLocation(wing::Point((GetSize().Width - page->GetSize().Width) / 2, int(intermediate::gapHeight) - vpos));
    pages.push_back(page);
    currentPage = page;
    AddChild(page);
    totalHeight = intermediate::gapHeight + page->GetSize().Height + intermediate::gapHeight;
}

void MainWindow::SetFileName(const std::string& fileName_)
{
    fileName = fileName_;
    interpreter.reset(new ps::Interpreter(context));
    interpreter->SetFileName(fileName);
}

void MainWindow::OnPaint(wing::PaintEventArgs& args)
{
    wing::Graphics* graphics = &args.graphics;
    graphics->Clear(BackgroundColor());
    wing::Pen pen(wing::Color::DarkGray, 0);
    graphics->DrawRectangle(&pen, wing::Rect(0, 0, GetSize().Width - 1, GetSize().Height - 1));
    intermediate::Page* page = currentPage;
    if (page)
    {
        page->SetLocation(wing::Point((GetSize().Width - page->GetSize().Width) / 2, int(intermediate::gapHeight) - vpos));
        if (VerticalScrollBar()->Max() == 0)
        {
            VerticalScrollBar()->Set(0, int(totalHeight), int(pages.size()), 0);
        }
        vmax = int(totalHeight);
        vpage = GetSize().Height;
        vline = int(intermediate::lineHeight);
    }
}

void MainWindow::OnVScroll(wing::IntArgs& args)
{
    if (!currentPage) return;
    Window::OnVScroll(args);
    wing::ScrollBar* vscrollBar = VerticalScrollBar();
    vscrollBar->GetInfo();
    switch (args.value)
    {
    case SB_TOP:
    {
        vpos = 0;
        break;
    }
    case SB_BOTTOM:
    {
        vpos = vmax;
        break;
    }
    case SB_LINEUP:
    {
        vpos = std::max(0, vpos - vline);
        break;
    }
    case SB_LINEDOWN:
    {
        vpos = std::min( vpos + vline, vmax);
        break;
    }
    case SB_PAGEUP:
    {
        vpos = std::max(0, vpos - vpage);
        break;
    }
    case SB_PAGEDOWN:
    {
        vpos = std::min(std::max(0, vpos + vpage), vmax);
        break;
    }
    case SB_THUMBTRACK:
    {
        vpos = vtrackpos;
        break;
    }
    }
    vscrollBar->SetPos(vpos);
    vscrollBar->SetMax(vmax);
    vscrollBar->SetInfo();
    currentPage->SetLocation(wing::Point(currentPage->Location().X, vpos));
}

void MainWindow::OnMouseWheel(wing::MouseWheelEventArgs& args)
{
    Control::OnMouseWheel(args);
    if (!args.handled)
    {
        wing::ScrollBar* scrollBar = VerticalScrollBar();
        if (!scrollBar->IsVisible()) return;
        scrollBar->GetInfo();
        int prevVPos = vpos;
        vpos = int(vpos - (args.value / (2.0 * scrollBar->Page())));
        if (currentPage->Number() == 0)
        {
            vpos = std::max(vpos, 0);
        }
        scrollBar->SetPos(vpos);
        scrollBar->SetInfo();
        scrollBar->GetInfo();
        if (vpos != prevVPos)
        {
            Invalidate();
        }
        args.handled = true;
    }
}

} // apsv
