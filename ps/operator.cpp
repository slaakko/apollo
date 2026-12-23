// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.op;

import ps.context;
import ps.concrete_value;
import ps.device;
import ps.dictionary_stack;
import ps.geometry;
import ps.graphics;
import ps.graphics_state;
import ps.matrix;
import ps.name_table;
import ps.operand_stack;
import ps.string_stream;
import ps.scanner;
import ps.vm;

namespace ps {

void Pop::Execute(Context* context)
{
    context->GetOperandStack()->Pop();
}

void Exch::Execute(Context* context)
{
    context->GetOperandStack()->Exch();
}

void Dup::Execute(Context* context)
{
    context->GetOperandStack()->Dup();
}

void Copy::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("copy: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    switch (object->Kind())
    {
        case ObjectKind::integer:
        {
            Int* no = static_cast<Int*>(object.get());
            int n = no->GetValue();
            context->GetOperandStack()->Copy(n);
            break;
        }
        case ObjectKind::array:
        {
            Array* array2 = static_cast<Array*>(object.get());
            if (context->GetOperandStack()->IsEmpty())
            {
                throw std::runtime_error("copy: stack underflow: " + context->GetScanner()->PositionStr());
            }
            std::unique_ptr<Object> object2 = context->GetOperandStack()->Pop();
            if (object2->IsArray())
            {
                Array* array = static_cast<Array*>(object2.get());
                array->GetValue()->Copy(array2, context);
            }
            else
            {
                throw std::runtime_error("copy: type check error: " + context->GetScanner()->PositionStr());
            }
            break;
        }
        case ObjectKind::string:
        {
            String* string2 = static_cast<String*>(object.get());
            if (context->GetOperandStack()->IsEmpty())
            {
                throw std::runtime_error("copy: stack underflow: " + context->GetScanner()->PositionStr());
            }
            std::unique_ptr<Object> object2 = context->GetOperandStack()->Pop();
            if (object2->IsString())
            {
                String* string = static_cast<String*>(object2.get());
                string->GetValue()->Copy(string2, context);
            }
            else
            {
                throw std::runtime_error("copy: type check error: " + context->GetScanner()->PositionStr());
            }
            break;
        }
        default:
        {
            throw std::runtime_error("copy: type check error: " + context->GetScanner()->PositionStr());
        }
    }
}

void ArrayOp::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("array: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsInteger())
    {
        Int* lengthInt = static_cast<Int*>(object.get());
        int length = lengthInt->GetValue();
        ArrayValue* arrayValue = context->GetLocalVm()->MakeArrayValue(length);
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(arrayValue)));
    }
    else
    {
        throw std::runtime_error("array: type check error: " + context->GetScanner()->PositionStr());
    }
}

void ALoad::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("aload: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsArray())
    {
        Array* array = static_cast<Array*>(object.get());
        int n = array->GetValue()->Length();
        for (int i = 0; i < n; ++i)
        {
            Object* element = array->GetValue()->Get(i, context);
            context->GetOperandStack()->Push(std::unique_ptr<Object>(element->Clone()));
        }
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(array->GetValue())));
    }
    else
    {
        throw std::runtime_error("aload: type check error: " + context->GetScanner()->PositionStr());
    }
}

void AStore::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("astore: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsArray())
    {
        Array* array = static_cast<Array*>(object.get());
        int length = array->GetValue()->Length();
        for (int i = 0; i < length; ++i)
        {
            if (context->GetOperandStack()->IsEmpty())
            {
                throw std::runtime_error("astore: stack underflow: " + context->GetScanner()->PositionStr());
            }
            std::unique_ptr<Object> element = context->GetOperandStack()->Pop();
            array->GetValue()->Put(length - (i + 1), std::move(element), context);
        }
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(array->GetValue())));
    }
    else
    {
        throw std::runtime_error("astore: type check error: " + context->GetScanner()->PositionStr());
    }
}

void ForAll::Execute(Context* context)
{
    throw std::runtime_error("forall: not implemented" + context->GetScanner()->PositionStr());
}

void Index::Execute(Context* context)
{
    context->GetOperandStack()->Index();
}

void Roll::Execute(Context* context)
{
    context->GetOperandStack()->Roll();
}

void Clear::Execute(Context* context)
{
    context->GetOperandStack()->Clear();
}

void Count::Execute(Context* context)
{
    context->GetOperandStack()->Count();
}

void MarkOp::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Mark(context->GetLocalVm()->GetMarkValue())));
}

void ClearToMark::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("cleartomark: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    while (!object->IsMark())
    {
        object = context->GetOperandStack()->Pop();
    }
}

void CountToMark::Execute(Context* context)
{
    int n = 0;
    for (int i = int(context->GetOperandStack()->Objects().size()) - 1; i >= 0; --i)
    { 
        if (context->GetOperandStack()->Objects()[i]->IsMark())
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(n)));
            return;
        }
        ++n;
    }
    throw std::runtime_error("counttomark: unmatched mark: " + context->GetScanner()->PositionStr());
}

void LBracket::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Mark(context->GetLocalVm()->GetMarkValue())));
}

void RBracket::Execute(Context* context)
{
    std::vector<std::unique_ptr<Object>> elements;
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    while (!object->IsMark())
    {
        elements.push_back(std::move(object));
        object = context->GetOperandStack()->Pop();
    }
    std::reverse(elements.begin(), elements.end());
    ArrayValue* arrayValue = context->GetLocalVm()->MakeArrayValue(std::move(elements));
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(arrayValue)));
}

void LBrace::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Mark(context->GetLocalVm()->GetMarkValue())));
    context->IncProc();
}

void RBrace::Execute(Context* context)
{
    context->DecProc();
    std::vector<std::unique_ptr<Object>> elements;
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    while (!object->IsMark())
    {
        elements.push_back(std::move(object));
        object = context->GetOperandStack()->Pop();
    }
    std::reverse(elements.begin(), elements.end());
    ArrayValue* arrayValue = context->GetLocalVm()->MakeArrayValue(std::move(elements));
    arrayValue->SetExecutable();
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(arrayValue)));
}

void BeginDictionary::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Mark(context->GetLocalVm()->GetMarkValue())));
}

void EndDictionary::Execute(Context* context)
{
    DictionaryValue* dictionaryValue = context->GetLocalVm()->MakeDictionaryValue();
    std::unique_ptr<Object> value = context->GetOperandStack()->Pop();
    while (!value->IsMark())
    {
        if (context->GetOperandStack()->IsEmpty())
        {
            throw std::runtime_error("error making dictionary: odd number of elements: " + context->GetScanner()->PositionStr());
        }
        std::unique_ptr<Object> key = context->GetOperandStack()->Pop();
        dictionaryValue->Def(std::move(key), std::move(value), context);
        value = context->GetOperandStack()->Pop();
    }
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Dictionary(dictionaryValue)));
}

constexpr int add = 0;
constexpr int sub = 1;
constexpr int mul = 2;
constexpr int div = 3;
constexpr int idiv = 4;
constexpr int mod = 5;
constexpr int abs = 6;
constexpr int neg = 7;
constexpr int ceiling = 8;
constexpr int floor = 9;
constexpr int round = 10;
constexpr int truncate = 11;
constexpr int sqrt = 12;
constexpr int atan = 13;
constexpr int cos = 14;
constexpr int sin = 15;
constexpr int exp = 16;
constexpr int ln = 17;
constexpr int log = 18;

template<typename T>
struct left
{
    inline T operator()(const T& lhs, const T& rhs) const noexcept
    {
        return lhs;
    }
};

struct abs_int
{
    inline int operator()(int operand) const noexcept
    {
        return std::abs(operand);
    }
};

struct abs_real
{
    inline float operator()(float operand) const noexcept
    {
        return std::fabs(operand);
    }
};

struct ceiling_int
{
    inline int operator()(int operand) const noexcept
    {
        return operand;
    }
};

