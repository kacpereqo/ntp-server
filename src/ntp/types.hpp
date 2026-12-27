//
// Created by debilian on 26.12.2026.
//

#pragma once

#include <cstdint>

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