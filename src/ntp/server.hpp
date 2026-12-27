//
// Created by debilian on 26.12.2026.
//

#pragma once

#include <array>
#include <cstddef>
#include <netinet/in.h>
#include <optional>
#include <span>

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

    auto receive() -> std::optional<std::span<std::byte>>;

    static auto create_socket() -> socket_fd;

    auto send(std::span<std::byte> payload) -> void;

    auto close_socket() const -> void;

    std::array<std::byte, 1024> buffer{};
    const in_port_t port;
    const in_addr_t address;
    socket_fd rx_socket{-1};
};
