#include <fstream>
#include <string>
#include <vector>
#include <expected>
#include <spanstream>
#include <unordered_set>

struct TokenDefinition
{
    std::string Lexeme;
    std::string Name;
};

static bool ShouldParseLine(std::string_view Line)
{
    return !Line.empty() && !Line.starts_with("//");
}

static std::expected<TokenDefinition, std::string> TryParseLine(std::string_view Line)
{
    std::ispanstream Input { Line };
    TokenDefinition Def;

    try
    {
        Input >> Def.Lexeme >> Def.Name;
        if (!Input.eof())
        {
            return std::unexpected { "too many fields" };
        }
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
    std::unordered_set<std::string> SeenTokenNames;
    std::vector<TokenDefinition>    Tokens;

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

    // Generate token enum
    std::string TokenEnumDefinition = "enum class EToken : unsigned\n{\n";
    for (const auto& Token : Tokens)
    {
        TokenEnumDefinition += std::format("\t{},\n", Token.Name);
    }
    TokenEnumDefinition += "\n\tNUM_TOKENS,\n};\n";
    Output << TokenEnumDefinition << "\n";

    // Generate TokensToLexemes table
    Output << "static inline const std::unordered_map<EToken, std::string_view> TokensToLexemes \n{";
    for (const auto& [Lexeme, Name] : Tokens)
    {
        auto LexemeRaw = std::format(R"_gen_(R"__({})__")_gen_", Lexeme);
        Output << "\n\t" << std::format("{{ EToken::{}, {} }},", Name, LexemeRaw);
    }
    Output << "\n};\n\n";

    // Generate LexemesToTokens table
    Output << "static inline const std::unordered_map<std::string_view, EToken> LexemesToTokens \n{";
    for (const auto& [Lexeme, Name] : Tokens)
    {
        auto LexemeRaw = std::format(R"_gen_(R"__({})__")_gen_", Lexeme);
        Output << "\n\t" << std::format("{{  {}, EToken::{} }},", LexemeRaw, Name);
    }
    Output << "\n};";

    return {};
}
