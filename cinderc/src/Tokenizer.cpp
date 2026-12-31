#include "Tokenizer.hpp"
#include <filesystem>
#include <algorithm>
#include <string_view>
#include <iostream>
#include <ranges>
#include <system_error>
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

constexpr auto IdentifierRegex     = ctll::fixed_string { R"__(^[a-zA-Z_][a-zA-Z_0-9]*$)__" };
constexpr auto BinaryLiteralRegex  = ctll::fixed_string { R"__(^0[bB][01]+$)__" };
constexpr auto OctalLiteralRegex   = ctll::fixed_string { R"__(^0[oO][0-7]+$)__" };
constexpr auto DecimalLiteralRegex = ctll::fixed_string { R"__((^0[dD])?[0-9]+$)__" };
constexpr auto HexLiteralRegex     = ctll::fixed_string { R"__(^0[xX][0-9a-fA-F]+$)__" };
constexpr auto FloatLiteralRegex   = ctll::fixed_string { R"__(^([0-9]*)?.[0-9]*$)__" };

bool IsIdentifier(std::string_view Lexeme)     { return ctre::match<IdentifierRegex>(Lexeme); }
bool IsBinaryLiteral(std::string_view Lexeme)  { return ctre::match<BinaryLiteralRegex>(Lexeme); }
bool IsOctalLiteral(std::string_view Lexeme)   { return ctre::match<OctalLiteralRegex>(Lexeme); }
bool IsDecimalLiteral(std::string_view Lexeme) { return ctre::match<DecimalLiteralRegex>(Lexeme); }
bool IsHexLiteral(std::string_view Lexeme)     { return ctre::match<HexLiteralRegex>(Lexeme); }
bool IsFloatLiteral(std::string_view Lexeme)   { return ctre::match<FloatLiteralRegex>(Lexeme); }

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