#include "Tokenizer.hpp"
#include "ctre.hpp"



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