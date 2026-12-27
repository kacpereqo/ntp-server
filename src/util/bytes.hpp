//
// Created by debilian on 26.12.2026.
//

#pragma once

#include <bit>
#include <cstring>
#include <span>

template<typename T>
constexpr auto bytes_to(std::span<const std::byte> bytes) -> T
{
    T value{};
    std::memcpy(&value, bytes.data(), sizeof(T));
    return value;
}