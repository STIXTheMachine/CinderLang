//
// Created by jsoar on 6/9/2026.
//

#pragma once
#include <expected>
#include <filesystem>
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

    friend std::ostream& operator<<(std::ostream& os, const Token& Token);
};

enum class ETokenizerErrorType
{
    Unspecified,
    FailedToOpenFile,
};

struct TokenizerError
{
    ETokenizerErrorType Type           {};
    SourceLocation      SourceLocation {};
    std::string         OffendingLine  {};
    std::string         ErrorMessage   {};

    friend std::ostream& operator<<(std::ostream& os, const TokenizerError& Error);
};

using TokenizerResult = std::expected<std::vector<Token>, TokenizerError>;

TokenizerResult TokenizeFile(std::filesystem::path Path);