struct ceiling_real
{
    inline float operator()(float operand) const noexcept
    { 
        return std::ceil(operand);
    }
};

struct floor_int
{
    inline int operator()(int operand) const noexcept
    {
        return operand;
    }
};

struct floor_real
{
    inline float operator()(float operand) const noexcept
    {
        return std::floor(operand);
    }
};

struct round_int
{
    inline int operator()(int operand) const noexcept
    {
        return operand;
    }
};

struct round_real
{
    inline float operator()(float operand) const noexcept
    {
        float result = std::round(operand);
        if (operand < 0 && std::abs(operand - std::trunc(operand)) == 0.5f)
        {
            result += 1.0f;
        }
        return result;
    }
};

struct truncate_int
{
    inline int operator()(int operand) const noexcept
    {
        return operand;
    }
};

struct truncate_real
{
    inline float operator()(float operand) const noexcept
    {
        return std::trunc(operand);
    }
};

struct sqrt_int
{
    sqrt_int(Context* context_) : context(context_) {}
    inline float operator()(int operand) const 
    {
        if (operand < 0)
        {
            throw std::runtime_error("sqrt: range check error: " + context->GetScanner()->PositionStr());
        }
        return std::sqrt(float(operand));
    }
    Context* context;
};

struct sqrt_real
{
    sqrt_real(Context* context_) : context(context_) {}
    inline float operator()(float operand) const 
    {
        if (operand < 0.0f)
        {
            throw std::runtime_error("sqrt: range check error: " + context->GetScanner()->PositionStr());
        }
        return std::sqrt(operand);
    }
    Context* context;
};

struct atan_int
{
    inline float operator()(int lhs, int rhs) const noexcept
    {
        float result = rad2deg(std::atan2(float(lhs), float(rhs)));
        if (result < 0.0f)
        {
            result += 360.0f;
        }
        return result;
    }
};

struct atan_real
{
    inline float operator()(float lhs, float rhs) const noexcept
    {
        float result = rad2deg(std::atan2(lhs, rhs));
        if (result < 0.0f)
        {
            result += 360.0f;
        }
        return result;
    }
};

struct cos_int
{
    inline float operator()(int operand) const noexcept
    {
        return std::cos(deg2rad(float(operand)));
    }
};

struct cos_real
{
    inline float operator()(float operand) const noexcept
    {
        return std::cos(deg2rad(operand));
    }
};

struct sin_int
{
    inline float operator()(int operand) const noexcept
    {
        return std::sin(deg2rad(float(operand)));
    }
};

struct sin_real
{
    inline float operator()(float operand) const noexcept
    {
        return std::sin(deg2rad(operand));
    }
};

struct exp_int
{
    inline float operator()(int left, int right) const noexcept
    {
        return std::pow(float(left), float(right));
    }
};

struct exp_real
{
    inline float operator()(float left, float right) const noexcept
    {
        return std::pow(left, right);
    }
};

struct ln_int
{
    inline float operator()(int operand) const noexcept
    {
        return float(std::log(float(operand)));
    }
};

struct ln_real
{
    inline float operator()(int operand) const noexcept
    {
        return float(std::log(operand));
    }
};

struct log_int
{
    inline float operator()(int operand) const noexcept
    {
        return float(std::log10(float(operand)));
    }
};

struct log_real
{
    inline float operator()(int operand) const noexcept
    {
        return float(std::log10(operand));
    }
};

#pragma warning(disable : 4244)

template<int operation, typename IntOp, typename RealOp>
void ExecuteUnaryOp(Context* context, IntOp intOp, RealOp realOp, const std::string& opName)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error(opName + ": stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> operand = context->GetOperandStack()->Pop();
    ObjectKind kind = operand->Kind();
    if constexpr (operation == abs || operation == neg)
    {
        if (kind == ObjectKind::integer)
        {
            Int* o = static_cast<Int*>(operand.get());
            if (o->GetValue() == std::numeric_limits<int>::min())
            {
                kind = ObjectKind::real;
            }
        }
    }
    if constexpr (operation == sqrt || operation == atan || operation == cos || operation == sin || operation == ln || operation == log)
    {
        kind = ObjectKind::real;
    }
    if (operand->Kind() != kind)
    {
        operand = std::unique_ptr<Object>(operand->ConvertTo(kind, context));
    }
    if (kind == ObjectKind::integer)
    {
        Int* o = static_cast<Int*>(operand.get());
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(intOp(o->GetValue()))));
    }
    else if (kind == ObjectKind::real)
    {
        Real* o = static_cast<Real*>(operand.get());
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(realOp(o->GetValue()))));
    }
    else
    {
        throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
    }
}

#pragma warning(default : 4244)

template<int operation, typename IntOp, typename RealOp, typename Int64BinOp>
void ExecuteBinOp(Context* context, IntOp intOp, RealOp realOp, Int64BinOp int64BinOp, const std::string& opName)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error(opName + ": stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error(opName + ": stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    ObjectKind kind = CommonKind(left->Kind(), right->Kind());
    if (kind != ObjectKind::integer && kind != ObjectKind::real)
    {
        throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
    }
    if constexpr (operation == idiv || operation == mod)
    {
        if (kind != ObjectKind::integer)
        {
            throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
        }
    }
    if constexpr (operation == add || operation == sub || operation == mul)
    {
        if (kind == ObjectKind::integer)
        {
            Int* l = static_cast<Int*>(left.get());
            Int* r = static_cast<Int*>(right.get());
            std::int64_t result = int64BinOp(std::int64_t(l->GetValue()), std::int64_t(r->GetValue()));
            if (result < std::numeric_limits<int>::min() || result > std::numeric_limits<int>::max())
            {
                kind = ObjectKind::real;
            }
        }
    }
    if constexpr (operation == div || operation == exp || operation == atan)
    {
        kind = ObjectKind::real;
    }
    if (left->Kind() != kind)
    {
        left = std::unique_ptr<Object>(left->ConvertTo(kind, context));
    }
    if (right->Kind() != kind)
    {
        right = std::unique_ptr<Object>(right->ConvertTo(kind, context));
    }
    if (!left || !right)
    {
        throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
    }
    if constexpr (operation != div && operation != exp && operation != atan)
    {
        if (kind == ObjectKind::integer)
        {
            Int* l = static_cast<Int*>(left.get());
            Int* r = static_cast<Int*>(right.get());
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(intOp(l->GetValue(), r->GetValue()))));
        }
    }
    if (kind == ObjectKind::real)
    {
        Real* l = static_cast<Real*>(left.get());
        Real* r = static_cast<Real*>(right.get());
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(realOp(l->GetValue(), r->GetValue()))));
    }
}

void Add::Execute(Context* context)
{
    ExecuteBinOp<add>(context, std::plus<int>(), std::plus<float>(), std::plus<std::int64_t>(), "add");
}

void Sub::Execute(Context* context)
{
    ExecuteBinOp<sub>(context, std::minus<int>(), std::minus<float>(), std::minus<std::int64_t>(), "sub");
}

void Mul::Execute(Context* context)
{
    ExecuteBinOp<mul>(context, std::multiplies<int>(), std::multiplies<float>(), std::multiplies<std::int64_t>(), "mul");
}

void Div::Execute(Context* context)
{
    ExecuteBinOp<div>(context, std::divides<int>(), std::divides<float>(), std::divides<std::int64_t>(), "div");
}

void IDiv::Execute(Context* context)
{
    ExecuteBinOp<idiv>(context, std::divides<int>(), std::divides<float>(), std::divides<std::int64_t>(), "idiv");
}

void Mod::Execute(Context* context)
{
    ExecuteBinOp<mod>(context, std::modulus<int>(), left<float>(), std::modulus<std::int64_t>(), "mod");
}

void Abs::Execute(Context* context)
{
    ExecuteUnaryOp<abs>(context, abs_int(), abs_real(), "abs");
}

