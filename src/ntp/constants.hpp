//
// Created by debilian on 26.12.2026.
//

#pragma once


#include <cstddef>
#include <cstdint>

constexpr uint16_t PORT          = 123;
constexpr size_t NTP_PACKET_SIZE = 48;
constexpr size_t VERSION         = 4;
constexpr double TOLERANCE       = 15e-6;
constexpr size_t MIN_POLL        = 4;
constexpr size_t MAX_POLL        = 17;
constexpr size_t MAX_DISP        = 16;
constexpr double MIN_DISP        = 0.005;
constexpr size_t MAX_DIST        = 1;
constexpr size_t MAX_STRAT       = 16;
