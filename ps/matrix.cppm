// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.matrix;

import std;
import ps.geometry;
import ps.graphics;
import ps.object;

export namespace ps {

float AsReal(Object* o, Context* context, const std::string& opName);
void GetMatrix(Array* matrix, float& a, float& b, float& c, float& d, float& tx, float& ty, Context* context, const std::string& opName);
void SetMatrix(Array* matrix, float a, float b, float c, float d, float tx, float ty, Context* context, const std::string& opName);
void MultiplyMatrix(float a, float b, float c, float d, float tx, float ty, Array* matrix, Context* context, const std::string& opName);
Point Transform(Point pt, Array* matrix, Context* context, const std::string& opName);
void Translate(float tx, float ty, Array* matrix, Context* context, const std::string& opName);
void Scale(float sx, float sy, Array* matrix, Context* context, const std::string& opName);
void Rotate(float angle, Array* matrix, Context* context, const std::string& opName);

namespace matrix {

class Matrix
{
public:
    Matrix()
    {
        m.resize(3);
        for (int i = 0; i < 3; ++i)
        {
            m[i].resize(3);
        }
    }
    const std::string& Element(int i, int j) const
    {
        return m[i][j];
    }
    std::string& Element(int i, int j)
    {
        return m[i][j];
    }
    std::vector<std::vector<std::string>> m;
};

Matrix Mult(const Matrix& a, const Matrix& b);

void Test();

} // matrix

} // ps
