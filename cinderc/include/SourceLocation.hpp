#pragma once
#include <string>

struct SourceLocation
{
    std::string Path {};
    size_t      Line   = 0;
    size_t      Column = 0;

    friend std::ostream& operator<<(std::ostream& os, const SourceLocation& Location);
    std::string ToString(bool bIncludePath = false) const;
};
