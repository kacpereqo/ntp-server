//
// Created by debilian on 26.12.2026.
//

#pragma once

#include "ntp_time.hpp"
#include <arpa/inet.h>
#include <array>
#include <cstddef>
#include <cstring>
#include <netinet/in.h>
#include <optional>
#include <span>
#include <spdlog/fmt/fmt.h>


struct ReceiveDatagram
{
    std::span<std::byte> payload;
    NTPTime::TimestampFormat receive_timestamp;
    sockaddr sender;
};

template<>
struct fmt::formatter<ReceiveDatagram>
{
    constexpr auto parse(format_parse_context &ctx) { return ctx.begin(); }

    auto format(const ReceiveDatagram &v, format_context &ctx) const
    {
        std::array<char, INET_ADDRSTRLEN> ip_str{};
        uint16_t port = 0;

        if (v.sender.sa_family == AF_INET)
        {
            sockaddr_in sender_in{};
            std::memcpy(&sender_in, &v.sender, sizeof(sender_in));
            inet_ntop(AF_INET, &sender_in.sin_addr, ip_str.data(), ip_str.size());
            port = ntohs(sender_in.sin_port);
        }

        return fmt::format_to(ctx.out(),
                              "payload={}B sender={}:{} receive_timestamp={:#010x}.{:#010x}",
                              v.payload.size(),
                              ip_str.data(),
                              port,
                              v.receive_timestamp.seconds,
                              v.receive_timestamp.fraction);
    }
};

struct Timestamp
{
};

class NTPServer
{
public:
    NTPServer(in_addr_t address, in_port_t port);

    [[noreturn]]
    auto run() -> void;

    ~NTPServer();

private:
    using socket_fd = int;

    auto bind_socket() const -> void;

    auto receive() -> std::optional<ReceiveDatagram>;

    static auto create_socket() -> socket_fd;

    auto send(std::span<std::byte> payload) -> void;

    auto close_socket() const -> void;

    std::array<std::byte, 1024> buffer{};
    const in_port_t port;
    const in_addr_t address;
    socket_fd rx_socket{-1};
};
