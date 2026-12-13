// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.string_stream;

namespace ps {

StringStream::StringStream(const StringRep& str_) : str(str_), pos(0)
{
}

std::uint8_t StringStream::GetByte()
{
    return str[pos++];
}

bool StringStream::Eof() noexcept
{
    return pos >= str.length();
}

StringRep StringStream::Post() const
{
    return str.substr(pos);
}

} // ps
