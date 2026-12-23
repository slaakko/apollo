// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.matrix;

import ps.concrete_value;
import ps.context;
import ps.op;
import ps.scanner;

namespace ps {

float AsReal(Object* o, Context* context, const std::string& opName)
{
    if (o->IsReal())
    {
        Real* r = static_cast<Real*>(o);
        return r->GetValue();
    }
    else if (o->IsInteger())
    {
        Int* i = static_cast<Int*>(o);
        return float(i->GetValue());
    }
    else
    {
        throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
    }
}

void GetMatrix(Array* matrix, float& a, float& b, float& c, float& d, float& tx, float& ty, Context* context, const std::string& opName)
{
    ArrayValue* matrixValue = matrix->GetValue();
    if (matrixValue->Length() != 6)
    {
        throw std::runtime_error(opName + ": range check error: " + context->GetScanner()->PositionStr());
    }
    a = AsReal(matrixValue->Get(0, context), context, opName);
    b = AsReal(matrixValue->Get(1, context), context, opName);
    c = AsReal(matrixValue->Get(2, context), context, opName);
    d = AsReal(matrixValue->Get(3, context), context, opName);
    tx = AsReal(matrixValue->Get(4, context), context, opName);
    ty = AsReal(matrixValue->Get(5, context), context, opName);
}

void SetMatrix(Array* matrix, float a, float b, float c, float d, float tx, float ty, Context* context, const std::string& opName)
{
    ArrayValue* matrixValue = matrix->GetValue();
    if (matrixValue->Length() != 6)
    {
        throw std::runtime_error(opName + ": range check error: " + context->GetScanner()->PositionStr());
    }
    matrixValue->Put(0, std::unique_ptr<Object>(new Real(a)), context);
    matrixValue->Put(1, std::unique_ptr<Object>(new Real(b)), context);
    matrixValue->Put(2, std::unique_ptr<Object>(new Real(c)), context);
    matrixValue->Put(3, std::unique_ptr<Object>(new Real(d)), context);
    matrixValue->Put(4, std::unique_ptr<Object>(new Real(tx)), context);
    matrixValue->Put(5, std::unique_ptr<Object>(new Real(ty)), context);
}

void MultiplyMatrix(float a, float b, float c, float d, float tx, float ty, Array* matrix, Context* context, const std::string& opName)
{
    float ma = 0.0f;
    float mb = 0.0f;
    float mc = 0.0f;
    float md = 0.0f;
    float mtx = 0.0f;
    float mty = 0.0f;
    GetMatrix(matrix, ma, mb, mc, md, mtx, mty, context, opName);
    float ca = a * ma + b * mc;
    float cb = a * mb + b * md;
    float cc = c * ma + d * mc;
    float cd = c * mb + d * md;
    float ctx = tx * ma + ty * mc + mtx;
    float cty = tx * mb + ty * md + mty;
    SetMatrix(matrix, ca, cb, cc, cd, ctx, cty, context, opName);
}

void Translate(float tx, float ty, Array* matrix, Context* context, const std::string& opName)
{
    MultiplyMatrix(1, 0, 0, 1, tx, ty, matrix, context, opName);
}

void Scale(float sx, float sy, Array* matrix, Context* context, const std::string& opName)
{
    MultiplyMatrix(sx, 0, 0, sy, 0, 0, matrix, context, opName);
}

void Rotate(float angle, Array* matrix, Context* context, const std::string& opName)
{
    float cosAngle = std::cos(deg2rad(angle));
    float sinAngle = std::sin(deg2rad(angle));
    MultiplyMatrix(cosAngle, -sinAngle, sinAngle, cosAngle, 0, 0, matrix, context, opName);
}

Point Transform(Point pt, Array* matrix, Context* context, const std::string& opName)
{
    float a = 0.0f;
    float b = 0.0f;
    float c = 0.0f;
    float d = 0.0f;
    float tx = 0.0f;
    float ty = 0.0f;
    GetMatrix(matrix, a, b, c, d, tx, ty, context, opName);
    Point result(a * pt.x + c * pt.y + tx, b * pt.x + d * pt.y + ty);
    return result;
}

namespace matrix {

    Matrix Mult(const Matrix& a, const Matrix& b)
    {
        Matrix c;
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                std::string line;
                line = "c[" + std::to_string(i) + ", " + std::to_string(j) + "] = ";
                for (int k = 0; k < 3; ++k)
                {
                    if (k > 0)
                    {
                        line.append(" + ");
                    }
                    line.append("a[" + std::to_string(i) + ", " + std::to_string(k) + "] = " + a.Element(i, k) + " x ").
                        append("b[" + std::to_string(k) + ", " + std::to_string(j) + "] = " + b.Element(k, j));
                }
                c.Element(i, j) = line;
            }
        }
        return c;
    }

    void Test()
    {
        matrix::Matrix matrixA;
        matrixA.Element(0, 0) = "a";
        matrixA.Element(0, 1) = "b";
        matrixA.Element(0, 2) = "0";
        matrixA.Element(1, 0) = "c";
        matrixA.Element(1, 1) = "d";
        matrixA.Element(1, 2) = "0";
        matrixA.Element(2, 0) = "tx";
        matrixA.Element(2, 1) = "ty";
        matrixA.Element(2, 2) = "1";
        matrix::Matrix matrixB;
        matrixB.Element(0, 0) = "ma";
        matrixB.Element(0, 1) = "mb";
        matrixB.Element(0, 2) = "0";
        matrixB.Element(1, 0) = "mc";
        matrixB.Element(1, 1) = "md";
        matrixB.Element(1, 2) = "0";
        matrixB.Element(2, 0) = "mtx";
        matrixB.Element(2, 1) = "mty";
        matrixB.Element(2, 2) = "1";
        matrix::Matrix matrixC = matrix::Mult(matrixA, matrixB);
    }

}

} // ps
