//
// Created by debilian on 26.12.2026.
//

#pragma once

#include "types.hpp"

struct Header
{
    LeapIndicator leap_indicator;
    Mode mode;
    uint8_t version_number;
    uint8_t stratum;
    int8_t poll_exponent;
    int8_t precision_exponent;
    uint32_t root_delay;
    uint32_t root_dispersion;
    uint32_t reference_id;
    uint64_t reference_timestamp;
    uint64_t origin_timestamp;
    uint64_t receive_timestamp;
    uint64_t transmit_timestamp;
};