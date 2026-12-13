// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.object;

import ps.concrete_value;
import ps.context;
import ps.dictionary_stack;
import ps.name_table;
import ps.operand_stack;
import ps.scanner;
import ps.vm;

namespace ps {

std::string ObjectKindStr(ObjectKind kind)
{
    switch (kind)
    {
        case ObjectKind::none: return "<none>";
        case ObjectKind::boolean: return "boolean";
        case ObjectKind::integer: return "integer";
        case ObjectKind::real: return "real";
        case ObjectKind::name: return "name";
        case ObjectKind::null: return "null";
        case ObjectKind::mark: return "mark";
        case ObjectKind::op: return "operator";
        case ObjectKind::fontID: return "fontID";
        case ObjectKind::array: return "array";
        case ObjectKind::string: return "string";
        case ObjectKind::dictionary: return "dictionary";
        case ObjectKind::file: return "file";
        case ObjectKind::save: return "save";
    }
    return "<object>";
}

ObjectKind CommonKind(ObjectKind leftKind, ObjectKind rightKind) noexcept
{
    if (leftKind == rightKind) return leftKind;
    switch (leftKind)
    {
        case ObjectKind::integer:
        {
            switch (rightKind)
            {
                case ObjectKind::real:
                {
                    return ObjectKind::real;
                }
            }
            break;
        }
        case ObjectKind::real:
        {
            switch (rightKind)
            {
                case ObjectKind::integer:
                {
                    return ObjectKind::real;
                }
            }
            break;
        }
        case ObjectKind::name:
        {
            switch (rightKind)
            {
                case ObjectKind::string:
                {
                    return ObjectKind::string;
                }
            }
            break;
        }
        case ObjectKind::string:
        {
            switch (rightKind)
            {
                case ObjectKind::name:
                {
                    return ObjectKind::string;
                }
            }
            break;
        }
    }
    return ObjectKind::none;
}

Object::Object(ObjectKind kind_) noexcept : kind(kind_)
{
}

Object::~Object()
{
}

void Object::Execute(Context* context)
{
    context->GetOperandStack()->Push(std::unique_ptr<Object>(Clone()));
}

Object* Object::Get(Object* index, Context* context) const 
{
    throw std::runtime_error("get: type check error: " + context->GetScanner()->PositionStr());
}

void Object::Put(std::unique_ptr<Object>&& indexOrKey, std::unique_ptr<Object>&& object, Context* context)
{
    throw std::runtime_error("put: type check error: " + context->GetScanner()->PositionStr());
}

void Object::GetType(Context* context) 
{
    switch (kind)
    {
        case ObjectKind::boolean:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("booleantype")), context)));
            break;
        }
        case ObjectKind::integer:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("integertype")), context)));
            break;
        }
        case ObjectKind::real:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("realtype")), context)));
            break;
        }
        case ObjectKind::name:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("nametype")), context)));
            break;
        }
        case ObjectKind::null:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("nulltype")), context)));
            break;
        }
        case ObjectKind::mark:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("marktype")), context)));
            break;
        }
        case ObjectKind::op:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("operatortype")), context)));
            break;
        }
        case ObjectKind::fontID:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("fonttype")), context)));
            break;
        }
        case ObjectKind::array:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("arraytype")), context)));
            break;
        }
        case ObjectKind::string:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("stringtype")), context)));
            break;
        }
        case ObjectKind::dictionary:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("dicttype")), context)));
            break;
        }
        case ObjectKind::file:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("filetype")), context)));
            break;
        }
        case ObjectKind::save:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("savetype")), context)));
            break;
        }
        default:
        {
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Name(context->GetNameTable()->GetNameId(MakeStringRep("<none>")), context)));
            break;
        }
    }
}

Bool::Bool() noexcept : Object(ObjectKind::boolean), value(false)
{
}

Bool::Bool(bool value_) noexcept : Object(ObjectKind::boolean), value(value_)
{
}

Object* Bool::Clone()
{
    return new Bool(value);
}

Int::Int() noexcept : Object(ObjectKind::integer), value(0)
{
}

Int::Int(int value_) noexcept : Object(ObjectKind::integer), value(value_)
{
}