void Neg::Execute(Context* context)
{
    ExecuteUnaryOp<neg>(context, std::negate<int>(), std::negate<float>(), "neg");
}

void Ceiling::Execute(Context* context)
{
    ExecuteUnaryOp<ceiling>(context, ceiling_int(), ceiling_real(), "ceiling");
}

void Floor::Execute(Context* context)
{
    ExecuteUnaryOp<floor>(context, floor_int(), floor_real(), "floot");
}

void Round::Execute(Context* context)
{
    ExecuteUnaryOp<round>(context, round_int(), round_real(), "round");
}

void Truncate::Execute(Context* context)
{
    ExecuteUnaryOp<truncate>(context, truncate_int(), truncate_real(), "truncate");
}

void Sqrt::Execute(Context* context)
{
    ExecuteUnaryOp<sqrt>(context, sqrt_int(context), sqrt_real(context), "sqrt");
}

void ATan::Execute(Context* context)
{
    ExecuteBinOp<atan>(context, atan_int(), atan_real(), std::plus<std::int64_t>(), "atan");
}

void Cos::Execute(Context* context)
{
    ExecuteUnaryOp<cos>(context, cos_int(), cos_real(), "cos");
}

void Sin::Execute(Context* context)
{
    ExecuteUnaryOp<sin>(context, sin_int(), sin_real(), "sin");
}

void Exp::Execute(Context* context)
{
    ExecuteBinOp<exp>(context, exp_int(), exp_real(), left<std::int64_t>(), "exp");
}

void Ln::Execute(Context* context)
{
    ExecuteUnaryOp<ln>(context, ln_int(), ln_real(), "ln");
}

void Log::Execute(Context* context)
{
    ExecuteUnaryOp<log>(context, log_int(), log_real(), "log");
}

void Rand::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(std::rand())));
}

int currentSeed = 1;

void SRand::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("srand: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> seed = context->GetOperandStack()->Pop();
    if (seed->IsInteger())
    {
        Int* i = static_cast<Int*>(seed.get());
        int s = i->GetValue();
        currentSeed = s;
        std::srand(std::uint32_t(s));
    }
    else
    {
        throw std::runtime_error("srand: typecheck error: " + context->GetScanner()->PositionStr());
    }
}

void RRand::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(currentSeed)));
}

void Eq::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("eq: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("eq: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    bool equal = ObjectsEqual(left.get(), right.get(), context);
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(equal)));
}

void Ne::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("eq: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("eq: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    bool notEqual = !ObjectsEqual(left.get(), right.get(), context);
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(notEqual)));
}

struct less_int
{
    bool operator()(Object* left, Object* right) const
    {
        Int* l = static_cast<Int*>(left);
        Int* r = static_cast<Int*>(right);
        return l->GetValue() < r->GetValue();
    }
};

struct less_real
{
    bool operator()(Object* left, Object* right) const
    {
        Real* l = static_cast<Real*>(left);
        Real* r = static_cast<Real*>(right);
        return l->GetValue() < r->GetValue();
    }
};

struct less_string
{
    less_string(Context* context_, const std::string& opName_) : context(context_), opName(opName_) {}
    bool operator()(Object* left, Object* right) const
    {
        String* l = static_cast<String*>(left);
        String* r = static_cast<String*>(right);
        return Less(l->GetValue(), r->GetValue(), context, opName);
    }
    Context* context;
    std::string opName;
};

struct less_object
{
    less_object(Context* context_, const std::string& opName_) : context(context_), opName(opName_) {}
    bool operator()(Object* left, Object* right) const
    {
        switch (left->Kind())
        {
            case ObjectKind::integer:
            {
                return less_int()(left, right);
            }
            case ObjectKind::real:
            {
                return less_real()(left, right);
            }
            case ObjectKind::string:
            {
                return less_string(context, opName)(left, right);
            }
            default:
            {
                throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
            }
        }
    }
    std::string opName;
    Context* context;
};

bool Less(Object* left, Object* right, Context* context, const std::string& opName)
{
    std::unique_ptr<Object> leftConverted;
    std::unique_ptr<Object> rightConverted;
    ObjectKind kind = CommonKind(left->Kind(), right->Kind());
    if (kind == ObjectKind::none)
    {
        throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
    }
    if (left->Kind() != kind)
    {
        leftConverted = std::unique_ptr<Object>(left->ConvertTo(kind, context));
        left = leftConverted.get();
    }
    if (right->Kind() != kind)
    {
        rightConverted = std::unique_ptr<Object>(right->ConvertTo(kind, context));
        right = rightConverted.get();
    }
    if (!left || !right)
    {
        throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
    }
    bool result = less_object(context, opName)(left, right);
    return result;
}

void Lt::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("lt: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("lt: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    bool result = Less(left.get(), right.get(), context, "lt");
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(result)));
}

void Gt::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("gt: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("gt: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    bool result = Less(right.get(), left.get(), context, "gt");
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(result)));
}

void Le::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("le: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("le: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    bool result = !Less(right.get(), left.get(), context, "le");
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(result)));
}

void Ge::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("ge: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("ge: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    bool result = !Less(left.get(), right.get(), context, "ge");
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(result)));
}

template<typename BoolOp, typename BitwiseOp>
void UnaryBooleanOrBitwiseOp(Context* context, BoolOp boolOp, BitwiseOp bitwiseOp, const std::string& opName)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error(opName + ": stack underflow : " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> operand = context->GetOperandStack()->Pop();
    switch (operand->Kind())
    {
        case ObjectKind::boolean:
        {
            Bool* o = static_cast<Bool*>(operand.get());
            bool result = boolOp(o->GetValue());
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(result)));
            break;
        }
        case ObjectKind::integer:
        {
            Int* o = static_cast<Int*>(operand.get());
            int result = bitwiseOp(o->GetValue());
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(result)));
            break;
        }
        default:
        {
            throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
        }
    }
}

template<typename BoolOp, typename BitwiseOp>
void BinaryBooleanOrBitwiseOp(Context* context, BoolOp boolOp, BitwiseOp bitwiseOp, const std::string& opName)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error(opName + ": stack underflow : " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error(opName + ": stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    ObjectKind kind = CommonKind(left->Kind(), right->Kind());
    switch (kind)
    {
        case ObjectKind::boolean:
        {
            Bool* l = static_cast<Bool*>(left.get());
            Bool* r = static_cast<Bool*>(right.get());
            bool result = boolOp(l->GetValue(), r->GetValue());
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(result)));
            break;
        }
        case ObjectKind::integer:
        {
            Int* l = static_cast<Int*>(left.get());
            Int* r = static_cast<Int*>(right.get());
            int result = bitwiseOp(l->GetValue(), r->GetValue());
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(result)));
            break;
        }
        default:
        {
            throw std::runtime_error(opName + ": type check error: " + context->GetScanner()->PositionStr());
        }
    }
}

void And::Execute(Context* context)
{
    BinaryBooleanOrBitwiseOp(context, std::logical_and(), std::bit_and<int>(), "and");
}

void Not::Execute(Context* context)
{
    UnaryBooleanOrBitwiseOp(context, std::logical_not(), std::bit_not<int>(), "not");
}

void Or::Execute(Context* context)
{
    BinaryBooleanOrBitwiseOp(context, std::logical_or(), std::bit_or<int>(), "or");
}

void Xor::Execute(Context* context)
{
    BinaryBooleanOrBitwiseOp(context, std::not_equal_to(), std::bit_xor<int>(), "xor");
}

void Bitshift::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("bitshift: stack underflow : " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("bitshift: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> left = context->GetOperandStack()->Pop();
    ObjectKind kind = CommonKind(left->Kind(), right->Kind());
    switch (kind)
    {
        case ObjectKind::integer:
        {
            Int* l = static_cast<Int*>(left.get());
            Int* r = static_cast<Int*>(right.get());
            int result = 0;
            if (r->GetValue() > 0)
            {
                result = l->GetValue() << r->GetValue();
            }
            else if (r->GetValue() < 0)
            {
                result = l->GetValue() >> -r->GetValue();
            }
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(result)));
            break;
        }
        default:
        {
            throw std::runtime_error("bitshift: type check error: " + context->GetScanner()->PositionStr());
        }
    }
}

