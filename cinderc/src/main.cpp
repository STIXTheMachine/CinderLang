#include <iostream>
#include <fstream>
#include <vector>
#include <optional>
#include "Tokenizer.hpp"

std::filesystem::path TestDirectory = { "../../cinderc/test-programs" };

int main()
{
    std::cout << "cinderc\n";

    auto Result = TokenizeFile(TestDirectory / "token_test.txt");

    if (!Result)
    {
        std::cout << Result.error();
        return -1;
    }

    return 0;
}
