// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.vm;

import std;
import ps.concrete_value;
import ps.object;
import ps.value;

export namespace ps {

class Context;

class LocalVm
{
public:
    LocalVm();
    ~LocalVm();
    inline void SetContext(Context* context_) noexcept { context = context_; }
    inline Context* GetContext() const noexcept { return context; }
    inline NullValue* GetNullValue() noexcept { return &nullValue; }
    inline MarkValue* GetMarkValue() noexcept { return &markValue; }
    ArrayValue* MakeArrayValue(int length);
    ArrayValue* MakeArrayValue(std::vector<std::unique_ptr<Object>>&& elements);
    StringValue* MakeStringValue(int length);
    StringValue* MakeStringValue(const StringRep& rep);
    DictionaryValue* MakeDictionaryValue();
private:
    Context* context;
    NullValue nullValue;
    MarkValue markValue;
    std::vector<Value*> values;
};

} // ps