void Def::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("def: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> value = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("def: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> key = context->GetOperandStack()->Pop();
    Dictionary* currentDict = context->GetDictionaryStack()->GetCurrentDictionary();
    currentDict->GetValue()->Def(std::move(key), std::move(value), context);
}

void Undef::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("undef: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> key = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("undef: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> dictionary = context->GetOperandStack()->Pop();
    if (dictionary->IsDictionary())
    {
        Dictionary* dict = static_cast<Dictionary*>(dictionary.get());
        dict->GetValue()->Undef(key.get(), context);
    }
    else
    {
        throw std::runtime_error("undef: type check errror: " + context->GetScanner()->PositionStr());
    }
}

void Known::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("known: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> key = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("known: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> dictionary = context->GetOperandStack()->Pop();
    if (dictionary->IsDictionary())
    {
        Dictionary* dict = static_cast<Dictionary*>(dictionary.get());
        if (dict->GetValue()->Get(key.get(), context))
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(true)));
        }
        else
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(false)));
        }
    }
    else
    {
        throw std::runtime_error("known: type check errror: " + context->GetScanner()->PositionStr());
    }
}

void Where::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("where: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> key = context->GetOperandStack()->Pop();
    Dictionary* dict = context->GetDictionaryStack()->Where(key.get(), context);
    if (dict)
    {
        context->GetOperandStack()->Push(std::unique_ptr<Object>(dict->Clone()));
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(true)));
    }
    else
    {
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(false)));
    }
}

void Get::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("get: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> indexOrKey = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("get: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    Object* value = object->Get(indexOrKey.get(), context);
    if (!value)
    {
        throw std::runtime_error("get: undefined" + context->GetScanner()->PositionStr());
    }
    context->GetOperandStack()->Push(std::unique_ptr<Object>(value->Clone()));
}

void Put::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("put: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("put: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> indexOrKey = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("put: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> value = context->GetOperandStack()->Pop();
    value->Put(std::move(indexOrKey), std::move(object), context);
}

void Length::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("length: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    int length = 0;
    switch (object->Kind())
    {
        case ObjectKind::array:
        {
            Array* array = static_cast<Array*>(object.get());
            length = array->GetValue()->Length();
            break;
        }
        case ObjectKind::dictionary:
        {
            Dictionary* dict = static_cast<Dictionary*>(object.get());
            length = dict->GetValue()->Length();
            break;
        }
        case ObjectKind::string:
        {
            String* string = static_cast<String*>(object.get());
            length = string->GetValue()->Length();
            break;
        }
        case ObjectKind::name:
        {
            Name* name = static_cast<Name*>(object.get());
            length = context->GetNameTable()->Length(name->Id());
            break;
        }
        default:
        {
            throw std::runtime_error("length: type check error: " + context->GetScanner()->PositionStr());
        }
    }
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(length)));
}

void MaxLength::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("maxlength: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> dictionaryObject = context->GetOperandStack()->Pop();
    if (dictionaryObject->IsDictionary())
    {
        Dictionary* dictionary = static_cast<Dictionary*>(dictionaryObject.get());
        int maxLength = dictionary->GetValue()->Length();
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(maxLength)));
    }
    else
    {
        throw std::runtime_error("maxlength: type check error: " + context->GetScanner()->PositionStr());
    }
}

void StringOp::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("string: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> lengthObject = context->GetOperandStack()->Pop();
    if (lengthObject->IsInteger())
    {
        Int* i = static_cast<Int*>(lengthObject.get());
        int length = i->GetValue();
        if (length >= 0)
        {
            StringValue* stringValue = context->GetLocalVm()->MakeStringValue(length);
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new String(stringValue)));
        }
        else
        {
            throw std::runtime_error("string: range check error: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("string: type check error: " + context->GetScanner()->PositionStr());
    }
}

void Begin::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("begin: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> dictionaryObject = context->GetOperandStack()->Pop();
    if (dictionaryObject->IsDictionary())
    {
        std::unique_ptr<Dictionary> dict(static_cast<Dictionary*>(dictionaryObject.release()));
        context->GetDictionaryStack()->PushDictionary(std::move(dict));
    }
    else
    {
        throw std::runtime_error("begin: type check error: " + context->GetScanner()->PositionStr());
    }
}

void End::Execute(Context* context)
{
    context->GetDictionaryStack()->PopDictionary(context);
}

void Load::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("load: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> key = context->GetOperandStack()->Pop();
    Object* value = context->GetDictionaryStack()->Get(key.get(), context);
    context->GetOperandStack()->Push(std::unique_ptr<Object>(value->Clone()));
}

void Store::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("store: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> value = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("store: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> key = context->GetOperandStack()->Pop();
    context->GetDictionaryStack()->Store(key.get(), value.get());
}

void Dict::Execute(Context* context) 
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("dict: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> initialSize = context->GetOperandStack()->Pop();
    if (initialSize->IsInteger())
    {
        Int* is = static_cast<Int*>(initialSize.get());
        int n = is->GetValue();
        DictionaryValue* dictionaryValue = context->GetLocalVm()->MakeDictionaryValue();
        std::unique_ptr<Object> dict(new Dictionary(dictionaryValue));
        context->GetOperandStack()->Push(std::move(dict));
    }
    else
    {
        throw std::runtime_error("dict: type check error: " + context->GetScanner()->PositionStr());
    }
}

void CurrentDict::Execute(Context* context) 
{
    Dictionary* dict = context->GetDictionaryStack()->GetCurrentDictionary();
    context->GetOperandStack()->Push(std::unique_ptr<Object>(dict->Clone()));
}

void SystemDict::Execute(Context* context)
{
    Dictionary* systemDict = context->GetDictionaryStack()->GetDictionary(systemDictionaryIndex);
    context->GetOperandStack()->Push(std::unique_ptr<Object>(systemDict->Clone()));
}

void GlobalDict::Execute(Context* context)
{
    Dictionary* globalDict = context->GetDictionaryStack()->GetDictionary(globalDictionaryIndex);
    context->GetOperandStack()->Push(std::unique_ptr<Object>(globalDict->Clone()));
}

void UserDict::Execute(Context* context)
{
    Dictionary* userDict = context->GetDictionaryStack()->GetDictionary(userDictionaryIndex);
    context->GetOperandStack()->Push(std::unique_ptr<Object>(userDict->Clone()));
}

void CountDictStack::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(context->GetDictionaryStack()->Count())));
}

void ClearDictStack::Execute(Context* context)
{
    context->GetDictionaryStack()->Clear(context);
}

void GetInterval::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("getinterval: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> count = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("getinterval: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> index = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("getinterval: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    switch (object->Kind())
    {
        case ObjectKind::array:
        {
            Array* array = static_cast<Array*>(object.get());
            array->GetValue()->GetInterval(index.get(), count.get(), context);
            break;
        }
        case ObjectKind::string:
        {
            String* string = static_cast<String*>(object.get());
            string->GetValue()->GetInterval(index.get(), count.get(), context);
            break;
        }
        default:
        {
            throw std::runtime_error("getinterval: type check error: " + context->GetScanner()->PositionStr());
        }
    }
}

void PutInterval::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("putinterval: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object2 = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("putinterval: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> index = context->GetOperandStack()->Pop();
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("putinterval: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    switch (object->Kind())
    {
        case ObjectKind::array:
        {
            Array* array = static_cast<Array*>(object.get());
            array->GetValue()->PutInterval(index.get(), object2.get(), context);
            break;
        }
        case ObjectKind::string:
        {
            String* string = static_cast<String*>(object.get());
            string->GetValue()->PutInterval(index.get(), object2.get(), context);
            break;
        }
        default:
        {
            throw std::runtime_error("putinterval: type check error: " + context->GetScanner()->PositionStr());
        }
    }
}

void Type::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("type: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    object->GetType(context);
}

void TokenOp::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("token: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsString())
    {
        String* string = static_cast<String*>(object.get());
        StringStream stringStream(string->GetValue()->Rep());
        Scanner* prevScanner = context->GetScanner();
        Scanner scanner;
        scanner.SetContext(context);
        scanner.SetStream(&stringStream);
        object = scanner.GetObject();
        context->SetScanner(prevScanner);
        if (!object)
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(false)));
        }
        else
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new String(context->GetLocalVm()->MakeStringValue(stringStream.Post()))));
            context->GetOperandStack()->Push(std::unique_ptr<Object>(std::move(object)));
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Bool(true)));
        }
    }
    else if (object->IsFile())
    {
        throw std::runtime_error("token: not implemented for files: " + context->GetScanner()->PositionStr());
    }
    else
    {
        throw std::runtime_error("token: type check error: " + context->GetScanner()->PositionStr());
    }
}

