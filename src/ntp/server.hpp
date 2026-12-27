//
// Created by debilian on 26.12.2026.
//

#pragma once

#include "../util/bytes.hpp"
#include "constants.hpp"
#include "raw_packet.hpp"
#include <arpa/inet.h>
#include <bit>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

class NTPServer
{
public:
    NTPServer(in_addr_t address, in_port_t port) : address{address}, port{port}
    {
        this->rx_socket = create_socket();
        this->bind_socket();
    }

    [[noreturn]]
    auto run() -> void
    {
        while (true)
        {
            auto received_bytes = receive();
            //            RawPacket raw_packet{received_bytes};
            //            Packet packet = raw_packet.to_packet();

            //            packet.process();
            //
            //            auto serialized_packet = packet.serialize();
            //
            //            this->send(serialized_packet);
        }
    }

    ~NTPServer()
    {
        this->close_socket();
    }

private:
    using socket_fd = int;

    auto bind_socket() const -> void
    {
        sockaddr_in socket_address{};
        socket_address.sin_family      = AF_INET;
        socket_address.sin_port        = htons(this->port);
        socket_address.sin_addr.s_addr = htonl(this->address);

        char ip_str[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &socket_address.sin_addr, ip_str, sizeof(ip_str));

        std::cout << "Listening on " << ip_str << ":"
                  << ntohs(socket_address.sin_port) << std::endl;

        int result =
                bind(this->rx_socket, reinterpret_cast<const sockaddr *>(&socket_address),
                     sizeof(socket_address));

        if (result < 0)
        {
            throw std::runtime_error("failed to bind socket: " + std::to_string(result));
        }
    }

    auto receive() -> std::span<std::byte>
    {
        ssize_t bytes_received =
                recv(this->rx_socket, this->buffer.data(), buffer.size(), 0);
        if (bytes_received < 0)
        {
            std::cerr << "Failed to receive bytes" << std::endl;
        }

        std::cout << "received bytes: " << bytes_received << std::endl;

        return std::span{this->buffer.data(), static_cast<size_t>(bytes_received)};
    }

    static auto create_socket() -> socket_fd
    {
        socket_fd socket_file_descriptor = socket(AF_INET, SOCK_DGRAM, 0);

        if (socket_file_descriptor <= 0)
        {
            throw std::runtime_error("Failed to create a socket");
        }

        return socket_file_descriptor;
    }

    auto send(std::span<std::byte> payload) -> void
    {
    }

    auto close_socket() const -> void
    {
        if (rx_socket >= 0)
            close(rx_socket);
    }

    std::array<std::byte, 1024> buffer{};
    const in_port_t port;
    const in_addr_t address;
    socket_fd rx_socket{-1};
};