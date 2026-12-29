#include <iostream>
#include <fstream>
#include <vector>
#include <optional>
#include "Token.hpp"

std::optional<Token> TryTokenize(std::string_view Lexeme)
{
    return TryTokenizeAsPunctuation(Lexeme)
            .or_else([&] { return TryTokenizeAsKeyword(Lexeme); })
            .or_else([&] { return { Token { .Type = ETokenType::Invalid, .Lexeme = std::string { Lexeme } } }; });
}

int main()
{
    std::cout << "cinderc\n";

    std::ifstream InputFile { "../../cinderc/test-programs/token_test.txt" };

    if (!InputFile.is_open())
    {
        std::cout << "Could not open file\n";
        return -1;
    }

    const std::istreambuf_iterator It { InputFile };
    const std::string Contents { It, {} };
    std::vector<Token> Tokens;

    std::cout << Contents << '\n';

    auto Start = Contents.cbegin();
    auto End = Start;

    while (Start != Contents.cend())
    {
        while (std::isspace(*Start) && Start != Contents.cend()) { ++Start; } // Skip past whitespace
        End = Start;
        while (!std::isspace(*End) && End != Contents.cend()) { ++End; } // Scan to end of chunk of nonspace characters
        std::string_view Chunk { Start, End };

        std::cout << "Attempting to tokenize: " << Chunk << '\n';

        // Maximal munch by moving left from End until something successfully tokenizes
        auto MunchEnd = End;
        bool bSuccess = false;
        while (true)
        {
            std::string_view Munch = { Start, MunchEnd };
            if (auto Result = TryTokenize(Munch))
            {
                Tokens.push_back(Result.value());
                Start = MunchEnd;
                bSuccess = true;
                std::cout << "Munched " << Munch << '\n';
                break;
            }
            --MunchEnd;
        };

        // Something failed to tokenize properly
        if (!bSuccess)
        {
            Tokens.push_back(Token { .Type = ETokenType::Invalid });
            std::cout << "Failed to tokenize " << Chunk << '\n';
            return -1;
        }
    }

    if (Start == Contents.cend())
    {
        Tokens.push_back( Token { .Type = ETokenType::EndOfFile } );
    }

    return 0;
}
