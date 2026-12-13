// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.concrete_value;

import ps.context;
import ps.operand_stack;
import ps.scanner;
import ps.vm;

namespace ps {

NullValue::NullValue() : Value(ValueKind::null)
{
}

MarkValue::MarkValue() : Value(ValueKind::mark)
{
}

ArrayValue::ArrayValue(int length, Context* context) : Value(ValueKind::array), executable(false)
{
    elements.resize(length);
    for (int i = 0; i < length; ++i)
    {
        Put(i, std::unique_ptr<Object>(new Null(context->GetLocalVm()->GetNullValue())), context);
    }
}

ArrayValue::ArrayValue(std::vector<std::unique_ptr<Object>>&& elements_) : Value(ValueKind::array), executable(false)
{
    elements = std::move(elements_);
}

Object* ArrayValue::Get(int index, Context* context) const
{
    if (index >= 0 && index < Length())
    {
        return elements[index].get();
    }
    else
    {
        throw std::runtime_error("array get: range check error: " + context->GetScanner()->PositionStr());
    }
}

void ArrayValue::Put(int index, std::unique_ptr<Object>&& element, Context* context)
{
    if (index >= 0 && index < Length())
    {
        elements[index] = std::move(element);
    }
    else
    {
        throw std::runtime_error("array put: range check error: " + context->GetScanner()->PositionStr());
    }
}

void ArrayValue::GetInterval(Object* index, Object* count, Context* context)
{
    if (index->Kind() == ObjectKind::integer)
    {
        Int* i = static_cast<Int*>(index);
        int indexValue = i->GetValue();
        if (count->Kind() == ObjectKind::integer)
        {
            Int* c = static_cast<Int*>(count);
            int countValue = c->GetValue();
            if (indexValue < 0 || countValue < 0 || indexValue + countValue > Length())
            {
                throw std::runtime_error("array getinterval: range check error: " + context->GetScanner()->PositionStr());
            }
            std::vector<std::unique_ptr<Object>> subarrayElements;
            for (int k = indexValue; k < indexValue + countValue; ++k)
            {
                subarrayElements.push_back(std::unique_ptr<Object>(elements[k]->Clone()));
            }
            ArrayValue* subarrayValue = context->GetLocalVm()->MakeArrayValue(std::move(subarrayElements));
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(subarrayValue)));
        }
        else
        {
            throw std::runtime_error("array getinterval: type check error: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("array getinterval: type check error: " + context->GetScanner()->PositionStr());
    }
}

void ArrayValue::PutInterval(Object* index, Object* object2, Context* context)
{
    if (index->Kind() == ObjectKind::integer)
    {
        Int* i = static_cast<Int*>(index);
        int indexValue = i->GetValue();
        if (object2->IsArray())
        {
            Array* subarray = static_cast<Array*>(object2);
            int count = subarray->GetValue()->Length();
            if (indexValue < 0 || count < 0 || indexValue + count > Length())
            {
                throw std::runtime_error("array putinterval: range check error: " + context->GetScanner()->PositionStr());
            }
            std::vector<std::unique_ptr<Object>>::iterator it = elements.begin() + indexValue;
            for (int k = 0; k < count; ++k)
            {
                it = elements.erase(it);
            }
            it = elements.begin() + indexValue;
            for (int k = 0; k < count; ++k)
            {
                it = elements.insert(it, std::unique_ptr<Object>(subarray->GetValue()->Get(k, context)->Clone()));
                ++it;
            }
        }
        else
        {
            throw std::runtime_error("array putinterval: type check error: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("array putinterval: type check error: " + context->GetScanner()->PositionStr());
    }
}

void ArrayValue::Copy(Array* array2, Context* context)
{
    if (Length() > array2->GetValue()->Length())
    {
        throw std::runtime_error("array copy: range check error: " + context->GetScanner()->PositionStr());
    }
    std::vector<std::unique_ptr<Object>> subarrayElements;
    for (int i = 0; i < Length(); ++i)
    {
        subarrayElements.push_back(std::unique_ptr<Object>(Get(i, context)->Clone()));
        array2->GetValue()->Put(i, std::unique_ptr<Object>(Get(i, context)->Clone()), context);
    }
    ArrayValue* subarrayValue = context->GetLocalVm()->MakeArrayValue(std::move(subarrayElements));
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new Array(subarrayValue)));
}

StringValue::StringValue(int length) : Value(ValueKind::string), rep()
{
    for (int i = 0; i < length; ++i)
    {
        elements.push_back(std::unique_ptr<Object>(new Int(0)));
        rep.push_back(std::uint8_t(0));
    }
}

StringValue::StringValue(const StringRep& rep_) : Value(ValueKind::string), rep(rep_)
{
    for (std::uint8_t byte : rep)
    {
        elements.push_back(std::unique_ptr<Object>(new Int(byte)));
    }
}

Object* StringValue::Get(int index, Context* context) const
{
    if (index >= 0 && index < Length())
    {
        return elements[index].get();
    }
    else
    {
        throw std::runtime_error("string get: range check error: " + context->GetScanner()->PositionStr());
    }
}

void StringValue::Put(int index, std::unique_ptr<Object>&& element, Context* context)
{
    if (index >= 0 && index < Length())
    {
        if (element->IsInteger())
        {
            Int* i = static_cast<Int*>(element.get());
            if (i->GetValue() >= 0 && i->GetValue() < 256)
            {
                elements[index] = std::move(element);
                rep[index] = std::uint8_t(i->GetValue());
            }
            else
            {
                throw std::runtime_error("string put: range check error: " + context->GetScanner()->PositionStr());
            }
        }
        else
        {
            throw std::runtime_error("string put: type check error: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("string put: range check error: " + context->GetScanner()->PositionStr());
    }
}

void StringValue::GetInterval(Object* index, Object* count, Context* context)
{
    if (index->Kind() == ObjectKind::integer)
    {
        Int* i = static_cast<Int*>(index);
        int indexValue = i->GetValue();
        if (count->Kind() == ObjectKind::integer)
        {
            Int* c = static_cast<Int*>(count);
            int countValue = c->GetValue();
            if (indexValue < 0 || countValue < 0 || indexValue + countValue > Length())
            {
                throw std::runtime_error("string getinterval: range check error: " + context->GetScanner()->PositionStr());
            }
            StringValue* substringValue = context->GetLocalVm()->MakeStringValue(rep.substr(indexValue, countValue));
            context->GetOperandStack()->Push(std::unique_ptr<Object>(new String(substringValue)));
        }
        else
        {
            throw std::runtime_error("string getinterval: type check error: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("string getinterval: type check error: " + context->GetScanner()->PositionStr());
    }
}

void StringValue::PutInterval(Object* index, Object* object2, Context* context)
{
    if (index->Kind() == ObjectKind::integer)
    {
        Int* i = static_cast<Int*>(index);
        int indexValue = i->GetValue();
        if (object2->IsString())
        {
            String* substring = static_cast<String*>(object2);
            int count = substring->GetValue()->Length();
            if (indexValue < 0 || count < 0 || indexValue + count > Length())
            {
                throw std::runtime_error("string putinterval: range check error: " + context->GetScanner()->PositionStr());
            }
            std::vector<std::unique_ptr<Object>>::iterator it = elements.begin() + indexValue;
            StringRep::iterator repIt = rep.begin() + indexValue;
            for (int k = 0; k < count; ++k)
            {
                it = elements.erase(it);
                repIt = rep.erase(repIt);
            }
            it = elements.begin() + indexValue;
            repIt = rep.begin() + indexValue;
            for (int k = 0; k < count; ++k)
            {
                it = elements.insert(it, std::unique_ptr<Object>(substring->GetValue()->Get(k, context)->Clone()));
                ++it;
                repIt = rep.insert(repIt, substring->GetValue()->Rep()[k]);
                ++repIt;
            }
        }
        else
        {
            throw std::runtime_error("string putinterval: type check error: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("string putinterval: type check error: " + context->GetScanner()->PositionStr());
    }
}

void StringValue::Copy(String* string2, Context* context)
{
    if (Length() > string2->GetValue()->Length())
    {
        throw std::runtime_error("string copy: range check error: " + context->GetScanner()->PositionStr());
    }
    StringRep substrRep;
    for (int i = 0; i < Length(); ++i)
    {
        substrRep.push_back(rep[i]);
        string2->GetValue()->Put(i, std::unique_ptr<Object>(Get(i, context)->Clone()), context);
    }
    StringValue* substringValue = context->GetLocalVm()->MakeStringValue(substrRep);
    context->GetOperandStack()->Push(std::unique_ptr<Object>(new String(substringValue)));
}

bool Less(StringValue* left, StringValue* right, Context* context, const std::string& opName)
{
    int leftLength = left->Length();
    int rightLength = right->Length();
    int commonLength = std::min(leftLength, rightLength);
    for (int i = 0; i < commonLength; ++i)
    {
        Object* l = left->Get(i, context);
        Object* r = right->Get(i, context);
        if (l->IsInteger() && r->IsInteger())
        {
            Int* li = static_cast<Int*>(l);
            Int* ri = static_cast<Int*>(r);
            if (li->GetValue() < ri->GetValue()) return true;
            if (li->GetValue() > ri->GetValue()) return false;
        }
        else
        {
            throw std::runtime_error("string " + opName + ": type check error : " + context->GetScanner()->PositionStr());
        }
    }
    if (leftLength < rightLength) return true;
    return false;
}

DictionaryValue::DictionaryValue() : Value(ValueKind::dictionary), readOnly(false)
{
}

void DictionaryValue::Def(std::unique_ptr<Object>&& key, std::unique_ptr<Object>&& value, Context* context)
{
    if (ReadOnly())
    {
        throw std::runtime_error("dictionary def: '" + GetName() + "' is read-only: " + context->GetScanner()->PositionStr());
    }
    if (key->IsName())
    {
        Name* name = static_cast<Name*>(key.get());
        std::list<std::pair<std::unique_ptr<Object>, std::unique_ptr<Object>>>::iterator nameIt;
        auto it = nameMap.find(name->Id());
        if (it != nameMap.end())
        {
            nameIt = it->second;
            *nameIt = std::make_pair(std::move(key), std::move(value));
        }
        else
        {
            keyValuePairs.push_back(std::make_pair(std::move(key), std::move(value)));
            nameIt = keyValuePairs.end();
            --nameIt;
        }
        nameMap[name->Id()] = nameIt;
        if (nameIt->second->IsOperator())
        {
            Operator* op = static_cast<Operator*>(nameIt->second.get());
            op->SetId(name->Id());
        }
    }
    else
    {
        for (auto& pair : keyValuePairs)
        {
            if (ObjectsEqual(pair.first.get(), key.get(), context))
            {
                pair.first = std::move(key);
                pair.second = std::move(value);
                return;
            }
        }
        keyValuePairs.push_back(std::make_pair(std::move(key), std::move(value)));
    }
}

void DictionaryValue::Undef(Object* key, Context* context)
{
    if (key->IsName())
    {
        Name* name = static_cast<Name*>(key);
        auto it = nameMap.find(name->Id());
        if (it != nameMap.end())
        {
            keyValuePairs.erase(it->second);
            nameMap.erase(it->first);
        }
    }
    else
    {
        for (auto it = keyValuePairs.begin(); it != keyValuePairs.end(); ++it)
        {
            if (ObjectsEqual(it->first.get(), key, context))
            {
                keyValuePairs.erase(it);
                break;
            }
        }
    }
}

Object* DictionaryValue::Get(Object* key, Context* context) const
{
    if (key->IsName())
    {
        Name* name = static_cast<Name*>(key);
        auto it = nameMap.find(name->Id());
        if (it != nameMap.end())
        {
            Object* value = it->second->second.get();
            return value;
        }
    }
    else
    {
        for (auto& pair : keyValuePairs)
        {
            if (ObjectsEqual(pair.first.get(), key, context))
            {
                return pair.second.get();
            }
        }
    }
    return nullptr;
}

void DictionaryValue::Put(std::unique_ptr<Object>&& key, std::unique_ptr<Object>&& element, Context* context)
{
    Def(std::move(key), std::move(element), context);
}

bool DictionaryValue::Store(Object* key, std::unique_ptr<Object>&& value, Context* context)
{
    if (key->IsName())
    {
        Name* name = static_cast<Name*>(key);
        auto it = nameMap.find(name->Id());
        if (it != nameMap.end())
        {
            if (ReadOnly())
            {
                throw std::runtime_error("dictionary store: '" + GetName() + "' is read-only: " + context->GetScanner()->PositionStr());
            }
            it->second->second = std::move(value);
            return true;
        }
    }
    else
    {
        for (auto& pair : keyValuePairs)
        {
            if (ObjectsEqual(pair.first.get(), key, context))
            {
                if (ReadOnly())
                {
                    throw std::runtime_error("dictionary store: '" + GetName() + "' is read-only: " + context->GetScanner()->PositionStr());
                }
                pair.second = std::move(value);
                return true;
            }
        }
    }
    return false;
}

void DictionaryValue::Add(std::unique_ptr<Object>&& key, std::unique_ptr<Object>&& value, Context* context)
{
    if (ReadOnly())
    {
        throw std::runtime_error("dictionary def: '" + GetName() + "' is read-only: " + context->GetScanner()->PositionStr());
    }
    keyValuePairs.push_back(std::make_pair(std::move(key), std::move(value)));
    if (key->IsName())
    {
        Name* name = static_cast<Name*>(key.get());
        std::list<std::pair<std::unique_ptr<Object>, std::unique_ptr<Object>>>::iterator nameIt = keyValuePairs.end();
        --nameIt;
        nameMap[name->Id()] = nameIt;
    }
}

} // ps
