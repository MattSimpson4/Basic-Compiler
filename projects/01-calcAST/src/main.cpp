#include <cstddef>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

enum class TokenKind
{
    Number,
    Plus,
    Minus,
    Star,
    Slash,
    LParen,
    RParen,
    Invalid,
    Eof,
};

struct SourcePos
{
    std::size_t offset = 0;
    std::uint32_t line = 1;
    std::uint32_t col = 1;
};

struct Cursor
{
    std::string_view input{};
    SourcePos pos{};
};

struct Span
{
    SourcePos start{}; // first byte
    SourcePos end{};   // one past the last byte of the token
};

struct Token
{
    TokenKind kind = TokenKind::Eof;
    std::string_view lexeme{}; // slice into Cursor::input
    Span span{};
};

char peek(const Cursor &cursor)
{
    if (cursor.pos.offset >= cursor.input.size())
    {
        return '\0';
    }
    return cursor.input[cursor.pos.offset];
}

char advance(Cursor &cursor)
{
    if (cursor.pos.offset >= cursor.input.size())
    {
        return '\0';
    }
    char c = cursor.input[cursor.pos.offset];
    cursor.pos.offset++;
    if (c == '\n')
    {
        cursor.pos.line++;
        cursor.pos.col = 1;
    }
    else
    {
        cursor.pos.col++;
    }
    return c;
}

bool is_ascii_digit(char c)
{
    return c >= '0' && c <= '9';
}

const char *token_kind_name(TokenKind kind)
{
    switch (kind)
    {
        case TokenKind::Number:  return "Number";
        case TokenKind::Plus:    return "Plus";
        case TokenKind::Minus:   return "Minus";
        case TokenKind::Star:    return "Star";
        case TokenKind::Slash:   return "Slash";
        case TokenKind::LParen:  return "LParen";
        case TokenKind::RParen:  return "RParen";
        case TokenKind::Invalid: return "Invalid";
        case TokenKind::Eof:     return "Eof";
    }
    return "Unknown";
}

TokenKind map_single_char(char c)
{
    switch (c)
    {
        case '+': return TokenKind::Plus;
        case '-': return TokenKind::Minus;
        case '*': return TokenKind::Star;
        case '/': return TokenKind::Slash;
        case '(': return TokenKind::LParen;
        case ')': return TokenKind::RParen;
        default:  return TokenKind::Invalid;
    }
}

Token next_token(Cursor &cursor)
{
    // skip whitespace with advance() so line/col stays accurate
    while (cursor.pos.offset < cursor.input.size())
    {
        char c = peek(cursor);
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        {
            advance(cursor);
        }
        else
        {
            break;
        }
    }

    SourcePos start_pos = cursor.pos;

    // End of input sentinel
    if (cursor.pos.offset >= cursor.input.size())
    {
        return Token{.kind = TokenKind::Eof, .lexeme = {}, .span = Span{.start = start_pos, .end = start_pos}};
    }

    // Numbers
    if (is_ascii_digit(peek(cursor)))
    {
        while (cursor.pos.offset < cursor.input.size() && is_ascii_digit(peek(cursor)))
        {
            advance(cursor);
        }
        SourcePos end_pos = cursor.pos;
        std::string_view lexeme = cursor.input.substr(
            start_pos.offset,
            end_pos.offset - start_pos.offset);

        return Token{TokenKind::Number, lexeme, Span{.start = start_pos, .end = end_pos}};
    }

    // Single-character operators and parentheses
    char c = advance(cursor);
    SourcePos end_pos = cursor.pos;
    std::string_view lexeme = cursor.input.substr(start_pos.offset, 1);
    TokenKind kind = map_single_char(c);
    return Token{kind, lexeme, Span{.start = start_pos, .end = end_pos}};
}

int main(int argc, char *argv[])
{
    std::string source;
    if (argc > 1)
    {
        for (int i = 1; i < argc; ++i)
        {
            if (i > 1)
                source += ' ';
            source += argv[i];
        }
    }
    else
    {
        std::ostringstream buf;
        buf << std::cin.rdbuf();
        source = buf.str();
    }

    Cursor cursor{.input = source, .pos = {0, 1, 1}};

    while (true)
    {
        Token tok = next_token(cursor);
        std::cout
            << token_kind_name(tok.kind)
            << " '" << tok.lexeme << "'"
            << " " << tok.span.start.line << ":" << tok.span.start.col
            << ".." << tok.span.end.line << ":" << tok.span.end.col
            << '\n';

        if (tok.kind == TokenKind::Eof)
        {
            break;
        }
    }
}