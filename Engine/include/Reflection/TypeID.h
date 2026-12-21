#pragma once

#include <cstdint>
#include <meta>
#include <string>

using TypeID = std::uint64_t;

// FNV-1a hash function
constexpr TypeID Hash(std::string_view str)
{
    TypeID hash = 14695981039346656037ull;

    for (char character : str)
    {
        hash ^= static_cast<unsigned char>(character);
        hash *= 1099511628211ull;
    }

    return hash;
}

template <typename T>
constexpr TypeID GetTypeID()
{
	static TypeID ID = Hash(std::meta::display_string_of(^^T));
	return ID;
}