// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.vm;

namespace ps {

LocalVm::LocalVm() : context(nullptr)
{
}

LocalVm::~LocalVm()
{
    for (Value* value : values)
    {
        delete value;
    }
}

ArrayValue* LocalVm::MakeArrayValue(int length)
{
    ArrayValue* arrayValue = new ArrayValue(length, context);
    values.push_back(arrayValue);
    return arrayValue;
}

ArrayValue* LocalVm::MakeArrayValue(std::vector<std::unique_ptr<Object>>&& elements)
{
    ArrayValue* arrayValue = new ArrayValue(std::move(elements));
    values.push_back(arrayValue);
    return arrayValue;
}

StringValue* LocalVm::MakeStringValue(int length)
{
    StringValue* stringValue = new StringValue(length);
    values.push_back(stringValue);
    return stringValue;
}

StringValue* LocalVm::MakeStringValue(const StringRep& rep)
{
    StringValue* stringValue = new StringValue(rep);
    values.push_back(stringValue);
    return stringValue;
}

DictionaryValue* LocalVm::MakeDictionaryValue()
{
    DictionaryValue* dictionaryValue = new DictionaryValue();
    values.push_back(dictionaryValue);
    return dictionaryValue;
}

} // ps
