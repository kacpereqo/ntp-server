//
// Created by debilian on 26.12.2026.
//

#pragma once

#include "packet.hpp"
#include <span>
#include <spdlog/spdlog.h>


struct RawPacket
{
    std::span<std::byte> data;

    auto to_packet() -> Packet;
};
