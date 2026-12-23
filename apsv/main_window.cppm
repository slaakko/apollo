// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module apsv.main_window;

import intermediate.graphic_tools;
import intermediate.page;
import wing;
import ps;
import std;

export namespace apsv {

class MainWindow : public wing::Window 
{
public:
    MainWindow(ps::Context& context_);
    void SetFileName(const std::string& fileName_);
protected:
    void OnPaint(wing::PaintEventArgs& args) override;
    void OnVScroll(wing::IntArgs& args) override;
    void OnMouseWheel(wing::MouseWheelEventArgs& args) override;
private:
    wing::Metrics metrics;
    intermediate::GraphicTools tools;
    ps::Context& context;
    std::string fileName;
    std::unique_ptr<ps::Interpreter> interpreter;
    std::vector<intermediate::Page*> pages;
    intermediate::Page* currentPage;
    float totalHeight;
    int vpos;
    int vmax;
    int vpage;
    int vline;
    int vtrackpos;
};

} // apsv
