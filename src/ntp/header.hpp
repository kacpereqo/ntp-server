//
// Created by debilian on 26.12.2026.
//

#pragma once

#include "types.hpp"
#include <spdlog/fmt/fmt.h>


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

template<>
struct fmt::formatter<Header>
{
    constexpr auto parse(format_parse_context &ctx) { return ctx.begin(); }

    auto format(const Header &v, format_context &ctx) const
    {
        return fmt::format_to(ctx.out(),
                              "leap_indicator={} version_number={} mode={} stratum={} "
                              "poll_exponent={} precision_exponent={} "
                              "root_delay={:#010x} root_dispersion={:#010x} reference_id={:#010x} "
                              "reference_timestamp={:#018x} origin_timestamp={:#018x} "
                              "receive_timestamp={:#018x} transmit_timestamp={:#018x}",
                              v.leap_indicator,
                              v.version_number,
                              v.mode,
                              v.stratum,
                              v.poll_exponent,
                              v.precision_exponent,
                              v.root_delay,
                              v.root_dispersion,
                              v.reference_id,
                              v.reference_timestamp,
                              v.origin_timestamp,
                              v.receive_timestamp,
                              v.transmit_timestamp);
    }
};