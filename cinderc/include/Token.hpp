//
// Created by jsoar on 6/9/2026.
//

#pragma once
#include "SourceLocation.hpp"
#include "Token.generated.hpp"

enum class TokenType
{
    Punctuation,
    Keyword,
    Literal,
    Identifier,
};

struct TokenInfo
{
    TokenType Type;
    std::string Lexeme;
    SourceLocation Location;
};