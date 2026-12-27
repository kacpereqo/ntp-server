//
// Created by debilian on 26.12.2026.
//

#pragma once

#include "header.hpp"
#include "types.hpp"
#include <span>

//                0                   1                   2                   3
//                0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//                |LI | VN  |Mode |    Stratum     |     Poll      |  Precision   |
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//                |                         Root Delay                            |
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//                |                         Root Dispersion                       |
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//                |                          Reference ID                         |
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//                |                                                               |
//                +                     Reference Timestamp (64)                  +
//                |                                                               |
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//                |                                                               |
//                +                      Origin Timestamp (64)                    +
//                |                                                               |
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//                |                                                               |
//                +                      Receive Timestamp (64)                   +
//                |                                                               |
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//                |                                                               |
//                +                      Transmit Timestamp (64)                  +
//                |                                                               |
//                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

struct RawHeader
{
    std::span<std::byte> data;

    // LI
    auto get_leap_indicator() const -> LeapIndicator;

    // VN
    auto get_version_number() const -> uint8_t;

    // Mode
    auto get_mode() const -> Mode;

    // Stratum
    auto get_stratum() const -> uint8_t;

    // Poll
    auto get_poll_exponent() const -> int8_t;

    //Precision
    auto get_precision_exponent() const -> int8_t;

    auto get_root_delay() const -> uint32_t;

    auto get_root_dispersion() const -> uint32_t;

    auto get_reference_id() const -> uint32_t;

    auto get_reference_timestamp() const -> uint64_t;

    auto get_origin_timestamp() const -> uint64_t;

    auto get_receive_timestamp() const -> uint64_t;

    auto get_transmit_timestamp() const -> uint64_t;

    auto to_header_packet() -> Header;
};
