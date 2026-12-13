// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.value;

import std;

export namespace ps {

using StringRep = std::basic_string<std::uint8_t>;

StringRep MakeStringRep(const std::string& s);

std::string MakeString(const StringRep& rep);

enum class ValueKind
{
    null, mark, array, string, dictionary
};

class Value
{
public:
    Value(ValueKind kind_);
    virtual ~Value();
private:
    ValueKind kind;
};

} // ps
