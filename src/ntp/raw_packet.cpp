//
// Created by debilian on 26.12.2026.
//

#include "raw_packet.hpp"
#include "raw_header.hpp"
#include <array>
#include <bit>

auto RawPacket::to_packet() -> Packet
{
    RawHeader raw_header{data};
    Header header = raw_header.to_header_packet();

    std::vector<ExtensionField> extension_fields{};

    std::optional<uint64_t> key_identifier{std::nullopt};
    std::optional<std::array<uint8_t, 16>> digest{std::nullopt};

    Packet result{
            .header           = header,
            .extension_fields = extension_fields,
            .key_identifier   = key_identifier,
            .digest           = digest,
    };

    return result;
}
