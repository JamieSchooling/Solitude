#pragma once

#include <cstdint>
#include <meta>
#include <string>

using TypeID = std::uint64_t;

// FNV-1a hash function
constexpr TypeID hash(std::string_view type_name)
{
    TypeID hash = 14695981039346656037ULL;

    for (char character : type_name)
    {
        hash ^= static_cast<unsigned char>(character);
        hash *= 1099511628211ULL;
    }

    return hash;
}

template <typename T>
constexpr TypeID get_type_id()
{
	static TypeID id = hash(std::meta::display_string_of(^^T));
	return id;
}