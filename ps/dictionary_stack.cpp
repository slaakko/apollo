// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.dictionary_stack;

import ps.concrete_value;
import ps.context;
import ps.object;
import ps.scanner;

namespace ps {

DictionaryStack::DictionaryStack() : context(nullptr)
{
}

Dictionary* DictionaryStack::GetDictionary(int index) const
{
    if (index >= 0 && index < dictionaries.size())
    {
        return dictionaries[index].get();
    }
    else
    {
        throw std::runtime_error("dictionary stack get dictionary: invalid dictionary index " + std::to_string(index) + ": " + context->GetScanner()->PositionStr());
    }
}

void DictionaryStack::Clear(Context* context)
{
    while (int(dictionaries.size() > standardDictionaryCount))
    {
        PopDictionary(context);
    }
}

void DictionaryStack::PushDictionary(std::unique_ptr<Dictionary>&& dictionary)
{
    dictionaries.push_back(std::move(dictionary));
}

void DictionaryStack::PopDictionary(Context* context)
{
    if (int(dictionaries.size()) > standardDictionaryCount)
    {
        dictionaries.pop_back();
    }
    else
    {
        throw std::runtime_error("dictionary stack underflow: " + context->GetScanner()->PositionStr());
    }
}

Object* DictionaryStack::Get(Object* key, Context* context) const
{
    int n = int(dictionaries.size());
    for (int i = n - 1; i >= 0; --i)
    {
        Dictionary* dictionary = GetDictionary(i);
        Object* value = dictionary->GetValue()->Get(key, context);
        if (value) return value;
    }
    throw std::runtime_error("dictionary stack get: key '" + key->ToString(context)  + "' undefined: " + context->GetScanner()->PositionStr());
}

Dictionary* DictionaryStack::Where(Object* key, Context* context) const
{
    int n = int(dictionaries.size());
    for (int i = n - 1; i >= 0; --i)
    {
        Dictionary* dictionary = GetDictionary(i);
        Object* value = dictionary->GetValue()->Get(key, context);
        if (value) return dictionary;
    }
    return nullptr;
}

void DictionaryStack::Store(Object* key, Object* value)
{
    int n = int(dictionaries.size());
    for (int i = n - 1; i >= 0; --i)
    {
        Dictionary* dictionary = GetDictionary(i);
        if (dictionary->GetValue()->Store(key, std::unique_ptr<Object>(value->Clone()), context))
        {
            return;
        }
    }
    Dictionary* dict = GetCurrentDictionary();
    dict->GetValue()->Add(std::unique_ptr<Object>(key->Clone()), std::unique_ptr<Object>(value->Clone()), context);
}

} // ps
