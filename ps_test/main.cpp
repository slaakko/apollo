// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

import std;
import ps.context;
import ps.interpreter;
import ps.matrix;
import util;

int main(int argc, const char** argv)
{
    ps::matrix::Test();

    try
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
        ps::Context context;
        ps::Interpreter interpreter(context);
        interpreter.Execute(fileName);
    }
    catch (const std::exception& ex)
    {
        std::cerr << ex.what() << "\n";
        return 1;
    }
    return 0;
}
