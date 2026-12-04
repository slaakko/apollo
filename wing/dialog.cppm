// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <Windows.h>

export module wing.dialog;

import std;

export namespace wing {

    // OFN_PATHMUSTEXIST, OFN_FILEMUSTEXIST

bool OpenFileName(HWND windowHandle, const std::vector<std::pair<std::string, std::string>>& descriptionFilterPairs, const std::string& initialDirectory,
    const std::string& defaultFilePath, const std::string& defaultExtension,
    std::uint32_t flags, std::string& firstPath, std::string& currentDirectory, std::vector<std::string>& fileNames);

} // wing
