//
// Created by debilian on 26.12.2026.
//

#include "server.hpp"
#include "../util/bytes.hpp"
#include "constants.hpp"
#include "raw_packet.hpp"
#include <arpa/inet.h>
#include <iostream>
#include <spdlog/fmt/bin_to_hex.h>
#include <spdlog/spdlog.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

NTPServer::NTPServer(in_addr_t address, in_port_t port) : address{address}, port{port}
{
    this->rx_socket = create_socket();
    this->bind_socket();
}

auto NTPServer::run() -> void
{
    while (true)
    {
        const auto received_datagram = receive();
        if (!received_datagram)
            continue;

        RawPacket raw_packet{received_datagram.value().payload};
        Packet packet = raw_packet.to_packet();

        //            packet.process();
        //
        //            auto serialized_packet = packet.serialize();
        //
        //            this->send(serialized_packet);
    }
}

NTPServer::~NTPServer()
{
    this->close_socket();
}

auto NTPServer::bind_socket() const -> void
{
    sockaddr_in socket_address{};
    socket_address.sin_family      = AF_INET;
    socket_address.sin_port        = htons(this->port);
    socket_address.sin_addr.s_addr = htonl(this->address);

    std::array<char, INET_ADDRSTRLEN> ip_str{};
    inet_ntop(AF_INET, &socket_address.sin_addr, ip_str.data(), sizeof(ip_str));

    spdlog::info("Listening on {}:{}", ip_str.data(), port);

    int result =
            bind(this->rx_socket, reinterpret_cast<const sockaddr *>(&socket_address),
                 sizeof(socket_address));

    if (result < 0)
    {
        this->close_socket();
        throw std::system_error(errno, std::generic_category(), "failed to bind socket");
    }
}


auto NTPServer::receive() -> std::optional<ReceiveDatagram>
{
    sockaddr_in client_address;
    socklen_t client_socket_length{sizeof(client_address)};

    ssize_t bytes_received_count =
            recvfrom(this->rx_socket, this->buffer.data(), buffer.size(), 0, reinterpret_cast<sockaddr *>(&client_address), &client_socket_length);

    auto receive_timestamp = NTPTime::TimestampFormat::now();

    if (bytes_received_count < 0)
    {
        spdlog::error("Failed to receive bytes: {}", std::strerror(errno));
        return std::nullopt;
    }
    auto bytes_received = std::span{this->buffer.data(), static_cast<size_t>(bytes_received_count)};

    std::array<char, INET_ADDRSTRLEN> ip_str{};
    inet_ntop(AF_INET, &client_address.sin_addr, ip_str.data(), sizeof(ip_str));

    spdlog::info("Received bytes from {}:{} : {}B", ip_str.data(), client_address.sin_port, bytes_received_count);
    spdlog::debug("Raw bytes {}", spdlog::to_hex(bytes_received));

    ReceiveDatagram result{
            .payload           = bytes_received,
            .receive_timestamp = receive_timestamp,
            .sender            = *reinterpret_cast<sockaddr *>(&client_address),
    };

    spdlog::debug("ReceiveDatagram={}", result);

    return result;
}

auto NTPServer::create_socket() -> socket_fd
{
    socket_fd socket_file_descriptor = socket(AF_INET, SOCK_DGRAM, 0);

    if (socket_file_descriptor <= 0)
    {
        throw std::system_error(errno, std::generic_category(), "Failed to create a socket");
    }
    spdlog::debug("Created a socket: {}", socket_file_descriptor);

    return socket_file_descriptor;
}

auto NTPServer::send(std::span<std::byte> payload) -> void
{
}

auto NTPServer::close_socket() const -> void
{
    if (rx_socket >= 0)
        close(rx_socket);
}
