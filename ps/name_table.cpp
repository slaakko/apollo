// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.name_table;

namespace ps {

size_t StringRepHash::operator()(const StringRep& rep) const noexcept
{
    size_t hashValue = 14695981039346656037ULL;
    for (std::uint8_t x : rep)
    {
        hashValue ^= std::hash<std::uint8_t>()(x);
    }
    return hashValue;
}

NameTable::NameTable() : nextNameId(0)
{
}

int NameTable::GetNameId(const StringRep& rep)
{
    auto it = nameTable.find(rep);
    if (it != nameTable.end())
    {
        return it->second;
    }
    int id = nextNameId++;
    nameTable[rep] = id;
    idTable[id] = rep;
    return id;
}

StringRep NameTable::GetNameStr(int id) const
{
    auto it = idTable.find(id);
    if (it != idTable.end())
    {
        return it->second;
    }
    return StringRep();
}

int NameTable::Length(int id) const
{
    auto it = idTable.find(id);
    if (it != idTable.end())
    {
        return int(it->second.length());
    }
    return 0;
}

} // ps
