//
// Created by debilian on 26.12.2026.
//

#pragma once

#include <cstdint>
#include <vector>

struct ExtensionField
{
    uint16_t field_type;
    uint16_t length;
    std::vector<uint8_t> value;
};