void Cvi::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("cvi: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsString())
    {
        context->GetOperandStack()->Push(std::move(object));
        TokenOp token;
        token.Execute(context);
        if (context->GetOperandStack()->IsEmpty())
        {
            throw std::runtime_error("cvi: stack underflow: " + context->GetScanner()->PositionStr());
        }
        std::unique_ptr<Object> successObject = context->GetOperandStack()->Pop();
        if (successObject->IsBoolean())
        {
            Bool* successBool = static_cast<Bool*>(successObject.get());
            if (successBool->GetValue())
            {
                if (context->GetOperandStack()->IsEmpty())
                {
                    throw std::runtime_error("cvi: stack underflow: " + context->GetScanner()->PositionStr());
                }
                object = context->GetOperandStack()->Pop();
                if (context->GetOperandStack()->IsEmpty())
                {
                    throw std::runtime_error("cvi: stack underflow: " + context->GetScanner()->PositionStr());
                }
                context->GetOperandStack()->Pop();
            }
            else
            {
                throw std::runtime_error("cvi: type check error: " + context->GetScanner()->PositionStr());
            }
        }
        else
        {
            throw std::runtime_error("cvi: type check error: " + context->GetScanner()->PositionStr());
        }
    }
    switch (object->Kind())
    {
        case ObjectKind::integer:
        {
            context->GetOperandStack()->Push(std::move(object));
            break;
        }
        case ObjectKind::real:
        {
            Real* value = static_cast<Real*>(object.get());
            float intMin = float(std::numeric_limits<int>::min());
            float intMax = float(std::numeric_limits<int>::max());
            float v = value->GetValue();
            if (v < intMin || v > intMax)
            {
                throw std::runtime_error("range check error: " + context->GetScanner()->PositionStr());
            }
            int i = int(v);
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Int(i)));
            break;
        }
        default:
        {
            throw std::runtime_error("cvi: type check error: " + context->GetScanner()->PositionStr());
        }
    }
}

void Cvr::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("cvr: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsString())
    {
        context->GetOperandStack()->Push(std::move(object));
        TokenOp token;
        token.Execute(context);
        if (context->GetOperandStack()->IsEmpty())
        {
            throw std::runtime_error("cvr: stack underflow: " + context->GetScanner()->PositionStr());
        }
        std::unique_ptr<Object> successObject = context->GetOperandStack()->Pop();
        if (successObject->IsBoolean())
        {
            Bool* successBool = static_cast<Bool*>(successObject.get());
            if (successBool->GetValue())
            {
                if (context->GetOperandStack()->IsEmpty())
                {
                    throw std::runtime_error("cvr: stack underflow: " + context->GetScanner()->PositionStr());
                }
                object = context->GetOperandStack()->Pop();
                if (context->GetOperandStack()->IsEmpty())
                {
                    throw std::runtime_error("cvr: stack underflow: " + context->GetScanner()->PositionStr());
                }
                context->GetOperandStack()->Pop();
            }
            else
            {
                throw std::runtime_error("cvr: type check error: " + context->GetScanner()->PositionStr());
            }
        }
        else
        {
            throw std::runtime_error("cvr: type check error: " + context->GetScanner()->PositionStr());
        }
    }
    switch (object->Kind())
    {
        case ObjectKind::integer:
        {
            Int* i = static_cast<Int*>(object.get());
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(float(i->GetValue()))));
            break;
        }
        case ObjectKind::real:
        {
            context->GetOperandStack()->Push(std::move(object));
            break;
        }
        default:
        {
            throw std::runtime_error("cvr: type check error: " + context->GetScanner()->PositionStr());
        }
    }
}

void Cvs::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("cvs: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> stringObject = context->GetOperandStack()->Pop();
    if (stringObject->IsString())
    {
        StringRep rep;
        String* str = static_cast<String*>(stringObject.get());
        if (context->GetOperandStack()->IsEmpty())
        {
            throw std::runtime_error("cvs: stack underflow: " + context->GetScanner()->PositionStr());
        }
        std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
        switch (object->Kind())
        {
            case ObjectKind::integer:
            {
                Int* intObject = static_cast<Int*>(object.get());
                rep = MakeStringRep(intObject->ToString(context));
                break;
            }
            case ObjectKind::real:
            {
                Real* realObject = static_cast<Real*>(object.get());
                rep = MakeStringRep(realObject->ToString(context));
                break;
            }
            case ObjectKind::boolean:
            {
                Bool* boolObject = static_cast<Bool*>(object.get());
                rep = MakeStringRep(boolObject->ToString(context));
                break;
            }
            case ObjectKind::string:
            {
                String* stringObject = static_cast<String*>(object.get());
                rep = stringObject->GetValue()->Rep();
                break;
            }
            case ObjectKind::name:
            {
                Name* nameObject = static_cast<Name*>(object.get());
                rep = nameObject->Rep();
                break;
            }
            case ObjectKind::op:
            {
                Operator* operatorObject = static_cast<Operator*>(object.get());
                int id = operatorObject->Id();
                rep = context->GetNameTable()->GetNameStr(id);
                break;
            }
            default:
            {
                rep = MakeStringRep("--nostringval--");
                break;
            }
        }
        StringValue* stringValue = context->GetLocalVm()->MakeStringValue(rep);
        std::unique_ptr<String> string(new String(stringValue));
        string->GetValue()->Copy(str, context);
    }
    else
    {
        throw std::runtime_error("cvs: type check error: " + context->GetScanner()->PositionStr());
    }
}

void Matrix::Execute(Context* context)
{
    std::vector<std::unique_ptr<Object>> elements;
    elements.push_back(std::unique_ptr<Object>(new Real(1.0f)));
    elements.push_back(std::unique_ptr<Object>(new Real(0.0f)));
    elements.push_back(std::unique_ptr<Object>(new Real(0.0f)));
    elements.push_back(std::unique_ptr<Object>(new Real(1.0f)));
    elements.push_back(std::unique_ptr<Object>(new Real(0.0f)));
    elements.push_back(std::unique_ptr<Object>(new Real(0.0f)));
    ArrayValue* matrixValue = context->GetLocalVm()->MakeArrayValue(std::move(elements));
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(matrixValue)));
}

void IdentMatrix::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("identmatrix: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsArray())
    {
        Array* matrix = static_cast<Array*>(object.get());
        ArrayValue* matrixValue = matrix->GetValue();
        if (matrixValue->Length() != 6)
        {
            throw std::runtime_error("identmatrix: range check error: " + context->GetScanner()->PositionStr());
        }
        matrixValue->Put(0, std::unique_ptr<Object>(new Real(1.0f)), context);
        matrixValue->Put(1, std::unique_ptr<Object>(new Real(0.0f)), context);
        matrixValue->Put(2, std::unique_ptr<Object>(new Real(0.0f)), context);
        matrixValue->Put(3, std::unique_ptr<Object>(new Real(1.0f)), context);
        matrixValue->Put(4, std::unique_ptr<Object>(new Real(0.0f)), context);
        matrixValue->Put(5, std::unique_ptr<Object>(new Real(0.0f)), context);
        context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(matrixValue)));
    }
    else
    {
        throw std::runtime_error("identmatrix: type check error: " + context->GetScanner()->PositionStr());
    }
}

