#pragma once
#include <system_error>

inline std::string GetLastSystemError()
{
    return std::generic_category().message(errno);
}