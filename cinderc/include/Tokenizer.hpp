//
// Created by jsoar on 6/9/2026.
//

#pragma once
#include <expected>
#include <vector>
#include <fstream>
#include "SourceLocation.hpp"
#include "util/EnumToString.hpp"
#include "Token.generated.hpp"

struct Token
{
    ETokenType Type;
    std::string_view Lexeme;
    SourceLocation Location;

    friend std::ostream& operator<<(std::ostream& os, const Token& Token)
    {
        return os << std::format("Token: {{ Type: {}, Lexeme: `{}`, Line: {}, Col: {} }}", ToString(Token.Type), Token.Lexeme, Token.Location.Line, Token.Location.Column);
    }
};

using TokenizeResult = std::expected<std::vector<Token>, std::string>;

TokenizeResult TokenizeFile(std::ifstream& File);