Object* Int::Clone()
{
    return new Int(value);
}

Object* Int::ConvertTo(ObjectKind kind, Context* context)
{
    if (kind == ObjectKind::real)
    {
        return new Real(float(value));
    }
    return nullptr;
}

Real::Real() noexcept : Object(ObjectKind::real), value(0.0f)
{
}

Real::Real(float value_) noexcept : Object(ObjectKind::real), value(value_)
{
}

Object* Real::Clone()
{
    return new Real(value);
}

Name::Name(int id_, Context* context) : Object(ObjectKind::name), id(id_), isLiteral(false), rep(context->GetNameTable()->GetNameStr(id))
{
}

Name::Name(int id_, const StringRep& rep_) noexcept : Object(ObjectKind::name), id(id_), isLiteral(false), rep(rep_)
{
}

Object* Name::Clone()
{
    return new Name(id, rep);
}

Object* Name::ConvertTo(ObjectKind kind, Context* context)
{
    if (kind == ObjectKind::string)
    {
        StringRep rep = context->GetNameTable()->GetNameStr(id);
        if (!rep.empty())
        {
            StringValue* stringValue = context->GetLocalVm()->MakeStringValue(rep);
            return new String(stringValue);
        }
    }
    return nullptr;
}

void Name::Execute(Context* context)
{
    Object* object = context->GetDictionaryStack()->Get(this, context);
    object->Execute(context);
}

std::string Name::ToString(Context* context) const
{
    StringRep rep = context->GetNameTable()->GetNameStr(id);
    return MakeString(rep);
}

bool Name::IsEndProc(Context* context) const noexcept
{
    if (isLiteral) return false;
    int endProcNameId = context->GetNameTable()->GetNameId(StringRep(1, '}'));
    return id == endProcNameId;
}

Null::Null(NullValue* value_) noexcept : Object(ObjectKind::null), value(value_)
{
}

Object* Null::Clone() 
{
    return new Null(value);
}

Mark::Mark(MarkValue* value_) noexcept : Object(ObjectKind::mark), value(value_)
{
}

Object* Mark::Clone() 
{
    return new Mark(value);
}

Operator::Operator() : Object(ObjectKind::op), id(-1)
{
}

std::string Operator::ToString(Context* context) const
{
    return "operator[" + MakeString(context->GetNameTable()->GetNameStr(id)) + "]";
}

Array::Array(ArrayValue* value_) : Object(ObjectKind::array), value(value_)
{
}

Object* Array::Clone() 
{
    return new Array(value);
}

void Array::Execute(Context* context)
{
    ArrayValue* v = value;
    if (v->IsExecutable())
    {
        int length = v->Length();
        for (int i = 0; i < length; ++i)
        {
            Object* element = v->Get(i, context);
            element->Execute(context);
        }
    }
    else
    {
        Object::Execute(context);
    }
}

Object* Array::Get(Object* index, Context* context) const 
{
    if (index->IsInteger())
    {
        Int* i = static_cast<Int*>(index);
        return value->Get(i->GetValue(), context);
    }
    else
    {
        throw std::runtime_error("array get: type check error: " + context->GetScanner()->PositionStr());
    }
}

void Array::Put(std::unique_ptr<Object>&& indexOrKey, std::unique_ptr<Object>&& object, Context* context)
{
    if (indexOrKey->IsInteger())
    {
        Int* i = static_cast<Int*>(indexOrKey.get());
        int index = i->GetValue();
        value->Put(index, std::move(object), context);
    }
    else
    {
        throw std::runtime_error("array put: type check error: " + context->GetScanner()->PositionStr());
    }
}

String::String(StringValue* value_) : Object(ObjectKind::string), value(value_)
{
}

Object* String::Clone()
{
    return new String(value);
}

Object* String::Get(Object* index, Context* context) const
{
    if (index->IsInteger())
    {
        Int* i = static_cast<Int*>(index);
        return value->Get(i->GetValue(), context);
    }
    else
    {
        throw std::runtime_error("string get: type check error: " + context->GetScanner()->PositionStr());
    }
}

