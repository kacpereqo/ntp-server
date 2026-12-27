//
// Created by debilian on 26.12.2026.
//

#pragma once

#include "extension_field.hpp"
#include "header.hpp"
#include <array>
#include <optional>
#include <vector>

struct Packet
{
    Header header{};
    std::vector<ExtensionField> extension_fields{};
    std::optional<uint32_t> key_identifier{};
    std::optional<std::array<uint8_t, 16>> digest{};

    auto process() -> void
    {
    }

    auto serialize() -> std::vector<std::byte>
    {
        return {};
    }
};