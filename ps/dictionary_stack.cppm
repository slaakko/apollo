// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.dictionary_stack;

import std;
import ps.object;

export namespace ps {

class Context;

constexpr int standardDictionaryCount = 3;
constexpr int systemDictionaryIndex = 0;
constexpr int globalDictionaryIndex = 1;
constexpr int userDictionaryIndex = 2;

class DictionaryStack
{
public:
    DictionaryStack();
    inline Context* GetContext() const { return context; }
    inline void SetContext(Context* context_) { context = context_; }
    inline int Count() const noexcept { return int(dictionaries.size()); }
    void Clear(Context* context);
    Dictionary* GetDictionary(int index) const;
    void PushDictionary(std::unique_ptr<Dictionary>&& dictionary);
    void PopDictionary(Context* context);
    Dictionary* GetCurrentDictionary() const noexcept { return dictionaries.back().get(); }
    Object* Get(Object* key, Context* context) const;
    Dictionary* Where(Object* key, Context* context) const;
    void Store(Object* key, Object* value);
private:
    std::vector<std::unique_ptr<Dictionary>> dictionaries;
    Context* context;
};

} // ps
