#include <iostream>
#include <fstream>
#include <vector>
#include <optional>
#include "Tokenizer.hpp"


int main()
{
    std::cout << "cinderc\n";

    std::ifstream InputFile { "../../cinderc/test-programs/integer_literals.txt" };

    if (!InputFile.is_open())
    {
        std::cout << "Could not open file\n";
        return -1;
    }



    return 0;
}
