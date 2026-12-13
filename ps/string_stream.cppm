// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.string_stream;

import std;
import ps.stream;
import ps.value;

export namespace ps {

class StringStream : public Stream
{
public:
    StringStream(const StringRep& str_);
    std::uint8_t GetByte() override;
    bool Eof() noexcept override;
    std::string Name() const override { return "<string_stream>"; }
    StringRep Post() const;
private:
    StringRep str;
    int pos;
};

} // ps
