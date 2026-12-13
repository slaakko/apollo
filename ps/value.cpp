// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.value;

import util;

namespace ps {

StringRep MakeStringRep(const std::string& s)
{
    StringRep rep;
    for (char c : s)
    {
        rep.append(1, std::uint8_t(c));
    }
    return rep;
}

std::string MakeString(const StringRep& rep)
{
    std::string s;
    for (std::uint8_t x : rep)
    {
        s.append(util::CharStr(char(x)));
    }
    return s;
}

Value::Value(ValueKind kind_) : kind(kind_)
{
}

Value::~Value()
{
}

} // ps
