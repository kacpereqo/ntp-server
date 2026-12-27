//
// Created by debilian on 26.12.2026.
//

#include "raw_header.hpp"
#include "../util/bytes.hpp"
#include <bit>
#include <spdlog/spdlog.h>

// LI
auto RawHeader::get_leap_indicator() const -> LeapIndicator
{
    constexpr std::byte LEAP_INDICATOR_MASK{0b1100'0000};
    return static_cast<LeapIndicator>((data[0] & LEAP_INDICATOR_MASK) >> 6);
}
// VN
auto RawHeader::get_version_number() const -> uint8_t
{
    constexpr std::byte VERSION_NUMBER_MASK{0b0011'1000};
    return static_cast<uint8_t>(data[0] & VERSION_NUMBER_MASK) >> 3;
}

// Mode
auto RawHeader::get_mode() const -> Mode
{
    constexpr std::byte MODE_MASK{0b0000'0111};
    return static_cast<Mode>(data[0] & MODE_MASK);
}

// Stratum
auto RawHeader::get_stratum() const -> uint8_t
{
    return static_cast<uint8_t>(data[1]);
}

// Poll
auto RawHeader::get_poll_exponent() const -> int8_t
{
    return static_cast<int8_t>(data[2]);
}

//Precision
auto RawHeader::get_precision_exponent() const -> int8_t
{
    return static_cast<int8_t>(data[3]);
}

auto RawHeader::get_root_delay() const -> uint32_t
{
    auto little_endian_value = bytes_to<uint32_t>({&data[4], 4});
    return std::byteswap(little_endian_value);
}

auto RawHeader::get_root_dispersion() const -> uint32_t
{
    auto little_endian_value = bytes_to<uint32_t>({&data[8], 4});
    return std::byteswap(little_endian_value);
}

auto RawHeader::get_reference_id() const -> uint32_t
{
    auto little_endian_value = bytes_to<uint32_t>({&data[12], 4});
    return std::byteswap(little_endian_value);
}

auto RawHeader::get_reference_timestamp() const -> uint64_t
{
    auto little_endian_value = bytes_to<uint64_t>({&data[16], 8});
    return std::byteswap(little_endian_value);
}

auto RawHeader::get_origin_timestamp() const -> uint64_t
{
    auto little_endian_value = bytes_to<uint64_t>({&data[24], 8});
    return std::byteswap(little_endian_value);
}

auto RawHeader::get_receive_timestamp() const -> uint64_t
{
    auto little_endian_value = bytes_to<uint64_t>({&data[32], 8});
    return std::byteswap(little_endian_value);
}

auto RawHeader::get_transmit_timestamp() const -> uint64_t
{
    auto little_endian_value = bytes_to<uint64_t>({&data[40], 8});
    return std::byteswap(little_endian_value);
}

auto RawHeader::to_header_packet() -> Header
{
    Header result{
            .leap_indicator      = this->get_leap_indicator(),
            .mode                = this->get_mode(),
            .version_number      = this->get_version_number(),
            .stratum             = this->get_stratum(),
            .poll_exponent       = this->get_poll_exponent(),
            .precision_exponent  = this->get_precision_exponent(),
            .root_delay          = this->get_root_delay(),
            .root_dispersion     = this->get_root_dispersion(),
            .reference_id        = this->get_reference_id(),
            .reference_timestamp = this->get_reference_timestamp(),
            .origin_timestamp    = this->get_origin_timestamp(),
            .receive_timestamp   = this->get_receive_timestamp(),
            .transmit_timestamp  = this->get_transmit_timestamp()};

    spdlog::debug("Header={}", result);

    return result;
}
