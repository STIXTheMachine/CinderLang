//
// Created by jsoar on 6/10/2026.
//
#include <expected>
#include <print>
#include <fstream>
#include <filesystem>

std::expected<void, std::string> GenerateTokenizer(const std::filesystem::path& InputFilePath, const std::filesystem::path& OutputDirectory);

int main(int argc, char* argv[])
{
    std::println("\n================ [cgentok] Generating Tokenizer... ================");

    // Check arguments
    if (argc < 3)
    {
        std::println("Please specify both the input file and output directory.");
        std::println("Example: cgentok ../../../spec/foo.def ../../generated");
        return -1;
    }

    // Generate tokens
    if (auto Res = GenerateTokenizer(argv[1], argv[2]); !Res)
    {
        std::println("{}", Res.error());
        std::println("================ [cgentok] Generation Failed! ================\n");
        return 1;
    }

    std::println("================ [cgentok] Tokenizer Generated! ================\n");
    return 0;
}