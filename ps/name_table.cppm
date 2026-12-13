// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.name_table;

import std;
import ps.value;

export namespace ps {

struct StringRepHash
{
    size_t operator()(const StringRep& rep) const noexcept;
};

class NameTable
{
public:
    NameTable();
    int GetNameId(const StringRep& rep);
    StringRep GetNameStr(int id) const;
    int Length(int id) const;
private:
    int nextNameId;
    std::unordered_map<StringRep, int, StringRepHash> nameTable;
    std::unordered_map<int, StringRep> idTable;
};

} // ps
