#include <iostream>
#include <fstream>
#include <vector>
#include <optional>
#include "Token.hpp"


int main()
{
    std::cout << "cinderc\n";

    std::ifstream InputFile { "../../cinderc/test-programs/integer_literals.txt" };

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
    size_t Line = 1;
    size_t Column = 1;

    while (Start != Contents.cend())
    {
        // Skip past whitespace
        while (std::isspace(*Start) && Start != Contents.cend())
        {
            ++Start;
            if (*Start == '\n')
            {
                ++Line;
                Column = 1;
            }
            else
            {
                ++Column;
            }
        }
        End = Start;
        while (!std::isspace(*End) && End != Contents.cend()) { ++End; } // Scan to end of chunk of nonspace characters
        std::string_view Chunk { Start, End };

        // Maximal munch by moving left from End until something successfully tokenizes
        auto MunchEnd = End;
        bool bSuccess = false;
        while (MunchEnd != Start)
        {
            std::string_view Munch = { Start, MunchEnd };
            if (auto Result = TryTokenize(Munch))
            {
                auto Token = Result.value();
                Token.Location.Line = Line;
                Token.Location.Column = Column;
                Tokens.push_back(Token);

                Column += MunchEnd - Start;
                Start = MunchEnd;
                bSuccess = true;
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
        Tokens.push_back( Token { .Type = ETokenType::EndOfFile, .Location { .Line = Line, .Column = Column } } );
    }

    for (const auto& Token : Tokens)
    {
        std::cout << Token << '\n';
    }

    return 0;
}
