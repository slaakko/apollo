// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

import std;
import ps.file_stream;
import ps.scanner;
import ps.token;
import ps.value;
import util;

int main(int argc, const char** argv)
{
    std::string fileName;
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (i == 1)
        {
            fileName = util::GetFullPath(arg);
        }
    }
    if (fileName.empty())
    {
        throw std::runtime_error("file not specified");
    }
    ps::FileStream stream(fileName);
    ps::Scanner scanner;
    scanner.SetStream(&stream);
    ps::Token token = scanner.GetToken();
    while (!token.IsEnd())
    {
        std::cout << token.ToString() << "\n";
        token = scanner.GetToken();
    }
}