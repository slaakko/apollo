// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

import std;
import ps.context;
import ps.geometry;
import ps.interpreter;
import ps.matrix;
import ps.op;
import ps.geometry;
import util;

int main(int argc, const char** argv)
{
    //ps::matrix::Test();

    try
    {
        ps::Point p(2, 7);
        ps::Point q(14, 2);
        ps::Point r(10, 11);
        float radius = 2;
        ps::Point o;
        ps::Point t0;
        ps::Point t1;
        float angle1 = 0;
        float angle2 = 0;
        ps::ComputeTangentPointsOfCircleAndTwoLines(p, q, r, radius, o, t0, t1, angle1, angle2);
/*
        ps::Point origo(0, 0);
        ps::Point p04(0, 4);
        ps::Point p44(4, 4);
        float radius = 1;
        ps::Point o;
        ps::Point t0;
        ps::Point t1;
        float angle1 = 0;
        float angle2 = 0;
        ps::ComputeTangentPointsOfCircleAndTwoLines(origo, p04, p44, radius, o, t0, t1, angle1, angle2);
        ps::Point p40(4, 0);

        ps::Point o2;
        ps::Point t02;
        ps::Point t12;
        float angle12 = 0;
        float angle22 = 0;

        ps::ComputeTangentPointsOfCircleAndTwoLines(p04, p44, p40, radius, o2, t02, t12, angle12, angle22);
*/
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
