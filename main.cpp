#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>

constexpr uint16_t PORT = 123;
constexpr size_t NTP_PACKET_SIZE = 48;

int main() {

    sockaddr_in socket_address{};
    socket_address.sin_family = AF_INET;
    socket_address.sin_port = htons(PORT);
    socket_address.sin_addr.s_addr = htonl(INADDR_ANY);

    std::array<std::byte, NTP_PACKET_SIZE> buffer{};

    int udp_rx_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_rx_socket <= 0) {
        std::cerr << "Failed to create a socket\n";
        return -1;
    }
    std::cout << "udp_rx_socket " << udp_rx_socket << "\n";

    int result = bind(udp_rx_socket, reinterpret_cast<const sockaddr *>(&socket_address), sizeof(socket_address));
    if (result < 0) {
        std::cerr << "Failed to bind a socket\n";
        return -1;
    }

    size_t bytes_received = recv(udp_rx_socket, buffer.data(), NTP_PACKET_SIZE, 0);
    if (bytes_received < 0) {
        std::cerr << "Failed to receive bytes\n";
        return -1;
    }

    std::cout << "bytes received: ";
    for (const auto i: buffer) {
        std::cout << std::hex << static_cast<uint16_t>(i);
    }
    std::cout << "\n";

    return 0;
}
