//
// Created by jsoar on 6/10/2026.
//
#include <expected>
#include <print>
#include <iostream>
#include <fstream>
#include <filesystem>

std::expected<void, std::string> GenerateTokens(std::ifstream& Input, std::ofstream& Output);

int main(int argc, char* argv[])
{
    std::println("\n================ [cgentok] Generating Tokens... ================");

    // Ensure we have the proper arguments
    if (argc < 3)
    {
        std::println("Please specify both the input and output filepaths.");
        return -1;
    }

    // Validate input file path and open stream
    const std::filesystem::path InputFilePath { argv[1] };
    if (!exists(InputFilePath))
    {
        std::println(std::cerr, "{} not found", weakly_canonical(InputFilePath).string());
        return -1;
    }
    std::println("Generating tokens from {}...", weakly_canonical(InputFilePath).string());
    std::ifstream InputFile { InputFilePath };

    // Validate output file path and open stream
    const std::filesystem::path OutputFilePath { argv[2] };
    if (!exists(OutputFilePath))
    {
        std::filesystem::create_directories(OutputFilePath.parent_path());
    }
    std::println("Output: {}", weakly_canonical(OutputFilePath).string());
    if (exists(OutputFilePath))
    {
        std::filesystem::remove(OutputFilePath);
    }
    std::ofstream OutputFile { OutputFilePath, std::ios::app };

    // Generate tokens
    if (auto Res = GenerateTokens(InputFile, OutputFile); !Res)
    {
        std::println("{}", Res.error());
        std::println("================ [cgentok] Generation Failed! ================\n");
        return 1;
    }

    std::println("================ [cgentok] Tokens Generated! ================\n");
    return 0;
}