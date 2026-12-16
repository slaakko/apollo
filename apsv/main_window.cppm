// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module apsv.main_window;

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
private:
    ps::Context& context;
    std::string fileName;
};

} // apsv
