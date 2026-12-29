#include <iostream>
#include <fstream>
#include <vector>
#include <meta>
#include "Token.hpp"

template<typename E>
requires std::is_enum_v<E>

constexpr std::string_view EumToString(E Enum)
{
    template for (constexpr auto e : std::define_static_array(std::meta::enumerators_of(^^E)))
    {
        if (Enum == [:e:])
        {
            return std::meta::identifier_of(e);
        }
    }

    return "<unknown>";
}

int main()
{
    std::ifstream InputFile { "../../cinderc/test-programs/token_test.txt" };

    if (!InputFile.is_open()) return -1;

    std::istreambuf_iterator It { InputFile };
    std::string Contents { It, {} };

    std::cout << Contents << '\n';

    auto Start = Contents.begin();

    std::vector<EToken> Tokens;

    std::cout << "cinderc\n";

    return 0;
}
