// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.token;

namespace ps {

std::string TokenKindStr(TokenKind tokenKind)
{
    switch (tokenKind)
    {
        case TokenKind::END: return "END";
        case TokenKind::ERROR: return "ERROR";
        case TokenKind::INTEGER: return "INTEGER";
        case TokenKind::REAL: return "REAL";
        case TokenKind::LITERAL_NAME: return "LITERAL_NAME";
        case TokenKind::IMMEDIATELY_EVALUATED_NAME: return "IMMEDIATELY_EVALUATED_NAME";
        case TokenKind::NAME: return "NAME";
        case TokenKind::STRING: return "STRING";
    }
    return "<token_kind>";
}

Lexeme::Lexeme()
{
}

Lexeme::Lexeme(const StringRep& value_) : value(value_)
{
}

Lexeme::Lexeme(StringRep&& value_) : value(std::move(value_))
{
}

Lexeme::Lexeme(const std::string& value_)
{
    for (char c : value_)
    {
        value.append(1, std::uint8_t(c));
    }
}

void Lexeme::Clear()
{
    value.clear();
}

void Lexeme::Append(std::uint8_t byte)
{
    value.append(1, byte);
}

std::string Lexeme::ToString() const
{
    std::string s;
    for (std::uint8_t x : value)
    {
        s.append(1, char(x));
    }
    return s;
}

Token::Token(TokenKind kind_, const Lexeme& lexeme_) : kind(kind_), lexeme(lexeme_)
{
}

Token::Token(TokenKind kind_, Lexeme&& lexeme_) : kind(kind_), lexeme(std::move(lexeme_))
{
}

std::string Token::ToString() const
{
    std::string s = TokenKindStr(kind);
    s.append(1, '[');
    s.append(lexeme.ToString());
    s.append(1, ']');
    return s;
}

} // ps
