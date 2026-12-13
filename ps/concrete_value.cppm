// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.concrete_value;

import std;
import ps.object;
import ps.value;

export namespace ps {

class NullValue : public Value
{
public:
    NullValue();
};

class MarkValue : public Value
{
public:
    MarkValue();
};

class ArrayValue : public Value
{
public:
    ArrayValue(int length, Context* context);
    ArrayValue(std::vector<std::unique_ptr<Object>>&& elements_);
    inline bool IsExecutable() const noexcept { return executable; }
    inline void SetExecutable() noexcept { executable = true; }
    inline int Length() const noexcept { return int(elements.size()); }
    Object* Get(int index, Context* context) const;
    void Put(int index, std::unique_ptr<Object>&& element, Context* context);
    void GetInterval(Object* index, Object* count, Context* context);
    void PutInterval(Object* index, Object* object2, Context* context);
    void Copy(Array* array2, Context* context);
private:
    std::vector<std::unique_ptr<Object>> elements;
    bool executable;
};

class StringValue : public Value
{
public:
    StringValue(int length);
    StringValue(const StringRep& rep_);
    const StringRep& Rep() const noexcept { return rep; }
    inline int Length() const noexcept { return int(elements.size()); }
    Object* Get(int index, Context* context) const;
    void Put(int index, std::unique_ptr<Object>&& element, Context* context);
    void GetInterval(Object* index, Object* count, Context* context);
    void PutInterval(Object* index, Object* object2, Context* context);
    void Copy(String* string2, Context* context);
private:
    StringRep rep;
    std::vector<std::unique_ptr<Object>> elements;
};

bool Less(StringValue* left, StringValue* right, Context* context, const std::string& opName);

class DictionaryValue : public Value
{
public:
    DictionaryValue();
    void Def(std::unique_ptr<Object>&& key, std::unique_ptr<Object>&& value, Context* context);
    void Undef(Object* key, Context* context);
    inline int Length() const noexcept { return int(keyValuePairs.size()); }
    Object* Get(Object* key, Context* context) const;
    void Put(std::unique_ptr<Object>&& key, std::unique_ptr<Object>&& element, Context* context);
    bool Store(Object* key, std::unique_ptr<Object>&& element, Context* context);
    void Add(std::unique_ptr<Object>&& key, std::unique_ptr<Object>&& value, Context* context);
    inline bool ReadOnly() const noexcept { return readOnly; }
    inline void SetReadOnly() noexcept { readOnly = true; }
    void SetName(const std::string& name_) { name = name_; }
    const std::string& GetName() const noexcept { return name; }
private:
    bool readOnly;
    std::string name;
    std::list<std::pair<std::unique_ptr<Object>, std::unique_ptr<Object>>> keyValuePairs;
    std::unordered_map<int, std::list<std::pair<std::unique_ptr<Object>, std::unique_ptr<Object>>>::iterator> nameMap;
};

} // ps
