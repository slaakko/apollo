// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

//  Apollo PostScript Viewer

#include <Windows.h>

import std;
import ps;
import wing;
import util;
import apsv.main_window;

void InitApplication(HINSTANCE instance)
{
    util::Init();
    wing::Init(instance);
}

void TerminateApplication()
{
    wing::Done();
    util::Done();
}

int WinMain(HINSTANCE instance, HINSTANCE prevInstance, LPSTR cmdLine, int cmdShow)
{
    int exitCode = 1;
    try
    {
        InitApplication(instance);
        ps::Context context;
        ps::Interpreter interpreter(context);
        ps::GdiplusDevice device(context);
        apsv::MainWindow mainWindow(context);
        mainWindow.SetFileName(cmdLine);
        exitCode = wing::Application::Run(mainWindow);
    }
    catch (const std::exception& ex)
    {
        wing::ShowErrorMessageBox(nullptr, ex.what());
    }
    TerminateApplication();
    return exitCode;
}