void DefaultMatrix::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("defaultmatrix: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsArray())
    {
        Array* matrix = static_cast<Array*>(object.get());
        if (matrix->GetValue()->Length() != 6)
        {
            throw std::runtime_error("defaultmatrix: range check error: " + context->GetScanner()->PositionStr());
        }
        if (context->GetDevice())
        {
            context->GetDevice()->GetDefaultMatrix()->GetValue()->Copy(matrix, context);
        }
        else
        {
            throw std::runtime_error("defaultmatrix: device not set: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("defaultmatrix: type check error: " + context->GetScanner()->PositionStr());
    }
}

void CurrentMatrix::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("currentmatrix: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsArray())
    {
        Array* matrix = static_cast<Array*>(object.get());
        if (matrix->GetValue()->Length() != 6)
        {
            throw std::runtime_error("currentmatrix: range check error: " + context->GetScanner()->PositionStr());
        }
        GraphicsState* graphicsState = context->GetGraphicsState();
        if (graphicsState)
        {
            graphicsState->Ctm()->GetValue()->Copy(matrix, context);
        }
        else
        {
            throw std::runtime_error("currentmatrix: graphics state not set: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("currentmatrix: type check error: " + context->GetScanner()->PositionStr());
    }
}

void InitMatrix::Execute(Context* context)
{
    Device* device = context->GetDevice();
    if (device)
    {
        GraphicsState* graphicsState = context->GetGraphicsState();
        if (graphicsState)
        {
            graphicsState->SetCtm(device->GetDefaultMatrix());
        }
        else
        {
            throw std::runtime_error("initmatrix: graphics state not set: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("initmatrix: device not set: " + context->GetScanner()->PositionStr());
    }
}

void SetMatrixOp::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("setmatrix: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsArray())
    {
        Array* matrix = static_cast<Array*>(object.get());
        if (matrix->GetValue()->Length() != 6)
        {
            throw std::runtime_error("setmatrix: range check error: " + context->GetScanner()->PositionStr());
        }
        GraphicsState* graphicsState = context->GetGraphicsState();
        if (graphicsState)
        {
            graphicsState->SetCtm(matrix);
        }
        else
        {
            throw std::runtime_error("setmatrix: graphics state not set: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("setmatrix: type check error: " + context->GetScanner()->PositionStr());
    }
}

void Concat::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("concat: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    if (object->IsArray())
    {
        Array* matrix = static_cast<Array*>(object.get());
        if (matrix->GetValue()->Length() != 6)
        {
            throw std::runtime_error("concat: range check error: " + context->GetScanner()->PositionStr());
        }
        GraphicsState* graphicsState = context->GetGraphicsState();
        if (graphicsState)
        {
            Array* ctm = graphicsState->Ctm();
            float a = 0.0f;
            float b = 0.0f;
            float c = 0.0f;
            float d = 0.0f;
            float tx = 0.0f;
            float ty = 0.0f;
            GetMatrix(matrix, a, b, c, d, tx, ty, context, "concat");
            MultiplyMatrix(a, b, c, d, tx, ty, ctm, context, "concat");
        }
        else
        {
            throw std::runtime_error("concat: graphics state not set: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("concat: type check error: " + context->GetScanner()->PositionStr());
    }
}

void TransformOp::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("transform: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    std::unique_ptr<Object> xobject;
    std::unique_ptr<Object> yobject;
    Array* matrix = nullptr;
    float x = 0.0f;
    float y = 0.0f;
    if (object->IsArray())
    {
        matrix = static_cast<Array*>(object.get());
        if (matrix->GetValue()->Length() != 6)
        {
            throw std::runtime_error("transform: range check error: " + context->GetScanner()->PositionStr());
        }
        if (context->GetOperandStack()->IsEmpty())
        {
            throw std::runtime_error("transform: stack underflow: " + context->GetScanner()->PositionStr());
        }
        yobject = context->GetOperandStack()->Pop();
    }
    else
    {
        matrix = context->GetGraphicsState()->Ctm();
        yobject = std::move(object);
    }
    if (yobject->IsInteger())
    {
        Int* iy = static_cast<Int*>(yobject.get());
        y = float(iy->GetValue());
    }
    else if (yobject->IsReal())
    {
        Real* ry = static_cast<Real*>(yobject.get());
        y = ry->GetValue();
    }
    else
    {
        throw std::runtime_error("transform: type check error: " + context->GetScanner()->PositionStr());
    }
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("transform: stack underflow: " + context->GetScanner()->PositionStr());
    }
    xobject = context->GetOperandStack()->Pop();
    if (xobject->IsInteger())
    {
        Int* ix = static_cast<Int*>(xobject.get());
        x = float(ix->GetValue());
    }
    else if (xobject->IsReal())
    {
        Real* rx = static_cast<Real*>(xobject.get());
        x = rx->GetValue();
    }
    else
    {
        throw std::runtime_error("transform: type check error: " + context->GetScanner()->PositionStr());
    }
    Point pt(x, y);
    Point result = Transform(pt, matrix, context, "transform");
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(result.x)));
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(result.y)));
}

void TranslateOp::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("translate: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    std::unique_ptr<Object> txObject;
    std::unique_ptr<Object> tyObject;
    bool matrixOp = false;
    Array* matrix = nullptr;
    float tx = 0.0f;
    float ty = 0.0f;
    if (object->IsArray())
    {
        matrix = static_cast<Array*>(object.get());
        if (matrix->GetValue()->Length() != 6)
        {
            throw std::runtime_error("translate: range check error: " + context->GetScanner()->PositionStr());
        }
        if (context->GetOperandStack()->IsEmpty())
        {
            throw std::runtime_error("translate: stack underflow: " + context->GetScanner()->PositionStr());
        }
        matrixOp = true;
        tyObject = context->GetOperandStack()->Pop();
    }
    else
    {
        matrix = context->GetGraphicsState()->Ctm();
        tyObject = std::move(object);
    }
    if (tyObject->IsInteger())
    {
        Int* iy = static_cast<Int*>(tyObject.get());
        ty = float(iy->GetValue());
    }
    else if (tyObject->IsReal())
    {
        Real* ry = static_cast<Real*>(tyObject.get());
        ty = ry->GetValue();
    }
    else
    {
        throw std::runtime_error("translate: type check error: " + context->GetScanner()->PositionStr());
    }
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("translate: stack underflow: " + context->GetScanner()->PositionStr());
    }
    txObject = context->GetOperandStack()->Pop();
    if (txObject->IsInteger())
    {
        Int* ix = static_cast<Int*>(txObject.get());
        tx = float(ix->GetValue());
    }
    else if (txObject->IsReal())
    {
        Real* rx = static_cast<Real*>(txObject.get());
        tx = rx->GetValue();
    }
    else
    {
        throw std::runtime_error("translate: type check error: " + context->GetScanner()->PositionStr());
    }
    Translate(tx, ty, matrix, context, "translate");
    if (matrixOp)
    {
        context->GetOperandStack()->Push(std::unique_ptr<Object>(matrix->Clone()));
    }
}

void ScaleOp::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("scale: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    std::unique_ptr<Object> sxObject;
    std::unique_ptr<Object> syObject;
    bool matrixOp = false;
    Array* matrix = nullptr;
    float sx = 0.0f;
    float sy = 0.0f;
    if (object->IsArray())
    {
        matrix = static_cast<Array*>(object.get());
        if (matrix->GetValue()->Length() != 6)
        {
            throw std::runtime_error("scale: range check error: " + context->GetScanner()->PositionStr());
        }
        if (context->GetOperandStack()->IsEmpty())
        {
            throw std::runtime_error("scale: stack underflow: " + context->GetScanner()->PositionStr());
        }
        matrixOp = true;
        syObject = context->GetOperandStack()->Pop();
    }
    else
    {
        matrix = context->GetGraphicsState()->Ctm();
        syObject = std::move(object);
    }
    if (syObject->IsInteger())
    {
        Int* iy = static_cast<Int*>(syObject.get());
        sy = float(iy->GetValue());
    }
    else if (syObject->IsReal())
    {
        Real* ry = static_cast<Real*>(syObject.get());
        sy = ry->GetValue();
    }
    else
    {
        throw std::runtime_error("scale: type check error: " + context->GetScanner()->PositionStr());
    }
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("scale: stack underflow: " + context->GetScanner()->PositionStr());
    }
    sxObject = context->GetOperandStack()->Pop();
    if (sxObject->IsInteger())
    {
        Int* ix = static_cast<Int*>(sxObject.get());
        sx = float(ix->GetValue());
    }
    else if (sxObject->IsReal())
    {
        Real* rx = static_cast<Real*>(sxObject.get());
        sx = rx->GetValue();
    }
    else
    {
        throw std::runtime_error("scale: type check error: " + context->GetScanner()->PositionStr());
    }
    Scale(sx, sy, matrix, context, "scale");
    if (matrixOp)
    {
        context->GetOperandStack()->Push(std::unique_ptr<Object>(matrix->Clone()));
    }
}

void RotateOp::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("rotate: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> object = context->GetOperandStack()->Pop();
    std::unique_ptr<Object> angleObject;
    bool matrixOp = false;
    Array* matrix = nullptr;
    float angle = 0.0f;
    if (object->IsArray())
    {
        matrix = static_cast<Array*>(object.get());
        if (matrix->GetValue()->Length() != 6)
        {
            throw std::runtime_error("rotate: range check error: " + context->GetScanner()->PositionStr());
        }
        if (context->GetOperandStack()->IsEmpty())
        {
            throw std::runtime_error("rotate: stack underflow: " + context->GetScanner()->PositionStr());
        }
        matrixOp = true;
        angleObject = context->GetOperandStack()->Pop();
    }
    else
    {
        matrix = context->GetGraphicsState()->Ctm();
        angleObject = std::move(object);
    }
    if (angleObject->IsInteger())
    {
        Int* iangle = static_cast<Int*>(angleObject.get());
        angle = float(iangle->GetValue());
    }
    else if (angleObject->IsReal())
    {
        Real* rangle = static_cast<Real*>(angleObject.get());
        angle = rangle->GetValue();
    }
    else
    {
        throw std::runtime_error("rotate: type check error: " + context->GetScanner()->PositionStr());
    }
    Rotate(angle, matrix, context, "rotate");
    if (matrixOp)
    {
        context->GetOperandStack()->Push(std::unique_ptr<Object>(matrix->Clone()));
    }
}

void NullOp::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Null(context->GetLocalVm()->GetNullValue())));
}

