// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.scanner;

import std;
import ps.context;
import ps.object;
import ps.stream;
import ps.token;

export namespace ps {

class Scanner
{
public:
    Scanner();
    void SetStream(Stream* stream_);
    void SetContext(Context* context_);
    std::unique_ptr<Object> GetObject();
    Token GetToken();
    std::string PositionStr();
private:
    Stream* stream;
    Context* context;
    bool buffered;
    std::uint8_t bufferedByte;
    int state;
    Lexeme lexeme;
    int parens;
    std::uint8_t octal;
    std::uint8_t hex0;
    std::uint8_t hex1;
    std::uint8_t ascii85_0;
    std::uint8_t ascii85_1;
    std::uint8_t ascii85_2;
    std::uint8_t ascii85_3;
    std::uint8_t ascii85_4;
    int base;
    int rnumber;
    int line;
    int column;
    int eolState;
    std::uint8_t GetByte();
    void HandleEol(std::uint8_t byte);
    bool Eof() const noexcept;
    void PutBackByte(std::uint8_t byte);
    void EmitAscii85Group(int padding);
};

} // ps
