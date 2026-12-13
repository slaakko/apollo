// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.stream;

import std;

export namespace ps {

class Stream
{
public:
    Stream();
    virtual ~Stream();
    virtual std::uint8_t GetByte() = 0;
    virtual bool Eof() noexcept = 0;
    virtual std::string Name() const = 0;
};

} // ps