void GSave::Execute(Context* context)
{
    context->GetGraphicsStateStack()->Push(context->GetGraphicsState()->GetGState());
    context->GetDevice()->GetGraphics()->ClipSave();
}

void GRestore::Execute(Context* context)
{
    context->GetGraphicsState()->SetGState(context->GetGraphicsStateStack()->Pop(context));
    context->GetDevice()->GetGraphics()->ClipRestore();
}

void ClipSave::Execute(Context* context)
{
    context->GetDevice()->GetGraphics()->ClipSave();
}

void ClipRestore::Execute(Context* context)
{
    context->GetDevice()->GetGraphics()->ClipRestore();
}

void NewPath::Execute(Context* context)
{
    context->GetGraphicsState()->NewPath();
}

void MoveTo::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("moveto: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> yobject = context->GetOperandStack()->Pop();
    float y = AsReal(yobject.get(), context, "moveto");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("moveto: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> xobject = context->GetOperandStack()->Pop();
    float x = AsReal(xobject.get(), context, "moveto");
    Point currentPoint(x, y);
    context->GetGraphicsState()->SetCurrentPoint(currentPoint);
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    currentPath->ResetClosed();
    if (!currentPath->IsEmpty())
    {
        currentPath->AddSubpath();
    }
}

void RMoveTo::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("rmoveto: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> dyobject = context->GetOperandStack()->Pop();
    float dy = AsReal(dyobject.get(), context, "rmoveto");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("rmoveto: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> dxobject = context->GetOperandStack()->Pop();
    float dx = AsReal(dxobject.get(), context, "rmoveto");
    Point currentPoint = context->GetGraphicsState()->CurrentPoint(context, "rmoveto");
    currentPoint.x += dx;
    currentPoint.y += dy;
    context->GetGraphicsState()->SetCurrentPoint(currentPoint);
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    currentPath->ResetClosed();
    if (!currentPath->IsEmpty())
    {
        currentPath->AddSubpath();
    }
}

void LineTo::Execute(Context* context)
{
    Point startPoint = context->GetGraphicsState()->CurrentPoint(context, "lineto");
    Point startPointInDeviceCoords = Transform(startPoint, context->GetGraphicsState()->Ctm(), context, "lineto");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("lineto: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> yobject = context->GetOperandStack()->Pop();
    float y = AsReal(yobject.get(), context, "lineto");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("lineto: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> xobject = context->GetOperandStack()->Pop();
    float x = AsReal(xobject.get(), context, "lineto");
    Point endPoint(x, y);
    context->GetGraphicsState()->SetCurrentPoint(endPoint);
    Point endPointInDeviceCoords = Transform(endPoint, context->GetGraphicsState()->Ctm(), context, "lineto");
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    currentPath->AddSegment(std::unique_ptr<PathSegment>(new Line(startPointInDeviceCoords, endPointInDeviceCoords)));
    currentPath->ResetClosed();
}

void RLineTo::Execute(Context* context)
{
    Point startPoint = context->GetGraphicsState()->CurrentPoint(context, "rlineto");
    Point startPointInDeviceCoords = Transform(startPoint, context->GetGraphicsState()->Ctm(), context, "rlineto");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("rlineto: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> dyobject = context->GetOperandStack()->Pop();
    float dy = AsReal(dyobject.get(), context, "rlineto");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("rlineto: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> dxobject = context->GetOperandStack()->Pop();
    float dx = AsReal(dxobject.get(), context, "rlineto");
    Point endPoint(startPoint.x + dx, startPoint.y + dy);
    context->GetGraphicsState()->SetCurrentPoint(endPoint);
    Point endPointInDeviceCoords = Transform(endPoint, context->GetGraphicsState()->Ctm(), context, "rlineto");
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    currentPath->AddSegment(std::unique_ptr<PathSegment>(new Line(startPointInDeviceCoords, endPointInDeviceCoords)));
    currentPath->ResetClosed();
}

void ArcOp::Execute(Context* context)
{
    Point startPoint;
    if (context->GetGraphicsState()->HasCurrentPoint())
    {
        startPoint = context->GetGraphicsState()->CurrentPoint(context, "arc");
    }
    Point startPointInDeviceCoords = Transform(startPoint, context->GetGraphicsState()->Ctm(), context, "arc");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arc: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> angle2Object = context->GetOperandStack()->Pop();
    float angle2 = AsReal(angle2Object.get(), context, "arc");;
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arc: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> angle1Object = context->GetOperandStack()->Pop();
    float angle1 = AsReal(angle1Object.get(), context, "arc");;
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arc: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> robject = context->GetOperandStack()->Pop();
    float radius = AsReal(robject.get(), context, "arc");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arc: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> yobject = context->GetOperandStack()->Pop();
    float y = AsReal(yobject.get(), context, "arc");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arc: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> xobject = context->GetOperandStack()->Pop();
    float x = AsReal(xobject.get(), context, "arc");
    Point centerPointInDeviceCoords = Transform(Point(x, y), context->GetGraphicsState()->Ctm(), context, "arc");
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    currentPath->AddSegment(std::unique_ptr<PathSegment>(new Arc(startPointInDeviceCoords, centerPointInDeviceCoords, radius, angle1, angle2)));
}

void ArcN::Execute(Context* context)
{
    Point startPoint;
    if (context->GetGraphicsState()->HasCurrentPoint())
    {
        startPoint = context->GetGraphicsState()->CurrentPoint(context, "arcn");
    }
    Point startPointInDeviceCoords = Transform(startPoint, context->GetGraphicsState()->Ctm(), context, "arcn");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arcn: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> angle2Object = context->GetOperandStack()->Pop();
    float angle2 = AsReal(angle2Object.get(), context, "arcn");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arcn: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> angle1Object = context->GetOperandStack()->Pop();
    float angle1 = AsReal(angle1Object.get(), context, "arcn");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arcn: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> robject = context->GetOperandStack()->Pop();
    float radius = AsReal(robject.get(), context, "arcn");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arcn: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> yobject = context->GetOperandStack()->Pop();
    float y = AsReal(yobject.get(), context, "arcn");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arcn: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> xobject = context->GetOperandStack()->Pop();
    float x = AsReal(xobject.get(), context, "arcn");
    Point centerPointInDeviceCoords = Transform(Point(x, y), context->GetGraphicsState()->Ctm(), context, "arcn");
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    while (angle2 > angle1)
    {
        angle2 -= 360;
    }
    currentPath->AddSegment(std::unique_ptr<PathSegment>(new Arc(startPointInDeviceCoords, centerPointInDeviceCoords, radius, angle1, angle2)));
}

void ArcT::Execute(Context* context)
{
    Point p = context->GetGraphicsState()->CurrentPoint(context, "arct");
    Point startPointInDeviceCoords = Transform(p, context->GetGraphicsState()->Ctm(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> robject = context->GetOperandStack()->Pop();
    float radius = AsReal(robject.get(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> y2object = context->GetOperandStack()->Pop();
    float y2 = AsReal(y2object.get(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> x2object = context->GetOperandStack()->Pop();
    float x2 = AsReal(x2object.get(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> y1object = context->GetOperandStack()->Pop();
    float y1 = AsReal(y1object.get(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> x1object = context->GetOperandStack()->Pop();
    float x1 = AsReal(x1object.get(), context, "arct");
    Point q(x1, y1);
    Point r(x2, y2);
    Point t0;
    Point t1;
    Point o;
    float angle1 = 0;
    float angle2 = 0;
    ComputeTangentPointsOfCircleAndTwoLines(p, q, r, radius, t0, t1, o, angle1, angle2);
    Point t0PointInDeviceCoords = Transform(t0, context->GetGraphicsState()->Ctm(), context, "arct");
    Point centerPointInDeviceCoords = Transform(o, context->GetGraphicsState()->Ctm(), context, "arct");
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    if (p != t0)
    {
        currentPath->AddSegment(std::unique_ptr<PathSegment>(new Line(startPointInDeviceCoords, t0PointInDeviceCoords)));
    }
    currentPath->AddSegment(std::unique_ptr<PathSegment>(new Arc(t0PointInDeviceCoords, centerPointInDeviceCoords, radius, angle1, angle2)));
    context->GetGraphicsState()->SetCurrentPoint(t1);
}

void ArcTo::Execute(Context* context)
{
    Point p = context->GetGraphicsState()->CurrentPoint(context, "arct");
    Point startPointInDeviceCoords = Transform(p, context->GetGraphicsState()->Ctm(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> robject = context->GetOperandStack()->Pop();
    float radius = AsReal(robject.get(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> y2object = context->GetOperandStack()->Pop();
    float y2 = AsReal(y2object.get(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> x2object = context->GetOperandStack()->Pop();
    float x2 = AsReal(x2object.get(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> y1object = context->GetOperandStack()->Pop();
    float y1 = AsReal(y1object.get(), context, "arct");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("arct: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> x1object = context->GetOperandStack()->Pop();
    float x1 = AsReal(x1object.get(), context, "arct");
    Point q(x1, y1);
    Point r(x2, y2);
    Point t0;
    Point t1;
    Point o;
    float angle1 = 0;
    float angle2 = 0;
    ComputeTangentPointsOfCircleAndTwoLines(p, q, r, radius, t0, t1, o, angle1, angle2);
    Point t0PointInDeviceCoords = Transform(t0, context->GetGraphicsState()->Ctm(), context, "arct");
    Point centerPointInDeviceCoords = Transform(o, context->GetGraphicsState()->Ctm(), context, "arct");
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    if (p != t0)
    {
        currentPath->AddSegment(std::unique_ptr<PathSegment>(new Line(startPointInDeviceCoords, t0PointInDeviceCoords)));
    }
    currentPath->AddSegment(std::unique_ptr<PathSegment>(new Arc(t0PointInDeviceCoords, centerPointInDeviceCoords, radius, angle1, angle2)));
    context->GetGraphicsState()->SetCurrentPoint(t1);
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(t0.x)));
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(t0.y)));
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(t1.x)));
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Real(t1.y)));
}

void ClosePath::Execute(Context* context)
{
    Path* currentPath = context->GetGraphicsState()->CurrentPath();
    if (currentPath->IsEmpty()) return;
    if (currentPath->IsClosed()) return;
    Point startPoint = context->GetGraphicsState()->CurrentPoint(context, "closepath");
    Point startPointInDeviceCoords = Transform(startPoint, context->GetGraphicsState()->Ctm(), context, "closepath");
    Point endPointInDeviceCoords = currentPath->Segments().front()->Start();
    currentPath->AddSegment(std::unique_ptr<PathSegment>(new Line(startPointInDeviceCoords, endPointInDeviceCoords)));
    context->GetGraphicsState()->SetCurrentPointUndefined();
    currentPath->SetClosed();
}

void Stroke::Execute(Context* context)
{
    Graphics* graphics = context->GetDevice()->GetGraphics();
    Pen pen = graphics->MakePen(context->GetGraphicsState());
    graphics->DrawPath(context->GetGraphicsState()->CurrentPath(), &pen);
    context->GetGraphicsState()->NewPath();
}

void Fill::Execute(Context* context)
{
    Graphics* graphics = context->GetDevice()->GetGraphics();
    Brush brush = graphics->MakeBrush(context->GetGraphicsState());
    graphics->FillPath(context->GetGraphicsState()->CurrentPath(), &brush);
    context->GetGraphicsState()->NewPath();
}

void Clip::Execute(Context* context)
{
    Graphics* graphics = context->GetDevice()->GetGraphics();
    graphics->SetClip(context->GetGraphicsState()->CurrentPath());
}

void SetLineWidth::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("setlinewidth: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> widthObject = context->GetOperandStack()->Pop();
    float width = AsReal(widthObject.get(), context, "setlinewidth");
    context->GetGraphicsState()->SetLineWidth(width);
}

void SetRbgColor::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("setrgbcolor: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> blueObject = context->GetOperandStack()->Pop();
    float blue = AsReal(blueObject.get(), context, "setrgbcolor");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("setrgbcolor: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> greenObject = context->GetOperandStack()->Pop();
    float green = AsReal(greenObject.get(), context, "setrgbcolor");
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("setrgbcolor: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> redObject = context->GetOperandStack()->Pop();
    float red = AsReal(redObject.get(), context, "setrgbcolor");
    context->GetGraphicsState()->SetRgbColor(red, green, blue);
}

void SetGray::Execute(Context* context)
{
    if (context->GetOperandStack()->IsEmpty())
    {
        throw std::runtime_error("setgray: stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> grayObject = context->GetOperandStack()->Pop();
    float gray = AsReal(grayObject.get(), context, "setgray");
    context->GetGraphicsState()->SetGray(gray);
}

} // ps
