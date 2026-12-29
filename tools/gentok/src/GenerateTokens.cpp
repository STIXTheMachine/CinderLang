#include <fstream>
#include <string>
#include <vector>
#include <expected>
#include <spanstream>
#include <unordered_set>
#include "util/EnumToString.hpp"

enum class EGeneratedTokenType
{
    Keyword,
    Punctuation
};

struct GeneratedToken
{
    EGeneratedTokenType Type;
    std::string Lexeme;
    std::string Name;
};

static bool ShouldParseLine(std::string_view Line)
{
    return !Line.empty();
}

static std::expected<GeneratedToken, std::string> TryParseLine(std::string_view Line)
{
    std::ispanstream Input { Line };
    GeneratedToken Def;

    try
    {
        std::string TypeID;
        Input >> TypeID >> Def.Lexeme >> Def.Name;

        if (!Input.eof()) { return std::unexpected { "too many fields" }; }

        if      (TypeID == "Keyword")     { Def.Type = EGeneratedTokenType::Keyword; }
        else if (TypeID == "Punctuation") { Def.Type = EGeneratedTokenType::Punctuation; }
        else { return std::unexpected { std::format("invalid TypeID {}", TypeID) }; }
    }
    catch (const std::exception& e)
    {
        return std::unexpected { e.what() };
    }

    return Def;
}

static std::expected<std::vector<GeneratedToken>, std::string> ParseDefinitionFile(std::ifstream& Input)
{
    std::unordered_set<std::string> SeenLexemes;
    std::unordered_set<std::string> SeenTokenNames;
    std::vector<GeneratedToken>    Tokens;

    std::string Line;
    while (std::getline(Input, Line))
    {
        if (!ShouldParseLine(Line)) continue;

        auto ParseResult = TryParseLine(Line);

        if (!ParseResult)
        {
            return std::unexpected {
                std::format("ERROR: Failed to generate tokens: could not parse line `{}`.\n"
                            "Reason: {}",
                            Line,
                            ParseResult.error()
                )
            };
        }

        const auto Token = ParseResult.value();

        if (const bool bLexemeOk = SeenLexemes.insert(Token.Lexeme).second; !bLexemeOk)
        {
            return std::unexpected {
                std::format("Failed to generate Token for definition `{}`\n"
                   "Reason: duplicate lexeme",
                   Line
                )
            };
        }

        if (const bool bNameOk = SeenTokenNames.insert(Token.Name).second; !bNameOk)
        {
            return std::unexpected {
                std::format("Failed to generate Token for definition `{}`\n"
                   "Reason: duplicate name",
                   Line
                )
            };
        }

        Tokens.push_back(Token);
    }

    return Tokens;
}

std::expected<void, std::string> GenerateTokens(std::ifstream& Input, std::ofstream& Output)
{
    std::vector<GeneratedToken> Tokens;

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

    // Generate token enum
    std::string TokenEnumDefinition = "enum class EToken : unsigned\n{\n";
    for (const auto& Token : Tokens)
    {
        TokenEnumDefinition += std::format("\t{}_{},\n", ToString(Token.Type), Token.Name);
    }
    TokenEnumDefinition += "\n\tNUM_TOKENS,\n};\n";
    Output << TokenEnumDefinition << "\n";

    // Generate Keywords array
    Output << "static inline constexpr FixedLexemeToken Keywords[] \n{";
    for (const auto& Token : Tokens)
    {
        if (Token.Type == EGeneratedTokenType::Keyword) { Output << std::format("\n\t{{ ETokenType::Keyword, R\"__({})__\" }},", Token.Lexeme); }
    }
    Output << "\n};\n\n";

    // Generate Punctuation array
    Output << "static inline constexpr FixedLexemeToken Punctuation[] \n{";
    for (const auto& Token : Tokens)
    {
        if (Token.Type == EGeneratedTokenType::Punctuation) { Output << std::format("\n\t{{ ETokenType::Punctuation, R\"__({})__\" }},", Token.Lexeme); }
    }
    Output << "\n};\n\n";

    return {};
}
