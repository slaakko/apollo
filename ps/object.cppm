// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.object;

import std;
import ps.value;

export namespace ps {

class Context;

enum class ObjectKind
{
    none, boolean, integer, real, name, null, mark, op, fontID,
    array, string, dictionary, file, save
};

ObjectKind CommonKind(ObjectKind leftKind, ObjectKind rightKind) noexcept;

std::string ObjectKindStr(ObjectKind kind);

class Object
{
public:
    Object(ObjectKind kind_) noexcept;
    virtual ~Object();
    virtual Object* Clone() = 0;
    virtual Object* ConvertTo(ObjectKind kind, Context* context) { return nullptr; }
    virtual void Execute(Context* context);
    virtual std::string ToString(Context* context) const = 0;
    inline ObjectKind Kind() const noexcept { return kind; }
    inline std::string KindStr() const { return ObjectKindStr(kind); }
    virtual bool IsEndProc(Context* context) const noexcept { return false; }
    virtual Object* Get(Object* index, Context* context) const;
    virtual void Put(std::unique_ptr<Object>&& indexOrKey, std::unique_ptr<Object>&& object, Context* context);
    void GetType(Context* context);
    inline bool IsBoolean() const noexcept { return kind == ObjectKind::boolean; }
    inline bool IsInteger() const noexcept { return kind == ObjectKind::integer; }
    inline bool IsReal() const noexcept { return kind == ObjectKind::real; }
    inline bool IsName() const noexcept { return kind == ObjectKind::name; }
    inline bool IsNull() const noexcept { return kind == ObjectKind::null; }
    inline bool IsMark() const noexcept { return kind == ObjectKind::mark; }
    inline bool IsOperator() const noexcept { return kind == ObjectKind::op; }
    inline bool IsFontID() const noexcept { return kind == ObjectKind::fontID; }
    inline bool IsArray() const noexcept { return kind == ObjectKind::array; }
    inline bool IsString() const noexcept { return kind == ObjectKind::string; }
    inline bool IsDictionary() const noexcept { return kind == ObjectKind::dictionary; }
    inline bool IsFile() const noexcept { return kind == ObjectKind::file; }
    inline bool IsSave() const noexcept { return kind == ObjectKind::save; }
    virtual bool IsLiteral() const noexcept { return true; }

private:
    ObjectKind kind;
};

class Bool : public Object
{
public:
    Bool() noexcept;
    Bool(bool value_) noexcept;
    Object* Clone() override;
    std::string ToString(Context* context) const override { return std::to_string(value); }
    inline bool GetValue() const noexcept { return value; }
private:
    bool value;
};

class Int : public Object
{
public:
    Int() noexcept;
    Int(int value_)  noexcept;
    Object* Clone() override;
    Object* ConvertTo(ObjectKind kind, Context* context) override;
    std::string ToString(Context* context) const override { return std::to_string(value); }
    inline int GetValue() const noexcept { return value; }
private:
    int value;
};


class Real : public Object
{
public:
    Real() noexcept;
    Real(float value_) noexcept;
    Object* Clone() override;
    std::string ToString(Context* context) const override { return std::to_string(value); }
    inline float GetValue() const noexcept { return value; }
private:
    float value;
};

class Name : public Object
{
public:
    Name(int id_, Context* context);
    Name(int id_, const StringRep& rep_) noexcept;
    Object* Clone() override;
    Object* ConvertTo(ObjectKind kind, Context* context) override;
    void Execute(Context* context) override;
    std::string ToString(Context* context) const override;
    inline int Id() const noexcept { return id; }
    bool IsLiteral() const noexcept override { return isLiteral; }
    void SetLiteral() noexcept { isLiteral = true; }
    bool IsEndProc(Context* context) const noexcept override;
    const StringRep& Rep() const noexcept { return rep; }
private:
    int id;
    StringRep rep;
    bool isLiteral;
};

class NullValue;

class Null : public Object
{
public:
    Null(NullValue* value_) noexcept;
    inline NullValue* GetValue() const noexcept { return value; }
    Object* Clone() override;
    std::string ToString(Context* context) const override { return "<null>"; }
private:
    NullValue* value;
};

class MarkValue;

class Mark : public Object
{
public:
    Mark(MarkValue* value_) noexcept;
    inline MarkValue* GetValue() const noexcept { return value; }
    Object* Clone() override;
    std::string ToString(Context* context) const override { return "<mark>"; }
private:
    MarkValue* value;
};

class Operator : public Object
{
public:
    Operator();
    inline void SetId(int id_) noexcept { id = id_; }
    inline int Id() const noexcept { return id; }
    Object* Clone() override { return this; }
    std::string ToString(Context* context) const override;
private:
    int id;
};

class ArrayValue;

class Array : public Object
{
public:
    Array(ArrayValue* value_);
    inline ArrayValue* GetValue() const noexcept { return value; }
    Object* Clone() override;
    std::string ToString(Context* context) const override { return "<array>"; }
    void Execute(Context* context) override;
    Object* Get(Object* index, Context* context) const override;
    void Put(std::unique_ptr<Object>&& indexOrKey, std::unique_ptr<Object>&& object, Context* context) override;
private:
    ArrayValue* value;
};

class StringValue;

class String : public Object
{
public:
    String(StringValue* value_);
    inline StringValue* GetValue() const noexcept { return value; }
    Object* Clone() override;
    std::string ToString(Context* context) const override { return "<string>"; }
    Object* Get(Object* index, Context* context) const override;
    void Put(std::unique_ptr<Object>&& indexOrKey, std::unique_ptr<Object>&& object, Context* context) override;
private:
    StringValue* value;
};

class DictionaryValue;

class Dictionary : public Object
{
public:
    Dictionary(DictionaryValue* value_);
    inline DictionaryValue* GetValue() const noexcept { return value; }
    Object* Clone() override;
    std::string ToString(Context* context) const override { return "<dictionary>"; }
    Object* Get(Object* key, Context* context) const override;
    void Put(std::unique_ptr<Object>&& indexOrKey, std::unique_ptr<Object>&& object, Context* context) override;
private:
    DictionaryValue* value;
};

class FileValue;

class File : public Object
{
public:
    File(FileValue* value_);
    inline FileValue* GetValue() const noexcept { return value; }
    Object* Clone() override;
    std::string ToString(Context* context) const override { return "<file>"; }
private:
    FileValue* value;
};

class Save : public Object
{
public:
    Save(int index_);
    inline int GetIndex() const { return index; }
    Object* Clone() override;
    std::string ToString(Context* context) const override { return "<save>"; }
private:
    int index;
};

bool ObjectsEqual(Object* left, Object* right, Context* context);

} // ps
