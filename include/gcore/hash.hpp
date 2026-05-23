#pragma once

#include <cstdint>
#include <string_view>

namespace gcore {

constexpr std::uint64_t fnv1a_offset = 14695981039346656037ull;
constexpr std::uint64_t fnv1a_prime = 1099511628211ull;

std::uint64_t hash_bytes(const void* data, std::size_t size, std::uint64_t seed = fnv1a_offset);
std::uint64_t hash_text(std::string_view text, std::uint64_t seed = fnv1a_offset);

template <typename T> std::uint64_t hash_value(const T& value, std::uint64_t seed = fnv1a_offset) {
    return hash_bytes(&value, sizeof(T), seed);
}

} // namespace gcore
