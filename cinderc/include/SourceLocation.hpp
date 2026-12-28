#pragma once
#include <filesystem>

struct SourceLocation
{
    std::filesystem::path Path;
    size_t Line;
    size_t Column;
};
