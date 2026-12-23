// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.scanner;

import ps.value;
import ps.vm;
import ps.name_table;

namespace ps {

constexpr int START = 0;
constexpr int COMMENT = 1;
constexpr int COMMENT_CRLF = 2;
constexpr int INTEGER = 3;
constexpr int SIGN = 4;
constexpr int DOT = 5;
constexpr int REAL = 6;
constexpr int EXPONENT = 7;
constexpr int REAL_WITH_EXPONENT = 8;
constexpr int LITERAL_NAME = 9;
constexpr int IMMEDIATELY_EVALUATED_NAME = 10;
constexpr int NAME = 11;
constexpr int STRING = 12;
constexpr int BACKSLASH = 13;
constexpr int BACKSLASH_CRLF = 14;
constexpr int OCTAL_1 = 15;
constexpr int OCTAL_2 = 16;
constexpr int HEX = 17;
constexpr int HEX_0 = 18;
constexpr int HEX_1 = 19;
constexpr int ASCII85 = 20;
constexpr int ASCII85_1 = 21;
constexpr int ASCII85_2 = 22;
constexpr int ASCII85_3 = 23;
constexpr int ASCII85_4 = 24;
constexpr int END_ASCII85 = 25;
constexpr int RADIX_NUMBER = 26;
constexpr int RANGLE = 27;

Scanner::Scanner() : stream(nullptr), context(nullptr), buffered(false), bufferedByte(nul), state(START), parens(0), octal(0), hex0(0), hex1(0),
    ascii85_0(exclamation), ascii85_1(exclamation), ascii85_2(exclamation), ascii85_3(exclamation), ascii85_4(exclamation), base(0), rnumber(0),
    line(1), column(1), eolState(0)
{
}

void Scanner::SetStream(Stream* stream_)
{
    stream = stream_;
}

void Scanner::SetContext(Context* context_)
{
    context = context_;
    context->SetScanner(this);
}

std::string Scanner::PositionStr()
{
    std::string s = "line " + std::to_string(line) + " column " + std::to_string(column) + " of file '" + stream->Name() + "'";
    return s;
}

std::uint8_t Scanner::GetByte()
{
    if (buffered)
    {
        buffered = false;
        return bufferedByte;
    }
    std::uint8_t byte = stream->GetByte();
    HandleEol(byte);
    return byte;
}

void Scanner::HandleEol(std::uint8_t byte)
{
    switch (eolState)
    {
        case 0:
        {
            switch (byte)
            {
                case lf:
                {
                    column = 1;
                    ++line;
                    break;
                }
                case cr:
                {
                    eolState = 1;
                    break;
                }
                default:
                {
                    ++column;
                    break;
                }
            }
            break;
        }
        case 1:
        {
            switch (byte)
            {
                case lf:
                {
                    column = 1;
                    ++line;
                    eolState = 0;
                    break;
                }
                case cr:
                {
                    column = 1;
                    ++line;
                    ++line;
                    eolState = 2;
                    break;
                }
                default:
                {
                    column = 2;
                    ++line;
                    eolState = 0;
                    break;
                }
            }
            break;
        }
        case 2:
        {
            switch (byte)
            {
                case lf:
                {
                    column = 1;
                    ++line;
                    ++line;
                    eolState = 0;
                    break;
                }
                case cr:
                {
                    column = 1;
                    ++line;
                    break;
                }
                default:
                {
                    column = 2;
                    ++line;
                    eolState = 0;
                    break;
                }
            }
        }
    }
}

bool Scanner::Eof() const noexcept
{
    if (buffered) return false;
    if (stream) return stream->Eof();
    return true;
}

void Scanner::PutBackByte(std::uint8_t byte)
{
    buffered = true;
    bufferedByte = byte;
}

void Scanner::EmitAscii85Group(int padding)
{
    std::uint32_t a = 
        std::uint32_t(85) * std::uint32_t(85) * std::uint32_t(85) * std::uint32_t(85) * std::uint32_t(ascii85_0 - exclamation) +
        std::uint32_t(85) * std::uint32_t(85) * std::uint32_t(85) * std::uint32_t(ascii85_1 - exclamation) +
        std::uint32_t(85) * std::uint32_t(85) * std::uint32_t(ascii85_2 - exclamation) +
        std::uint32_t(85) * std::uint32_t(ascii85_3 - exclamation) +
        std::uint32_t(ascii85_4 - exclamation);
    if (padding < 4)
    {
        lexeme.Append(std::uint8_t(a >> 24));
        if (padding < 3)
        {
            lexeme.Append(std::uint8_t(a >> 16));
            if (padding < 2)
            {
                lexeme.Append(std::uint8_t(a >> 8));
                if (padding < 1)
                {
                    lexeme.Append(std::uint8_t(a));
                }
            }
        }
    }
}

std::unique_ptr<Object> Scanner::GetObject()
{
    Token token = GetToken();
    switch (token.Kind())
    {
        case TokenKind::END:
        {
            return std::unique_ptr<Object>();
        }
        case TokenKind::INTEGER:
        {
            std::unique_ptr<Object> object(new Int(std::stoi(token.GetLexeme().ToString())));
            return object;
        }
        case TokenKind::REAL:
        {
            std::unique_ptr<Object> object(new Real(std::stof(token.GetLexeme().ToString())));
            return object;
        }
        case TokenKind::LITERAL_NAME:
        {
            const StringRep& rep = token.GetLexeme().Value();
            int id = context->GetNameTable()->GetNameId(rep);
            std::unique_ptr<Name> name(new Name(id, rep));
            name->SetLiteral();
            return std::unique_ptr<Object>(name.release());
        }
        case TokenKind::IMMEDIATELY_EVALUATED_NAME:
        {
            throw std::runtime_error("scannner get object: immediaterly evaluated names not implemented: " + PositionStr());
            break;
        }
        case TokenKind::NAME:
        {
            const StringRep& rep = token.GetLexeme().Value();
            int id = context->GetNameTable()->GetNameId(rep);
            std::unique_ptr<Name> name(new Name(id, rep));
            return std::unique_ptr<Object>(name.release());
        }
        case TokenKind::STRING:
        {
            StringValue* stringValue = context->GetLocalVm()->MakeStringValue(token.GetLexeme().Value());
            return std::unique_ptr<Object>(new String(stringValue));
        }
        default:
        {
            throw std::runtime_error("scannner get object: unknown token kind: " + PositionStr());
        }
    }
    return std::unique_ptr<Object>();
}

Token Scanner::GetToken()
{
    while (true)
    {
        if (Eof())
        {
            switch (state)
            {
                case START:
                case COMMENT:
                case COMMENT_CRLF:
                {
                    return Token(TokenKind::END, Lexeme());
                }
                case INTEGER:
                {
                    Lexeme lxm;
                    std::swap(lxm, lexeme);
                    state = START;
                    return Token(TokenKind::INTEGER, std::move(lxm));
                }
                case REAL:
                case REAL_WITH_EXPONENT:
                {
                    Lexeme lxm;
                    std::swap(lxm, lexeme);
                    state = START;
                    return Token(TokenKind::REAL, std::move(lxm));
                }
                case RADIX_NUMBER:
                {
                    lexeme = Lexeme(std::to_string(rnumber));
                    Lexeme lxm;
                    std::swap(lxm, lexeme);
                    state = START;
                    return Token(TokenKind::INTEGER, std::move(lxm));
                }
                case LITERAL_NAME:
                {
                    Lexeme lxm;
                    std::swap(lxm, lexeme);
                    state = START;
                    return Token(TokenKind::LITERAL_NAME, std::move(lxm));
                }
                case IMMEDIATELY_EVALUATED_NAME:
                {
                    Lexeme lxm;
                    std::swap(lxm, lexeme);
                    state = START;
                    return Token(TokenKind::IMMEDIATELY_EVALUATED_NAME, std::move(lxm));
                }
                case NAME:
                default:
                {
                    Lexeme lxm;
                    std::swap(lxm, lexeme);
                    state = START;
                    return Token(TokenKind::NAME, std::move(lxm));
                }
            }
        }
        std::uint8_t byte = GetByte();
        switch (state)
        {
            case START:
            {
                switch (byte)
                {
                    case nul: case tab: case lf: case ff: case cr: case sp:
                    {
                        // skip
                        break;
                    }
                    case begin_comment:
                    {
                        state = COMMENT;
                        break;
                    }
                    case plus:
                    {
                        lexeme.Clear();
                        lexeme.Append(byte);
                        state = SIGN;
                        break;
                    }
                    case minus:
                    {
                        lexeme.Clear();
                        lexeme.Append(byte);
                        state = SIGN;
                        break;
                    }
                    case digit0: case digit1: case digit2: case digit3: case digit4:
                    case digit5: case digit6: case digit7: case digit8: case digit9:
                    {
                        lexeme.Clear();
                        lexeme.Append(byte);
                        state = INTEGER;
                        break;
                    }
                    case dot:
                    {
                        lexeme.Clear();
                        lexeme.Append(byte);
                        state = DOT;
                        break;
                    }
                    case slash:
                    {
                        lexeme.Clear();
                        state = LITERAL_NAME;
                        break;
                    }
                    case lparen:
                    {
                        lexeme.Clear();
                        state = STRING;
                        parens = 1;
                        break;
                    }
                    case langle:
                    {
                        lexeme.Clear();
                        state = HEX;
                        hex0 = 0;
                        hex1 = 0;
                        break;
                    }
                    case rangle:
                    {
                        state = RANGLE;
                        break;
                    }
                    case lbrace:
                    {
                        lexeme.Clear();
                        lexeme.Append(lbrace);
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::NAME, std::move(lxm));
                    }
                    case rbrace:
                    {
                        lexeme.Clear();
                        lexeme.Append(rbrace);
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::NAME, std::move(lxm));
                    }
                    case lbracket:
                    {
                        lexeme.Clear();
                        lexeme.Append(lbracket);
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::NAME, std::move(lxm));
                    }
                    case rbracket:
                    {
                        lexeme.Clear();
                        lexeme.Append(rbracket);
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::NAME, std::move(lxm));
                    }
                    default:
                    {
                        lexeme.Clear();
                        lexeme.Append(byte);
                        state = NAME;
                        break;
                    }
                }
                break;
            }
            case COMMENT:
            {
                switch (byte)
                {
                    case lf:
                    {
                        state = START;
                        break;
                    }
                    case cr:
                    {
                        state = COMMENT_CRLF;
                        break;
                    }
                }
                break;
            }
            case COMMENT_CRLF:
            {
                switch (byte)
                {
                    case lf:
                    {
                        state = START;
                        break;
                    }
                    default:
                    {
                        PutBackByte(byte);
                        state = START;
                        break;
                    }
                }
                break;
            }
            case SIGN:
            {
                switch (byte)
                {
                    case digit0: case digit1: case digit2: case digit3: case digit4:
                    case digit5: case digit6: case digit7: case digit8: case digit9:
                    {
                        lexeme.Append(byte);
                        state = INTEGER;
                        break;
                    }
                    case dot:
                    {
                        lexeme.Append(byte);
                        state = DOT;
                        break;
                    }
                    default:
                    {
                        lexeme.Append(byte);
                        state = NAME;
                        break;
                    }
                }
                break;
            }
            case INTEGER:
            {
                switch (byte)
                {
                    case digit0: case digit1: case digit2: case digit3: case digit4:
                    case digit5: case digit6: case digit7: case digit8: case digit9:
                    {
                        lexeme.Append(byte);
                        break;
                    }
                    case dot:
                    {
                        lexeme.Append(byte);
                        state = REAL;
                        break;
                    }
                    case hash:
                    {
                        base = std::stoi(lexeme.ToString());
                        if (base >= 2 && base <= 36)
                        {
                            rnumber = 0;
                            lexeme.Clear();
                            state = RADIX_NUMBER;
                        }
                        else
                        {
                            PutBackByte(byte);
                            state = START;
                            Lexeme lxm;
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::INTEGER, std::move(lxm));
                        }
                        break;
                    }
                    case letter_e:
                    case letter_E:
                    {
                        lexeme.Append(byte);
                        state = EXPONENT;
                        break;
                    }
                    default:
                    {
                        PutBackByte(byte);
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::INTEGER, std::move(lxm));
                    }
                }
                break;
            }
            case DOT:
            {
                switch (byte)
                {
                    case digit0: case digit1: case digit2: case digit3: case digit4:
                    case digit5: case digit6: case digit7: case digit8: case digit9:
                    {
                        lexeme.Append(byte);
                        state = REAL;
                        break;
                    }
                    default:
                    {
                        lexeme.Append(byte);
                        state = NAME;
                        break;
                    }
                }
                break;
            }
            case REAL:
            {
                switch (byte)
                {
                    case digit0: case digit1: case digit2: case digit3: case digit4:
                    case digit5: case digit6: case digit7: case digit8: case digit9:
                    {
                        lexeme.Append(byte);
                        break;
                    }
                    case letter_e:
                    case letter_E:
                    {
                        lexeme.Append(byte);
                        state = EXPONENT;
                        break;
                    }
                    default:
                    {
                        PutBackByte(byte);
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::REAL, std::move(lxm));
                    }
                }
                break;
            }
            case EXPONENT:
            {
                switch (byte)
                {
                    case digit0: case digit1: case digit2: case digit3: case digit4:
                    case digit5: case digit6: case digit7: case digit8: case digit9:
                    {
                        lexeme.Append(byte);
                        state = REAL_WITH_EXPONENT;
                        break;
                    }
                    case plus:
                    {
                        lexeme.Append(byte);
                        state = REAL_WITH_EXPONENT;
                        break;
                    }
                    case minus:
                    {
                        lexeme.Append(byte);
                        state = REAL_WITH_EXPONENT;
                        break;
                    }
                    default:
                    {
                        lexeme.Append(byte);
                        state = NAME;
                        break;
                    }
                }
                break;
            }
            case REAL_WITH_EXPONENT:
            {
                switch (byte)
                {
                    case digit0: case digit1: case digit2: case digit3: case digit4:
                    case digit5: case digit6: case digit7: case digit8: case digit9:
                    {
                        lexeme.Append(byte);
                        break;
                    }
                    default:
                    {
                        PutBackByte(byte);
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::REAL, std::move(lxm));
                    }
                }
                break;
            }
            case NAME:
            {
                switch (byte)
                {
                    case nul: case tab: case lf: case ff: case cr: case sp: case begin_comment:
                    case lparen: case rparen: case langle: case rangle: case lbrace: case rbrace: case lbracket: case rbracket:
                    {
                        PutBackByte(byte);
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::NAME, std::move(lxm));
                    }
                    default:
                    {
                        lexeme.Append(byte);
                        break;
                    }
                }
                break;
            }
            case LITERAL_NAME:
            {
                switch (byte)
                {
                    case nul: case tab: case lf: case ff: case cr: case sp: case begin_comment:
                    case lparen: case rparen: case langle: case rangle:
                    {
                        PutBackByte(byte);
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::LITERAL_NAME, std::move(lxm));
                    }
                    case slash:
                    {
                        state = IMMEDIATELY_EVALUATED_NAME;
                        break;
                    }
                    default:
                    {
                        lexeme.Append(byte);
                        break;
                    }
                }
                break;
            }
            case IMMEDIATELY_EVALUATED_NAME:
            {
                switch (byte)
                {
                    case nul: case tab: case lf: case ff: case cr: case sp: case begin_comment:
                    case lparen: case rparen: case langle: case rangle:
                    {
                        PutBackByte(byte);
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::IMMEDIATELY_EVALUATED_NAME, std::move(lxm));
                    }
                    default:
                    {
                        lexeme.Append(byte);
                        break;
                    }
                }
                break;
            }
            case STRING:
            {
                switch (byte)
                {
                    case lparen:
                    {
                        ++parens;
                        lexeme.Append(lparen);
                        break;
                    }
                    case rparen:
                    {
                        --parens;
                        if (parens == 0)
                        {
                            state = START;
                            Lexeme lxm;
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::STRING, std::move(lxm));
                        }
                        else
                        {
                            lexeme.Append(rparen);
                        }
                        break;
                    }
                    case backslash:
                    {
                        state = BACKSLASH;
                        break;
                    }
                    default:
                    {
                        lexeme.Append(byte);
                        break;
                    }
                }
                break;
            }
            case BACKSLASH:
            {
                switch (byte)
                {
                    case 'n':
                    {
                        lexeme.Append(lf);
                        state = STRING;
                        break;
                    }
                    case 'r':
                    {
                        lexeme.Append(cr);
                        state = STRING;
                        break;
                    }
                    case 't':
                    {
                        lexeme.Append(tab);
                        state = STRING;
                        break;
                    }
                    case 'b':
                    {
                        lexeme.Append(bs);
                        state = STRING;
                        break;
                    }
                    case 'f':
                    {
                        lexeme.Append(ff);
                        state = STRING;
                        break;
                    }
                    case backslash:
                    {
                        lexeme.Append(backslash);
                        state = STRING;
                        break;
                    }
                    case lparen:
                    {
                        lexeme.Append(lparen);
                        state = STRING;
                        break;
                    }
                    case rparen:
                    {
                        lexeme.Append(rparen);
                        state = STRING;
                        break;
                    }
                    case digit0:
                    case digit1:
                    case digit2:
                    case digit3:
                    case digit4:
                    case digit5:
                    case digit6:
                    case digit7:
                    {
                        octal = byte - digit0;
                        state = OCTAL_1;
                        break;
                    }
                    case lf:
                    {
                        state = STRING;
                        break;
                    }
                    case cr:
                    {
                        state = BACKSLASH_CRLF;
                        break;
                    }
                    default:
                    {
                        lexeme.Append(byte);
                        state = STRING;
                        break;
                    }
                }
                break;
            }
            case OCTAL_1:
            {
                switch (byte)
                {
                    case digit0:
                    case digit1:
                    case digit2:
                    case digit3:
                    case digit4:
                    case digit5:
                    case digit6:
                    case digit7:
                    {
                        octal = 8 * octal + byte - digit0;
                        state = OCTAL_2;
                        break;
                    }
                    default:
                    {
                        PutBackByte(byte);
                        lexeme.Append(octal);
                        state = STRING;
                        break;
                    }
                }
                break;
            }
            case OCTAL_2:
            {
                switch (byte)
                {
                    case digit0:
                    case digit1:
                    case digit2:
                    case digit3:
                    case digit4:
                    case digit5:
                    case digit6:
                    case digit7:
                    {
                        octal = 8 * octal + byte - digit0;
                        lexeme.Append(octal);
                        state = STRING;
                        break;
                    }
                    default:
                    {
                        PutBackByte(byte);
                        lexeme.Append(octal);
                        state = STRING;
                        break;
                    }
                }
                break;
            }
            case BACKSLASH_CRLF:
            {
                switch (byte)
                {
                    case lf:
                    {
                        state = STRING;
                        break;
                    }
                    default:
                    {
                        PutBackByte(byte);
                        state = STRING;
                        break;
                    }
                }
                break;
            }
            case HEX:
            {
                switch (byte)
                {
                    case nul: case tab: case lf: case ff: case cr: case sp:
                    {
                        // skip
                        break;
                    }
                    case tilde:
                    {
                        state = ASCII85;
                        break;
                    }
                    case rparen:
                    {
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::STRING, std::move(lxm));
                    }
                    case digit0:
                    case digit1:
                    case digit2:
                    case digit3:
                    case digit4:
                    case digit5:
                    case digit6:
                    case digit7:
                    case digit8:
                    case digit9:
                    {
                        hex0 = byte - digit0;
                        hex1 = 0;
                        state = HEX_1;
                        break;
                    }
                    case letter_a:
                    case letter_b:
                    case letter_c:
                    case letter_d:
                    case letter_e:
                    case letter_f:
                    {
                        hex0 = 10 + byte - letter_a;
                        hex1 = 0;
                        state = HEX_1;
                        break;
                    }
                    case letter_A:
                    case letter_B:
                    case letter_C:
                    case letter_D:
                    case letter_E:
                    case letter_F:
                    {
                        hex0 = 10 + byte - letter_A;
                        hex1 = 0;
                        state = HEX_1;
                        break;
                    }
                    case langle:
                    {
                        lexeme.Append(langle);
                        lexeme.Append(langle);
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::NAME, std::move(lxm));
                    }
                    default:
                    {
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::ERROR, std::move(lxm));
                    }
                }
                break;
            }
            case HEX_0:
            {
                switch (byte)
                {
                    case nul: case tab: case lf: case ff: case cr: case sp:
                    {
                        // skip
                        break;
                    }
                    case rparen:
                    {
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::STRING, std::move(lxm));
                    }
                    case digit0:
                    case digit1:
                    case digit2:
                    case digit3:
                    case digit4:
                    case digit5:
                    case digit6:
                    case digit7:
                    case digit8:
                    case digit9:
                    {
                        hex0 = byte - digit0;
                        hex1 = 0;
                        state = HEX_1;
                        break;
                    }
                    case letter_a:
                    case letter_b:
                    case letter_c:
                    case letter_d:
                    case letter_e:
                    case letter_f:
                    {
                        hex0 = 10 + byte - letter_a;
                        hex1 = 0;
                        state = HEX_1;
                        break;
                    }
                    case letter_A:
                    case letter_B:
                    case letter_C:
                    case letter_D:
                    case letter_E:
                    case letter_F:
                    {
                        hex0 = 10 + byte - letter_A;
                        hex1 = 0;
                        state = HEX_1;
                        break;
                    }
                    default:
                    {
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::ERROR, std::move(lxm));
                    }
                }
                break;
            }
            case HEX_1:
            {
                switch (byte)
                {
                    case nul: case tab: case lf: case ff: case cr: case sp:
                    {
                        // skip
                        break;
                    }
                    case rparen:
                    {
                        state = START;
                        Lexeme lxm;
                        std::uint8_t hex = 16 * hex0 + hex1;
                        lexeme.Append(hex);
                        hex0 = 0;
                        hex1 = 0;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::STRING, std::move(lxm));
                    }
                    case digit0:
                    case digit1:
                    case digit2:
                    case digit3:
                    case digit4:
                    case digit5:
                    case digit6:
                    case digit7:
                    case digit8:
                    case digit9:
                    {
                        std::uint8_t hex = 16 * hex0 + byte - digit0;
                        lexeme.Append(hex);
                        hex0 = 0;
                        hex1 = 0;
                        state = HEX_0;
                        break;
                    }
                    case letter_a:
                    case letter_b:
                    case letter_c:
                    case letter_d:
                    case letter_e:
                    case letter_f:
                    {
                        std::uint8_t hex = 16 * hex0 + 10 + byte - letter_a;
                        lexeme.Append(hex);
                        hex0 = 0;
                        hex1 = 0;
                        state = HEX_0;
                        break;
                    }
                    case letter_A:
                    case letter_B:
                    case letter_C:
                    case letter_D:
                    case letter_E:
                    case letter_F:
                    {
                        std::uint8_t hex = 16 * hex0 + 10 + byte - letter_A;
                        lexeme.Append(hex);
                        hex0 = 0;
                        hex1 = 0;
                        state = HEX_0;
                        break;
                    }
                    default:
                    {
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::ERROR, std::move(lxm));
                    }
                }
                break;
            }
            case ASCII85:
            {
                if (byte >= exclamation && byte <= letter_u)
                {
                    ascii85_0 = byte;
                    ascii85_1 = letter_u;
                    ascii85_2 = letter_u;
                    ascii85_3 = letter_u;
                    ascii85_4 = letter_u;
                    state = ASCII85_1;
                }
                else 
                {
                    switch (byte)
                    {
                        case nul: case tab: case lf: case ff: case cr: case sp:
                        {
                            // skip
                            break;
                        }
                        case letter_z:
                        {
                            ascii85_0 = exclamation;
                            ascii85_1 = exclamation;
                            ascii85_2 = exclamation;
                            ascii85_3 = exclamation;
                            ascii85_4 = exclamation;
                            EmitAscii85Group(0);
                            break;
                        }
                        case tilde:
                        {
                            EmitAscii85Group(0);
                            state = END_ASCII85;
                            break;
                        }
                        default:
                        {
                            state = START;
                            Lexeme lxm;
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::ERROR, std::move(lxm));
                        }
                    }
                }
                break;
            }
            case ASCII85_1:
            {
                if (byte >= exclamation && byte <= letter_u)
                {
                    ascii85_1 = byte;
                    state = ASCII85_2;
                }
                else
                {
                    switch (byte)
                    {
                        case nul: case tab: case lf: case ff: case cr: case sp:
                        {
                            // skip
                            break;
                        }
                        case tilde:
                        {
                            EmitAscii85Group(4);
                            state = END_ASCII85;
                            break;
                        }
                        default:
                        {
                            state = START;
                            Lexeme lxm;
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::ERROR, std::move(lxm));
                        }
                    }
                }
                break;
            }
            case ASCII85_2:
            {
                if (byte >= exclamation && byte <= letter_u)
                {
                    ascii85_2 = byte;
                    state = ASCII85_3;
                }
                else
                {
                    switch (byte)
                    {
                        case nul: case tab: case lf: case ff: case cr: case sp:
                        {
                            // skip
                            break;
                        }
                        case tilde:
                        {
                            EmitAscii85Group(3);
                            state = END_ASCII85;
                            break;
                        }
                        default:
                        {
                            state = START;
                            Lexeme lxm;
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::ERROR, std::move(lxm));
                        }
                    }
                }
                break;
            }
            case ASCII85_3:
            {
                if (byte >= exclamation && byte <= letter_u)
                {
                    ascii85_3 = byte;
                    state = ASCII85_4;
                }
                else
                {
                    switch (byte)
                    {
                        case nul: case tab: case lf: case ff: case cr: case sp:
                        {
                            // skip
                            break;
                        }
                        case tilde:
                        {
                            EmitAscii85Group(2);
                            state = END_ASCII85;
                            break;
                        }
                        default:
                        {
                            state = START;
                            Lexeme lxm;
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::ERROR, std::move(lxm));
                        }
                    }
                }
                break;
            }
            case ASCII85_4:
            {
                if (byte >= exclamation && byte <= letter_u)
                {
                    ascii85_4 = byte;
                    EmitAscii85Group(0);
                    state = ASCII85;
                }
                else
                {
                    switch (byte)
                    {
                        case nul: case tab: case lf: case ff: case cr: case sp:
                        {
                            // skip
                            break;
                        }
                        case tilde:
                        {
                            EmitAscii85Group(1);
                            state = END_ASCII85;
                            break;
                        }
                        default:
                        {
                            state = START;
                            Lexeme lxm;
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::ERROR, std::move(lxm));
                        }
                    }
                }
                break;
            }
            case END_ASCII85:
            {
                switch (byte)
                {
                    case rangle:
                    {
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::STRING, std::move(lxm));
                    }
                    default:
                    {
                        state = START;
                        Lexeme lxm;
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::ERROR, std::move(lxm));
                    }
                }
                break;
            }
            case RADIX_NUMBER:
            {
                switch (byte)
                {
                    case digit0: case digit1: case digit2: case digit3: case digit4:
                    case digit5: case digit6: case digit7: case digit8: case digit9:
                    {
                        int digit = byte - digit0;
                        if (digit >= 0 && digit < base)
                        {
                            rnumber = base * rnumber + digit;
                        }
                        else
                        {
                            PutBackByte(byte);
                            state = START;
                            Lexeme lxm;
                            lexeme = Lexeme(std::to_string(rnumber));
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::INTEGER, std::move(lxm));
                        }
                        break;
                    }
                    case letter_a: case letter_b: case letter_c: case letter_d: case letter_e: case letter_f:
                    case letter_g: case letter_h: case letter_i: case letter_j: case letter_k: case letter_l:
                    case letter_m: case letter_n: case letter_o: case letter_p: case letter_q: case letter_r:
                    case letter_s: case letter_t: case letter_u: case letter_v: case letter_w: case letter_x:
                    case letter_y: case letter_z:
                    {
                        int digit = 10 + byte - letter_a;
                        if (digit >= 10 && digit < base)
                        {
                            rnumber = base * rnumber + digit;
                        }
                        else
                        {
                            PutBackByte(byte);
                            state = START;
                            Lexeme lxm;
                            lexeme = Lexeme(std::to_string(rnumber));
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::INTEGER, std::move(lxm));
                        }
                        break;
                    }
                    case letter_A: case letter_B: case letter_C: case letter_D: case letter_E: case letter_F:
                    case letter_G: case letter_H: case letter_I: case letter_J: case letter_K: case letter_L:
                    case letter_M: case letter_N: case letter_O: case letter_P: case letter_Q: case letter_R:
                    case letter_S: case letter_T: case letter_U: case letter_V: case letter_W: case letter_X:
                    case letter_Y: case letter_Z:
                    {
                        int digit = 10 + byte - letter_A;
                        if (digit >= 10 && digit < base)
                        {
                            rnumber = base * rnumber + digit;
                        }
                        else
                        {
                            PutBackByte(byte);
                            state = START;
                            Lexeme lxm;
                            lexeme = Lexeme(std::to_string(rnumber));
                            std::swap(lxm, lexeme);
                            return Token(TokenKind::INTEGER, std::move(lxm));
                        }
                        break;
                    }
                    default:
                    {
                        PutBackByte(byte);
                        state = START;
                        Lexeme lxm;
                        lexeme = Lexeme(std::to_string(rnumber));
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::INTEGER, std::move(lxm));
                    }
                }
                break;
            }
            case RANGLE:
            {
                switch(byte)
                {
                    case rangle:
                    {
                        state = START;
                        Lexeme lxm;
                        lexeme.Append('>');
                        lexeme.Append('>');
                        std::swap(lxm, lexeme);
                        return Token(TokenKind::NAME, std::move(lxm));
                    }
                    default:
                    {
                        lexeme.Append('>');
                        lexeme.Append(byte);
                        state = NAME;
                        break;
                    }
                }
            }
        }
    }
}

} // ps
