#include <iostream>
#include <fstream>
#include <vector>
#include <meta>
#include "Token.hpp"


int main()
{
    std::ifstream InputFile { "../../cinderc/test-programs/token_test.txt" };

    if (!InputFile.is_open()) return -1;

    std::istreambuf_iterator It { InputFile };
    std::string Contents { It, {} };

    std::cout << Contents << '\n';

    auto Start = Contents.begin();

    std::vector<Token> Tokens;

    std::cout << "cinderc\n";

    return 0;
}
