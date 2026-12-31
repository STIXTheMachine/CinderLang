#include "Tokenizer.hpp"
#include <filesystem>
#include <algorithm>
#include <string_view>
#include <iostream>
#include <ranges>
#include "util/SystemError.hpp"
#include <utility>
#include "ctre.hpp"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Utilities
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

    namespace Regex
    {
        constexpr auto Identifier     = ctll::fixed_string { R"__(^[a-zA-Z_][a-zA-Z_0-9]*$)__" };
        constexpr auto BinaryLiteral  = ctll::fixed_string { R"__(^0[bB][01]+$)__" };
        constexpr auto OctalLiteral   = ctll::fixed_string { R"__(^0[oO][0-7]+$)__" };
        constexpr auto DecimalLiteral = ctll::fixed_string { R"__((^0[dD])?[0-9]+$)__" };
        constexpr auto HexLiteral     = ctll::fixed_string { R"__(^0[xX][0-9a-fA-F]+$)__" };
        constexpr auto FloatLiteral   = ctll::fixed_string { R"__(^([0-9]*)?.[0-9]*$)__" };
    }

    bool IsIdentifier(std::string_view Lexeme)     { return ctre::match<Regex::Identifier>(Lexeme); }
    bool IsBinaryLiteral(std::string_view Lexeme)  { return ctre::match<Regex::BinaryLiteral>(Lexeme); }
    bool IsOctalLiteral(std::string_view Lexeme)   { return ctre::match<Regex::OctalLiteral>(Lexeme); }
    bool IsDecimalLiteral(std::string_view Lexeme) { return ctre::match<Regex::DecimalLiteral>(Lexeme); }
    bool IsHexLiteral(std::string_view Lexeme)     { return ctre::match<Regex::HexLiteral>(Lexeme); }
    bool IsFloatLiteral(std::string_view Lexeme)   { return ctre::match<Regex::FloatLiteral>(Lexeme); }

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Tokenizer Implementation
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
TokenizerResult TokenizeFile(std::filesystem::path Path)
{
    const auto FullPath = weakly_canonical(Path).make_preferred();
    std::ifstream File { FullPath };

    if (!File)
    {
        return TOKENIZER_ERROR(
            .Type = ETokenizerErrorType::FailedToOpenFile,
            .SourceLocation = { .Path = FullPath.string() },
            .ErrorMessage = GetLastSystemError()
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Token Implementation
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
std::ostream& operator<<(std::ostream& os, const Token& Token)
{
    return os << std::format("Token: {{ Type: {}, Lexeme: `{}`, Line: {}, Col: {} }}", ToString(Token.Type), Token.Lexeme, Token.Location.Line, Token.Location.Column);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// TokenizerError Implementation
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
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