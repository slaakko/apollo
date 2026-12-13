// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.token;

import std;
import ps.value;

export namespace ps {

constexpr std::uint8_t nul = 0;
constexpr std::uint8_t bs = 8;
constexpr std::uint8_t tab = 9;
constexpr std::uint8_t lf = 10;
constexpr std::uint8_t ff = 12;
constexpr std::uint8_t cr = 13;
constexpr std::uint8_t sp = 32;
constexpr std::uint8_t backslash = std::uint8_t('\\');
constexpr std::uint8_t begin_comment = std::uint8_t('%');
constexpr std::uint8_t plus = std::uint8_t('+');
constexpr std::uint8_t minus = std::uint8_t('-');
constexpr std::uint8_t digit0 = std::uint8_t('0');
constexpr std::uint8_t digit1 = std::uint8_t('1');
constexpr std::uint8_t digit2 = std::uint8_t('2');
constexpr std::uint8_t digit3 = std::uint8_t('3');
constexpr std::uint8_t digit4 = std::uint8_t('4');
constexpr std::uint8_t digit5 = std::uint8_t('5');
constexpr std::uint8_t digit6 = std::uint8_t('6');
constexpr std::uint8_t digit7 = std::uint8_t('7');
constexpr std::uint8_t digit8 = std::uint8_t('8');
constexpr std::uint8_t digit9 = std::uint8_t('9');
constexpr std::uint8_t letter_a = std::uint8_t('a');
constexpr std::uint8_t letter_b = std::uint8_t('b');
constexpr std::uint8_t letter_c = std::uint8_t('c');
constexpr std::uint8_t letter_d = std::uint8_t('d');
constexpr std::uint8_t letter_e = std::uint8_t('e');
constexpr std::uint8_t letter_f = std::uint8_t('f');
constexpr std::uint8_t letter_g = std::uint8_t('g');
constexpr std::uint8_t letter_h = std::uint8_t('h');
constexpr std::uint8_t letter_i = std::uint8_t('i');
constexpr std::uint8_t letter_j = std::uint8_t('j');
constexpr std::uint8_t letter_k = std::uint8_t('k');
constexpr std::uint8_t letter_l = std::uint8_t('l');
constexpr std::uint8_t letter_m = std::uint8_t('m');
constexpr std::uint8_t letter_n = std::uint8_t('n');
constexpr std::uint8_t letter_o = std::uint8_t('o');
constexpr std::uint8_t letter_p = std::uint8_t('p');
constexpr std::uint8_t letter_q = std::uint8_t('q');
constexpr std::uint8_t letter_r = std::uint8_t('r');
constexpr std::uint8_t letter_s = std::uint8_t('s');
constexpr std::uint8_t letter_t = std::uint8_t('t');
constexpr std::uint8_t letter_u = std::uint8_t('u');
constexpr std::uint8_t letter_v = std::uint8_t('v');
constexpr std::uint8_t letter_w = std::uint8_t('w');
constexpr std::uint8_t letter_x = std::uint8_t('x');
constexpr std::uint8_t letter_y = std::uint8_t('y');
constexpr std::uint8_t letter_z = std::uint8_t('z');
constexpr std::uint8_t letter_A = std::uint8_t('A');
constexpr std::uint8_t letter_B = std::uint8_t('B');
constexpr std::uint8_t letter_C = std::uint8_t('C');
constexpr std::uint8_t letter_D = std::uint8_t('D');
constexpr std::uint8_t letter_E = std::uint8_t('E');
constexpr std::uint8_t letter_F = std::uint8_t('F');
constexpr std::uint8_t letter_G = std::uint8_t('G');
constexpr std::uint8_t letter_H = std::uint8_t('H');
constexpr std::uint8_t letter_I = std::uint8_t('I');
constexpr std::uint8_t letter_J = std::uint8_t('J');
constexpr std::uint8_t letter_K = std::uint8_t('K');
constexpr std::uint8_t letter_L = std::uint8_t('L');
constexpr std::uint8_t letter_M = std::uint8_t('M');
constexpr std::uint8_t letter_N = std::uint8_t('N');
constexpr std::uint8_t letter_O = std::uint8_t('O');
constexpr std::uint8_t letter_P = std::uint8_t('P');
constexpr std::uint8_t letter_Q = std::uint8_t('Q');
constexpr std::uint8_t letter_R = std::uint8_t('R');
constexpr std::uint8_t letter_S = std::uint8_t('S');
constexpr std::uint8_t letter_T = std::uint8_t('T');
constexpr std::uint8_t letter_U = std::uint8_t('U');
constexpr std::uint8_t letter_V = std::uint8_t('V');
constexpr std::uint8_t letter_W = std::uint8_t('W');
constexpr std::uint8_t letter_X = std::uint8_t('X');
constexpr std::uint8_t letter_Y = std::uint8_t('Y');
constexpr std::uint8_t letter_Z = std::uint8_t('Z');
constexpr std::uint8_t dot = std::uint8_t('.');
constexpr std::uint8_t slash = std::uint8_t('/');
constexpr std::uint8_t lparen = std::uint8_t('(');
constexpr std::uint8_t rparen = std::uint8_t(')');
constexpr std::uint8_t langle = std::uint8_t('<');
constexpr std::uint8_t rangle = std::uint8_t('>');
constexpr std::uint8_t lbrace = std::uint8_t('{');
constexpr std::uint8_t rbrace = std::uint8_t('}');
constexpr std::uint8_t lbracket = std::uint8_t('[');
constexpr std::uint8_t rbracket = std::uint8_t(']');
constexpr std::uint8_t tilde = std::uint8_t('~');
constexpr std::uint8_t exclamation = std::uint8_t('!');
constexpr std::uint8_t hash = std::uint8_t('#');

enum class TokenKind
{
    END, ERROR, INTEGER, REAL, LITERAL_NAME, IMMEDIATELY_EVALUATED_NAME, NAME, STRING
};

std::string TokenKindStr(TokenKind tokenKind);

class Lexeme
{
public:
    Lexeme();
    Lexeme(const StringRep& value_);
    Lexeme(StringRep&& value_);
    Lexeme(const std::string& value_);
    void Clear();
    void Append(std::uint8_t byte);
    inline const StringRep& Value() const noexcept { return value; }
    std::string ToString() const;
private:
    StringRep value;
};

class Token
{
public:
    Token(TokenKind kind_, const Lexeme& lexeme_);
    Token(TokenKind kind_, Lexeme&& lexeme_);
    inline TokenKind Kind() const noexcept { return kind; }
    inline bool IsEnd() const noexcept { return kind == TokenKind::END; }
    inline bool IsError() const noexcept { return kind == TokenKind::ERROR; }
    inline bool IsInteger() const noexcept { return kind == TokenKind::INTEGER; }
    inline bool IsReal() const noexcept { return kind == TokenKind::REAL; }
    inline bool IsLiteralName() const noexcept { return kind == TokenKind::LITERAL_NAME; }
    inline bool IsName() const noexcept { return kind == TokenKind::NAME; }
    inline const Lexeme& GetLexeme() const noexcept { return lexeme; }
    std::string ToString() const;
private:
    TokenKind kind;
    Lexeme lexeme;
};

} // ps
