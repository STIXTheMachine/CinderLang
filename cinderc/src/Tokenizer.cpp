#include "Tokenizer.hpp"
#include <algorithm>
#include "ctre.hpp"

namespace
{
    bool IsValidIdentifier(std::string_view Lexeme)
    {
        return ctre::match<"^[a-zA-Z_][a-zA-Z0-9_]+$">(Lexeme);
    }

    bool IsValidEscapeSequence(std::string_view Lexeme)
    {
        static constexpr std::string_view EscapeSequences[] = {
            R"(\")", R"(\')", R"(\0)", R"(\\)", R"(\a)", R"(\b)", R"(\e)", R"(\f)", R"(\n)", R"(\r)", R"(\t)", R"(\v)",
        };

        return std::ranges::any_of(EscapeSequences, [&](std::string_view Sequence) { return Sequence == Lexeme; });
    }

    bool IsValidStringLiteral(std::string_view Lexeme)
    {
    }
}

TokenizeResult TokenizeFile(std::ifstream& File)
{
    const std::istreambuf_iterator ReadIn   { File };
    const std::string              Contents { ReadIn, {} };
    const std::string_view         View     { Contents };

    auto Cursor = View.begin();

    while (Cursor != View.end())
    {
        while (std::isspace(*Cursor)) { ++Cursor; }
        auto Foo = Cursor;


    }

    return std::unexpected { "Tokenizer is brokenizer :(" };
}