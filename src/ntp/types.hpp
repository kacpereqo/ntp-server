//
// Created by debilian on 26.12.2026.
//

#pragma once

#include <cstdint>
#include <spdlog/fmt/fmt.h>
#include <string_view>
#include <utility>

enum class LeapIndicator : uint8_t
{
    NoWarning                = 0,
    LastMinuteOfTheDayHas61s = 1,
    LastMinuteOfTheDayHas59s = 2,
    ClockUnsychronized       = 3,
};

enum class Mode : uint8_t
{
    Reserved              = 0,
    SymmetricActive       = 1,
    SymmetricPassive      = 2,
    Client                = 3,
    Server                = 4,
    BroadcastServer       = 5,
    BroadcastClient       = 6,
    ReservedForPrivateUse = 7,
};

template<>
struct fmt::formatter<LeapIndicator> : fmt::formatter<std::string_view>
{
    auto format(LeapIndicator v, format_context &ctx) const
    {
        std::string_view name = "Unknown";
        switch (v)
        {
            case LeapIndicator::NoWarning:
                name = "NoWarning";
                break;
            case LeapIndicator::LastMinuteOfTheDayHas61s:
                name = "LastMinuteOfTheDayHas61s";
                break;
            case LeapIndicator::LastMinuteOfTheDayHas59s:
                name = "LastMinuteOfTheDayHas59s";
                break;
            case LeapIndicator::ClockUnsychronized:
                name = "ClockUnsychronized";
                break;
        }
        return fmt::formatter<std::string_view>::format(fmt::format("{}({})", name, std::to_underlying(v)), ctx);
    }
};

template<>
struct fmt::formatter<Mode> : fmt::formatter<std::string_view>
{
    auto format(Mode v, format_context &ctx) const
    {
        std::string_view name = "Unknown";
        switch (v)
        {
            case Mode::Reserved:
                name = "Reserved";
                break;
            case Mode::SymmetricActive:
                name = "SymmetricActive";
                break;
            case Mode::SymmetricPassive:
                name = "SymmetricPassive";
                break;
            case Mode::Client:
                name = "Client";
                break;
            case Mode::Server:
                name = "Server";
                break;
            case Mode::BroadcastServer:
                name = "BroadcastServer";
                break;
            case Mode::BroadcastClient:
                name = "BroadcastClient";
                break;
            case Mode::ReservedForPrivateUse:
                name = "ReservedForPrivateUse";
                break;
        }
        return fmt::formatter<std::string_view>::format(fmt::format("{}({})", name, std::to_underlying(v)), ctx);
    }
};
