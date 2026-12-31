#include "Tokenizer.hpp"
#include <filesystem>
#include <algorithm>
#include <string_view>
#include <iostream>
#include <ranges>
#include <system_error>
#include <utility>
#include "ctre.hpp"

#define TOKENIZER_ERROR(...) std::unexpected { TokenizerError { __VA_ARGS__ } }

namespace
{
// Definitely not the Homer simpson "fat tied up in the back" meme
inline constexpr struct NumberedNonEmptyLines_fn : std::ranges::range_adaptor_closure<NumberedNonEmptyLines_fn>
{
    template<std::ranges::viewable_range R>
    requires std::convertible_to<std::ranges::range_reference_t<R>, std::string_view>
    constexpr auto operator()(R&& r) const
    {
        return std::forward<R>(r)
        | std::views::enumerate
        | std::views::transform([] (const auto&& Match) { auto&& [Num, Result] = Match; return std::make_pair(Num+1, std::string_view { Result }); })
        | std::views::filter([] (auto&& Res) { auto&& [Num, Line] = Res; return !Line.empty(); });
    }
} NumberedNonEmptyLines;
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

    for (const auto&& [LineNumber, Line] : ctre::split<"\r?\n">(Contents) | NumberedNonEmptyLines)
    {
        std::cout << std::format("{:<4}: {}\n", LineNumber, Line);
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
