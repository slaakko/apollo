// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <Windows.h>
#include <gdiplus.h>

export module wing.window_manager;

import std;

export namespace wing {

class Control;

class WindowManager
{
public:
    WindowManager();
    bool IsSystemClassName(const std::string& windowClassName) const;
    std::uint16_t Register(const std::string& windowClassName, std::uint32_t windowClassStyle, int windowClassBackgroundColor);
    void AddWindow(Control* window);
    void RemoveWindow(Control* window);
    Control* GetWindow(HWND handle) const;
private:
    std::set<std::string> systemClassNames;
    std::map<std::string, std::uint16_t> registeredWindowClasses;
    std::unordered_map<HWND, Control*> windowMap;
};

} // wing
