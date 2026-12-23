// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.op;

import std;
import ps.geometry;
import ps.object;

export namespace ps {

class Pop : public Operator
{
public:
    void Execute(Context* context) override;
};

class Exch : public Operator
{
public:
    void Execute(Context* context) override;
};

class Dup : public Operator
{
public:
    void Execute(Context* context) override;
};

class Copy : public Operator
{
public:
    void Execute(Context* context) override;
};

class ArrayOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class ALoad : public Operator
{
public:
    void Execute(Context* context) override;
};

class AStore : public Operator
{
public:
    void Execute(Context* context) override;
};

class ForAll : public Operator
{
public:
    void Execute(Context* context) override;
};

class Index : public Operator
{
public:
    void Execute(Context* context) override;
};

class Roll : public Operator
{
public:
    void Execute(Context* context) override;
};

class Clear : public Operator
{
public:
    void Execute(Context* context) override;
};

class Count : public Operator
{
public:
    void Execute(Context* context) override;
};

class MarkOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class ClearToMark : public Operator
{
public:
    void Execute(Context* context) override;
};

class CountToMark : public Operator
{
public:
    void Execute(Context* context) override;
};

class LBracket : public Operator
{
public:
    void Execute(Context* context) override;
};

class RBracket : public Operator
{
public:
    void Execute(Context* context) override;
};

class LBrace : public Operator
{
public:
    void Execute(Context* context) override;
};

class RBrace : public Operator
{
public:
    void Execute(Context* context) override;
};

class BeginDictionary : public Operator
{
public:
    void Execute(Context* context) override;
};

class EndDictionary : public Operator
{
public:
    void Execute(Context* context) override;
};

class Add : public Operator
{
public:
    void Execute(Context* context) override;
};

class Sub : public Operator
{
public:
    void Execute(Context* context) override;
};

class Mul : public Operator
{
public:
    void Execute(Context* context) override;
};

class Div : public Operator
{
public:
    void Execute(Context* context) override;
};

class IDiv : public Operator
{
public:
    void Execute(Context* context) override;
};

class Mod : public Operator
{
public:
    void Execute(Context* context) override;
};

class Abs : public Operator
{
public:
    void Execute(Context* context) override;
};

class Neg : public Operator
{
public:
    void Execute(Context* context) override;
};

class Ceiling : public Operator
{
public:
    void Execute(Context* context) override;
};

class Floor : public Operator
{
public:
    void Execute(Context* context) override;
};

class Round : public Operator
{
public:
    void Execute(Context* context) override;
};

class Truncate : public Operator
{
public:
    void Execute(Context* context) override;
};

class Sqrt : public Operator
{
public:
    void Execute(Context* context) override;
};

class ATan : public Operator
{
public:
    void Execute(Context* context) override;
};

class Cos : public Operator
{
public:
    void Execute(Context* context) override;
};

class Sin : public Operator
{
public:
    void Execute(Context* context) override;
};

class Exp : public Operator
{
public:
    void Execute(Context* context) override;
};

class Ln : public Operator
{
public:
    void Execute(Context* context) override;
};

class Log : public Operator
{
public:
    void Execute(Context* context) override;
};

class Rand : public Operator
{
public:
    void Execute(Context* context) override;
};

class SRand : public Operator
{
public:
    void Execute(Context* context) override;
};

class RRand : public Operator
{
public:
    void Execute(Context* context) override;
};

class Eq : public Operator
{
public:
    void Execute(Context* context) override;
};

class Ne: public Operator
{
public:
    void Execute(Context* context) override;
};

class Lt : public Operator
{
public:
    void Execute(Context* context) override;
};

class Gt : public Operator
{
public:
    void Execute(Context* context) override;
};

class Le : public Operator
{
public:
    void Execute(Context* context) override;
};

class Ge : public Operator
{
public:
    void Execute(Context* context) override;
};

class And : public Operator
{
public:
    void Execute(Context* context) override;
};

class Not : public Operator
{
public:
    void Execute(Context* context) override;
};

class Or : public Operator
{
public:
    void Execute(Context* context) override;
};

class Xor : public Operator
{
public:
    void Execute(Context* context) override;
};

class Bitshift : public Operator
{
public:
    void Execute(Context* context) override;
};

class Def : public Operator
{
public:
    void Execute(Context* context) override;
};

class Undef : public Operator
{
public:
    void Execute(Context* context) override;
};

class Known : public Operator
{
public:
    void Execute(Context* context) override;
};

class Where : public Operator
{
public:
    void Execute(Context* context) override;
};

class Get : public Operator
{
public:
    void Execute(Context* context) override;
};

class Put : public Operator
{
public:
    void Execute(Context* context) override;
};

class Length : public Operator
{
public:
    void Execute(Context* context) override;
};

class MaxLength : public Operator
{
public:
    void Execute(Context* context) override;
};

class StringOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class Begin : public Operator
{
public:
    void Execute(Context* context) override;
};

class End : public Operator
{
public:
    void Execute(Context* context) override;
};

class Load : public Operator
{
public:
    void Execute(Context* context) override;
};

class Store : public Operator
{
public:
    void Execute(Context* context) override;
};

class Dict : public Operator
{
public:
    void Execute(Context* context) override;
};

class CurrentDict : public Operator
{
public:
    void Execute(Context* context) override;
};

class SystemDict : public Operator
{
public:
    void Execute(Context* context) override;
};

class GlobalDict : public Operator
{
public:
    void Execute(Context* context) override;
};

class UserDict : public Operator
{
public:
    void Execute(Context* context) override;
};

class CountDictStack : public Operator
{
public:
    void Execute(Context* context) override;
};

class ClearDictStack : public Operator
{
public:
    void Execute(Context* context) override;
};

class GetInterval : public Operator
{
public:
    void Execute(Context* context) override;
};

class PutInterval : public Operator
{
public:
    void Execute(Context* context) override;
};

class Type : public Operator
{
public:
    void Execute(Context* context) override;
};

class TokenOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class Cvi : public Operator
{
public:
    void Execute(Context* context) override;
};

class Cvr : public Operator
{
public:
    void Execute(Context* context) override;
};

class Cvs : public Operator
{
public:
    void Execute(Context* context) override;
};

class Matrix : public Operator
{
public:
    void Execute(Context* context) override;
};

class IdentMatrix : public Operator
{
public:
    void Execute(Context* context) override;
};

class DefaultMatrix : public Operator
{
public:
    void Execute(Context* context) override;
};

class CurrentMatrix : public Operator
{
public:
    void Execute(Context* context) override;
};

class InitMatrix : public Operator
{
public:
    void Execute(Context* context) override;
};

class SetMatrixOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class Concat : public Operator
{
public:
    void Execute(Context* context) override;
};

class TransformOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class TranslateOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class ScaleOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class RotateOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class NullOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class GSave : public Operator
{
public:
    void Execute(Context* context) override;
};

class GRestore : public Operator
{
public:
    void Execute(Context* context) override;
};

class ClipSave : public Operator
{
public:
    void Execute(Context* context) override;
};

class ClipRestore : public Operator
{
public:
    void Execute(Context* context) override;
};

class NewPath : public Operator
{
public:
    void Execute(Context* context) override;
};

class MoveTo : public Operator
{
public:
    void Execute(Context* context) override;
};

class RMoveTo : public Operator
{
public:
    void Execute(Context* context) override;
};

class LineTo : public Operator
{
public:
    void Execute(Context* context) override;
};

class RLineTo : public Operator
{
public:
    void Execute(Context* context) override;
};

class ArcOp : public Operator
{
public:
    void Execute(Context* context) override;
};

class ArcN : public Operator
{
public:
    void Execute(Context* context) override;
};

class ArcT : public Operator
{
public:
    void Execute(Context* context) override;
};

class ArcTo : public Operator
{
public:
    void Execute(Context* context) override;
};

class ClosePath : public Operator
{
public:
    void Execute(Context* context) override;
};

class Stroke : public Operator
{
public:
    void Execute(Context* context) override;
};

class Fill : public Operator
{
public:
    void Execute(Context* context) override;
};

class SetLineWidth : public Operator
{
public:
    void Execute(Context* context) override;
};

class SetRbgColor : public Operator
{
public:
    void Execute(Context* context) override;
};

class SetGray : public Operator
{
public:
    void Execute(Context* context) override;
};

class Clip : public Operator
{
public:
    void Execute(Context* context) override;
};

} // ps
