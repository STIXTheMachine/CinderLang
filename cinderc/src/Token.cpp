#include "Token.hpp"
#include "ctre.hpp"

static std::optional<Token> TryTokenizeAsPunctuation(std::string_view InLexeme)
{
    for (const auto [Lexeme, Type] : Punctuation)
    {
        if (InLexeme == Lexeme)
        {
            return Token { .Type = Type, .Lexeme = Lexeme };
        }
    }

    return {};
};

static std::optional<Token> TryTokenizeAsKeyword(std::string_view InLexeme)
{
    for (const auto [Lexeme, Type] : Keywords)
    {
        if (InLexeme == Lexeme)
        {
            return Token { .Type = Type, .Lexeme = Lexeme };
        }
    }

    return {};
}

static std::optional<Token> TryTokenizeAsIdentifier(std::string_view Lexeme)
{
    if (ctre::match<"^[a-zA-Z][a-zA-Z0-9_]*$">(Lexeme))
    {
        return Token { .Type = ETokenType::Identifier, .Lexeme = Lexeme };
    }

    return {};
}

static std::optional<Token> TryTokenizeAsIntegerLiteral(std::string_view Lexeme)
{
    if (ctre::match<"^(0[dD])?[0-9+]">(Lexeme))
    {
        return Token { .Type = ETokenType::IntLiteral_Decimal, .Lexeme = Lexeme };
    }
    if (ctre::match<"^0[xX][0-9a-fA-F]+$">(Lexeme))
    {
        return Token { .Type = ETokenType::IntLiteral_Hex, .Lexeme = Lexeme };
    }
    if (ctre::match<"^0[bB][01]+$">(Lexeme))
    {
        return Token { .Type = ETokenType::IntLiteral_Binary, .Lexeme = Lexeme };
    }
    if (ctre::match<"^0[oO][0-7]+$">(Lexeme))
    {
        return Token { .Type = ETokenType::IntLiteral_Octal, .Lexeme = Lexeme };
    }

    return {};
};

static std::optional<Token> TryTokenizeAsFloatLiteral(std::string_view Lexeme)
{
    return {};
};

static std::optional<Token> TryTokenizeAsStringLiteral(std::string_view Lexeme)
{
    return {};
};

std::optional<Token> TryTokenizeAsLiteral(std::string_view Lexeme)
{
    if (Lexeme == "null")  return Token { .Type = ETokenType::Literal_Null,         .Lexeme = Lexeme };
    if (Lexeme == "true")  return Token { .Type = ETokenType::BooleanLiteral_True,  .Lexeme = Lexeme };
    if (Lexeme == "false") return Token { .Type = ETokenType::BooleanLiteral_False, .Lexeme = Lexeme };

    return TryTokenizeAsIntegerLiteral(Lexeme)
    .or_else([&] { return TryTokenizeAsFloatLiteral(Lexeme); })
    .or_else([&] { return TryTokenizeAsStringLiteral(Lexeme); })
    ;
};

std::optional<Token> TryTokenize(std::string_view Lexeme)
{
    return TryTokenizeAsPunctuation(Lexeme)
        .or_else([&] { return TryTokenizeAsKeyword(Lexeme); })
        .or_else([&] { return TryTokenizeAsLiteral(Lexeme); })
        .or_else([&] { return TryTokenizeAsIdentifier(Lexeme); })
    ;
}
