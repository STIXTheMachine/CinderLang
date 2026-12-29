#include <fstream>
#include <string>
#include <vector>
#include <expected>
#include <spanstream>
#include <unordered_set>
#include "util/EnumToString.hpp"

struct TokenDefinition
{
    std::string Type;
    std::string Lexeme;
    std::string Name;
};

static bool ShouldParseLine(std::string_view Line)
{
    return !Line.empty();
}

static std::expected<TokenDefinition, std::string> TryParseLine(std::string_view Line)
{
    std::ispanstream Input { Line };
    TokenDefinition Def;

    try
    {
        Input >> Def.Type >> Def.Lexeme >> Def.Name;
        if (!Input.eof()) { return std::unexpected { "too many fields" }; }
    }
    catch (const std::exception& e)
    {
        return std::unexpected { e.what() };
    }

    return Def;
}

static std::expected<std::vector<TokenDefinition>, std::string> ParseDefinitionFile(std::ifstream& Input)
{
    std::unordered_set<std::string> SeenLexemes;
    std::unordered_set<std::string> SeenNames;
    std::vector<TokenDefinition>    Definitions;

    std::string Line;
    while (std::getline(Input, Line))
    {
        if (!ShouldParseLine(Line)) continue;

        auto ParseResult = TryParseLine(Line);

        if (!ParseResult)
        {
            return std::unexpected { std::format("ERROR: Failed to generate tokens: could not parse line `{}`.\n" "Reason: {}", Line, ParseResult.error() ) };
        }

        const auto ParsedDefinition = ParseResult.value();

        if (!SeenLexemes.insert(ParsedDefinition.Lexeme).second)
        {
            return std::unexpected { std::format("Failed to generate Token for definition `{}`\n" "Reason: duplicate lexeme", Line ) };
        }
        if (!SeenNames.insert(ParsedDefinition.Name).second)
        {
            return std::unexpected { std::format("Failed to generate Token for definition `{}`\n" "Reason: duplicate name", Line ) };
        }

        Definitions.push_back(ParsedDefinition);
    }

    return Definitions;
}

std::expected<void, std::string> GenerateTokens(std::ifstream& Input, std::ofstream& Output)
{
    std::vector<TokenDefinition> Tokens;

    if (auto ParseResult = ParseDefinitionFile(Input); !ParseResult)
    {
        return std::unexpected { ParseResult.error() };
    }
    else
    {
        Tokens = std::move(ParseResult.value());
    }

    Output << "#pragma once \n\n";
    const char* Headers[] = { "string_view", "unordered_map" };

    for (const auto Header : Headers)
    {
        Output << std::format("#include <{}>\n", Header);
    }
    Output << "\n";

    Output << "enum class ETokenType : unsigned \n{";
    Output << "\n\tNone,";
    for (const auto& Token : Tokens)
    {
        if (Token.Type == "Punctuation") { Output << std::format("\n\tPunctuation_{},", Token.Name); }
    }
    for (const auto& Token : Tokens)
    {
        if (Token.Type == "Keyword") { Output << std::format("\n\tKeyword_{},", Token.Name); }
    }
    for (const auto& Token : Tokens)
    {
        if (Token.Type == "Literal") { Output << std::format("\n\t{},", Token.Name); }
    }
    Output << "\n\tIntLiteral_Binary,";
    Output << "\n\tIntLiteral_Octal,";
    Output << "\n\tIntLiteral_Decimal,";
    Output << "\n\tIntLiteral_Hex,";
    Output << "\n\tFloatLiteral,";
    Output << "\n\tStringLiteral,";
    Output << "\n\tIdentifier,";
    Output << "\n\tInvalid,";
    Output << "\n\tEndOfFile,";
    Output << "\n};";
    Output << "\n\n";

    Output << "struct FixedToken { std::string_view Lexeme; ETokenType Type; };\n\n";

    // Generate keywords array
    Output << "static inline constexpr FixedToken Keywords[] \n{";
    for (const auto& Token : Tokens)
    {
        if (Token.Type == "Keyword") { Output << std::format("\n\t{{ .Lexeme = R\"__({})__\", .Type = ETokenType::Keyword_{} }},", Token.Lexeme, Token.Name); }
    }
    Output << "\n};\n\n";

    // Generate Punctuation array
    Output << "static inline constexpr FixedToken Punctuation[] \n{";
    for (const auto& Token : Tokens)
    {
        if (Token.Type == "Punctuation") { Output << std::format("\n\t{{ .Lexeme = R\"__({})__\", .Type = ETokenType::Punctuation_{} }},", Token.Lexeme, Token.Name); }
    }
    Output << "\n};\n\n";

    // Generate Literals array
    Output << "static inline constexpr FixedToken Literals[] \n{";
    for (const auto& Token : Tokens)
    {
        if (Token.Type == "Literal") { Output << std::format("\n\t{{ .Lexeme = R\"__({})__\", .Type = ETokenType::{} }},", Token.Lexeme, Token.Name); }
    }
    Output << "\n};\n\n";

    return {};
}
