//
// Created by jsoar on 6/9/2026.
//

#pragma once
#include "SourceLocation.hpp"

enum class ETokenType
{
    Punctuation,
    Keyword,
    Literal,
    Identifier,
};

struct Token
{
    ETokenType Type;
    std::string Lexeme;
    SourceLocation Location;
};

struct FixedLexemeToken
{
    ETokenType Type;
    std::string_view Lexeme;
};

#include "Token.generated.inl"