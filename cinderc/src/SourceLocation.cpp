#include "SourceLocation.hpp"

#include <format>

std::ostream& operator<<(std::ostream& os, const SourceLocation& Location)
{
    return os << Location.ToString(true);
}

std::string SourceLocation::ToString(bool bIncludePath) const
{
    return bIncludePath ? std::format("{}:{}:{}",Path,Line,Column) : std::format("{}:{}",Line,Column);
}
