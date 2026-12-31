#include "Tokenizer.hpp"
#include <filesystem>
#include <algorithm>
#include <string_view>
#include <iostream>
#include <ranges>
#include <system_error>
#include "ctre.hpp"

#define TOKENIZER_ERROR(...) std::unexpected { TokenizerError { __VA_ARGS__ } }

namespace
{
    using LineView = std::vector<std::string_view>;

    LineView GetLines(std::string_view FileContents, bool bIncludeEmpty = false)
    {
        LineView Lines;

        auto Start = FileContents.begin();
        auto End = Start;

        while (Start < FileContents.end())
        {
            while (End < FileContents.end() && *End != '\n') ++End;

            if (bIncludeEmpty || Start != End)
            {
                Lines.emplace_back(Start, End);
            }

            Start = ++End;
        }

        return Lines;
    }
}

TokenizerResult TokenizeFile(std::filesystem::path Path)
{
    const auto FullPath = weakly_canonical(Path).make_preferred();
    std::ifstream File { FullPath };

    if (!File)
    {
        return TOKENIZER_ERROR(
            .Type = ETokenizerErrorType::FailedToOpenFile,
            .SourceLocation = { .Path = FullPath.string() },
            .ErrorMessage = std::generic_category().message(errno)
        );
    }

    const std::istreambuf_iterator ReadIn   { File };
    const std::string              Contents { ReadIn, {} };

    for (const auto Line : GetLines(Contents))
    {
        std::cout << Line << '\n';
    }

    return TOKENIZER_ERROR(.ErrorMessage = "Tokenizer is brokenizer :(");
}

std::ostream& operator<<(std::ostream& os, const Token& Token)
{
    return os << std::format("Token: {{ Type: {}, Lexeme: `{}`, Line: {}, Col: {} }}", ToString(Token.Type), Token.Lexeme, Token.Location.Line, Token.Location.Column);
}

std::ostream& operator<<(std::ostream& os, const TokenizerError& Error)
{
    switch (Error.Type)
    {
    case ETokenizerErrorType::FailedToOpenFile:
        return os << std::format("Failed to open file {}\nError message: {}", Error.SourceLocation.Path, Error.ErrorMessage);
    default:
        return os << std::format("Unspecified Error: {}", Error.ErrorMessage);
    }
}