void String::Put(std::unique_ptr<Object>&& indexOrKey, std::unique_ptr<Object>&& object, Context* context)
{
    if (indexOrKey->IsInteger())
    {
        Int* i = static_cast<Int*>(indexOrKey.get());
        return value->Put(i->GetValue(), std::move(object), context);
    }
    else
    {
        throw std::runtime_error("string put: type check error: " + context->GetScanner()->PositionStr());
    }
}

Dictionary::Dictionary(DictionaryValue* value_) : Object(ObjectKind::dictionary), value(value_)
{
}

Object* Dictionary::Clone()
{
    return new Dictionary(GetValue());
}

Object* Dictionary::Get(Object* key, Context* context) const
{
    return value->Get(key, context);
}

void Dictionary::Put(std::unique_ptr<Object>&& indexOrKey, std::unique_ptr<Object>&& object, Context* context)
{
    value->Put(std::move(indexOrKey), std::move(object), context);
}

File::File(FileValue* value_) : Object(ObjectKind::file), value(value_)
{
}

Object* File::Clone()
{
    return new File(value);
}

bool ObjectsEqual(Object* left, Object* right, Context* context) 
{
    std::unique_ptr<Object> leftConvertedObject;
    std::unique_ptr<Object> rightConvertedObject;
    ObjectKind kind = CommonKind(left->Kind(), right->Kind());
    if (kind == ObjectKind::none)
    {
        return false;
    }
    if (left->Kind() != kind)
    {
        leftConvertedObject.reset(left->ConvertTo(kind, context));
        left = leftConvertedObject.get();
    }
    if (right->Kind() != kind)
    {
        rightConvertedObject.reset(right->ConvertTo(kind, context));
        right = rightConvertedObject.get();
    }
    if (!left || !right)
    {
        return false;
    }
    switch (kind)
    {
        case ObjectKind::boolean:
        {
            Bool* leftBool = static_cast<Bool*>(left);
            Bool* rightBool = static_cast<Bool*>(right);
            return leftBool->GetValue() == rightBool->GetValue();
        }
        case ObjectKind::integer:
        {
            Int* leftInt = static_cast<Int*>(left);
            Int* rightInt = static_cast<Int*>(right);
            return leftInt->GetValue() == rightInt->GetValue();
        }
        case ObjectKind::real:
        {
            Real* leftReal = static_cast<Real*>(left);
            Real* rightReal = static_cast<Real*>(right);
            return leftReal->GetValue() == rightReal->GetValue();
        }
        case ObjectKind::name:
        {
            Name* leftName = static_cast<Name*>(left);
            Name* rightName = static_cast<Name*>(right);
            return leftName->Id() == rightName->Id();
        }
        case ObjectKind::null:
        {
            return true;
        }
        case ObjectKind::mark:
        {
            return true;
        }
        case ObjectKind::op:
        {
            Operator* leftOp = static_cast<Operator*>(left);
            Operator* rightOp = static_cast<Operator*>(right);
            return leftOp->Id() == rightOp->Id();
        }
        case ObjectKind::fontID:
        {
            // todo
            return false;
        }
        case ObjectKind::array:
        {
            Array* leftArray = static_cast<Array*>(left);
            Array* rightArray = static_cast<Array*>(right);
            return leftArray->GetValue() == rightArray->GetValue();
        }
        case ObjectKind::string:
        {
            String* leftString = static_cast<String*>(left);
            StringValue* leftStringValue = leftString->GetValue();
            String* rightString = static_cast<String*>(right);
            StringValue* rightStringValue = rightString->GetValue();
            return leftStringValue->Rep() == rightStringValue->Rep();
        }
        case ObjectKind::dictionary:
        {
            Dictionary* leftDictionary = static_cast<Dictionary*>(left);
            Dictionary* rightDictionary = static_cast<Dictionary*>(right);
            return leftDictionary->GetValue() == rightDictionary->GetValue();
        }
        case ObjectKind::file:
        {
            File* leftFile = static_cast<File*>(left);
            File* rightFile = static_cast<File*>(right);
            return leftFile->GetValue() == rightFile->GetValue();
        }
    }
    return false;
}

Save::Save(int index_) : Object(ObjectKind::save), index(index_)
{
}

Object* Save::Clone()
{
    return new Save(index);
}

} // ps
