//
// Created by jsoar on 6/9/2026.
//

#pragma once
#include <optional>
#include "SourceLocation.hpp"
#include "Token.generated.hpp"

struct Token
{
    ETokenType Type;
    std::string Lexeme;
    SourceLocation Location;
};

std::optional<Token> TryTokenizeAsPunctuation(std::string_view InLexeme);
std::optional<Token> TryTokenizeAsKeyword(std::string_view Lexeme);