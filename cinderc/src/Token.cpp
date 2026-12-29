#include "Token.hpp"

std::optional<Token> TryTokenizeAsPunctuation(std::string_view InLexeme)
{
    for (const auto [Lexeme, Type] : Punctuation)
    {
        if (InLexeme == Lexeme)
        {
            return Token { .Type = Type, .Lexeme = std::string { Lexeme } };
        }
    }

    return {};
};

std::optional<Token> TryTokenizeAsKeyword(std::string_view InLexeme)
{
    for (const auto [Lexeme, Type] : Keywords)
    {
        if (InLexeme == Lexeme)
        {
            return Token { .Type = Type, .Lexeme = std::string { Lexeme } };
        }
    }

    return {};
};
