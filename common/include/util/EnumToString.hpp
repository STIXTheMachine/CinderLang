#pragma once
#include <meta>

template<typename E>
requires std::is_enum_v<E>
constexpr std::string_view ToString(E Enum)
{
    template for (constexpr auto e : std::define_static_array(std::meta::enumerators_of(^^E)))
    {
        if (Enum == [:e:])
        {
            return std::meta::identifier_of(e);
        }
    }

    return "<unknown>";
}