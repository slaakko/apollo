// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module apsv.main_window;

import intermediate.graphics;

namespace apsv {

MainWindow::MainWindow(ps::Context& context_) : wing::Window(wing::WindowCreateParams().Defaults().Text("apsv")), context(context_)
{
}

void MainWindow::SetFileName(const std::string& fileName_)
{
    fileName = fileName_;
}

void MainWindow::OnPaint(wing::PaintEventArgs& args)
{
    intermediate::Graphics graphics(&args.graphics);
    ps::Device* device = context.GetDevice();
    device->SetGraphics(&graphics);
    if (!fileName.empty())
    {
        ps::Interpreter* interpreter(context.GetInterpreter());
        interpreter->Execute(fileName);
    }
}

} // apsv
