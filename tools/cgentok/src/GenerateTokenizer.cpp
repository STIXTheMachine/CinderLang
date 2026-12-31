#include <fstream>
#include <string>
#include <vector>
#include <expected>
#include <filesystem>
#include <meta>
#include "util/SystemError.hpp"
#include <print>
#include <ranges>
#include "ctre.hpp"

namespace
{
    template<typename DefStruct>
    requires requires
    {
        requires std::same_as<std::remove_cvref_t<decltype(DefStruct::Category)>, std::string>;
        requires !std::is_member_pointer_v<decltype(&DefStruct::Category)>;
    }
    std::optional<DefStruct&> TryParseAndEmplace(std::string_view Line, std::vector<DefStruct>& Defs)
    {
        static constexpr auto Fields = std::define_static_array(
            std::meta::nonstatic_data_members_of(
                ^^DefStruct,
                std::meta::access_context::unchecked()
            )
        );

        std::vector<std::string_view> Split
            = ctre::split<R"(\s+)">(Line)
            | std::views::transform([] (auto&& Match) { return Match.to_view(); })
            | std::ranges::to<std::vector>();

        if (Split.size() != Fields.size() + 1 || Split[0] != DefStruct::Category)
        {
            return { };
        }

        auto Result = Defs.emplace_back();

        size_t Idx = 1;
        template for (constexpr auto f : Fields | std::views::drop(1))
        {
            Result.[:f:] = Split[Idx++];
        }

        return std::optional<DefStruct&> { Result };
    }

    struct FixedTokenDefinition
    {
        std::string Type;
        std::string Lexeme;
        std::string Name;
        std::string Enumerator() const { return std::format("{}_{}", Type, Name); }

        static constexpr std::string Category { "FixedToken" };
    };

    struct RegexTokenDefinition
    {
        std::string Name;
        std::string Regex;

        static constexpr std::string Category { "RegexToken" };
    };

    struct SpecialTokenDefinition
    {
        std::string Name;
        static constexpr std::string Category { "SpecialToken" };
    };

    static std::expected<void, std::string> ParseDefinitionFile(
        std::ifstream& Input,
        std::vector<FixedTokenDefinition>&   FixedTokens,
        std::vector<RegexTokenDefinition>&   RegexTokens,
        std::vector<SpecialTokenDefinition>& SpecialTokens
    )
    {
        // TODO: re add sensible checks for duplicates, but I can't be assed right now

        std::vector<FixedTokenDefinition>   OutFixedTokens;
        std::vector<RegexTokenDefinition>   OutRegexTokens;
        std::vector<SpecialTokenDefinition> OutSpecialTokens;

        std::string Line;
        while (std::getline(Input, Line))
        {
            TryParseAndEmplace(Line, OutFixedTokens);
            TryParseAndEmplace(Line, OutRegexTokens);
            TryParseAndEmplace(Line, OutSpecialTokens);
        }

        std::swap(OutFixedTokens,   FixedTokens);
        std::swap(OutSpecialTokens, SpecialTokens);
        std::swap(OutRegexTokens,   RegexTokens);
        return {};
    }
}

std::expected<void, std::string> GenerateTokenizer(const std::filesystem::path& InputFilePath, const std::filesystem::path& OutputDirectory)
{
    // Open input file
    std::ifstream InputFile { InputFilePath };
    if (!InputFile.is_open())
    {
        return std::unexpected { std::format("Failed to open file {}\nError: {}", weakly_canonical(InputFilePath), GetLastSystemError()) };
    }

    // Open output file
    std::filesystem::path OutputFilePath = OutputDirectory / "include/Token.generated.hpp";
    std::ofstream OutputFile { OutputFilePath, std::ios::trunc };
    if (!OutputFile.is_open())
    {
        return std::unexpected { std::format("Failed to open file {}\nError: {}", weakly_canonical(OutputFilePath), GetLastSystemError()) };
    }

    std::println("Generating tokens from {}...", weakly_canonical(InputFilePath).make_preferred().string());
    std::println("Output file: {}", weakly_canonical(OutputFilePath).make_preferred().string());

    std::vector<FixedTokenDefinition>   FixedTokens;
    std::vector<RegexTokenDefinition>   RegexTokens;
    std::vector<SpecialTokenDefinition> SpecialTokens;

    if (auto ParseResult = ParseDefinitionFile(InputFile, FixedTokens, RegexTokens, SpecialTokens); !ParseResult)
    {
        return std::unexpected { ParseResult.error() };
    }

    OutputFile << "#pragma once \n\n";
    const char* Headers[] = { "string_view", "unordered_map" };

    for (const auto Header : Headers)
    {
        OutputFile << std::format("#include <{}>\n", Header);
    }
    OutputFile << "\n";

    OutputFile << "enum class ETokenType : unsigned \n{";
    OutputFile << "\n\tNone,";
    for (const auto& Token : FixedTokens)
    {
        if (Token.Type == "Regex") continue;
        OutputFile << std::format("\n\t{}_{},", Token.Type, Token.Name);
    }
    OutputFile << "\n\tIntLiteral_Binary,";
    OutputFile << "\n\tIntLiteral_Octal,";
    OutputFile << "\n\tIntLiteral_Decimal,";
    OutputFile << "\n\tIntLiteral_Hex,";
    OutputFile << "\n\tFloatLiteral,";
    OutputFile << "\n\tStringLiteral,";
    OutputFile << "\n\tIdentifier,";
    OutputFile << "\n\tInvalid,";
    OutputFile << "\n\tEndOfFile,";
    OutputFile << "\n};";
    OutputFile << "\n\n";

    OutputFile << "struct FixedToken { std::string_view Lexeme; ETokenType Type; };\n\n";

    // Generate keywords array
    OutputFile << "static inline constexpr FixedToken Keywords[] \n{";
    for (const auto& Token : FixedTokens)
    {
        if (Token.Type == "Keyword") { OutputFile << std::format("\n\t{{ .Lexeme = R\"__({})__\", .Type = ETokenType::{} }},", Token.Lexeme, Token.Enumerator()); }
    }
    OutputFile << "\n};\n\n";

    // Generate Punctuation array
    OutputFile << "static inline constexpr FixedToken Punctuators[] \n{";
    for (const auto& Token : FixedTokens)
    {
        if (Token.Type == "Punctuation") { OutputFile << std::format("\n\t{{ .Lexeme = R\"__({})__\", .Type = ETokenType::{} }},", Token.Lexeme, Token.Enumerator()); }
    }
    OutputFile << "\n};\n\n";

    // Generate Literals array
    OutputFile << "static inline constexpr FixedToken Operators[] \n{";
    for (const auto& Token : FixedTokens)
    {
        if (Token.Type == "Operator") { OutputFile << std::format("\n\t{{ .Lexeme = R\"__({})__\", .Type = ETokenType::{} }},", Token.Lexeme, Token.Enumerator()); }
    }
    OutputFile << "\n};\n\n";

    return {};
}
