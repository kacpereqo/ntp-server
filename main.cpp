#include <arpa/inet.h>
#include <bit>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>

constexpr uint16_t PORT = 123;
constexpr size_t NTP_PACKET_SIZE = 48;
constexpr size_t VERSION = 4;
constexpr double TOLERANCE = 15e-6;
constexpr size_t MIN_POLL = 4;
constexpr size_t MAX_POLL = 17;
constexpr size_t MAX_DISP = 16;
constexpr double MIN_DISP = 0.005;
constexpr size_t MAX_DIST = 1;
constexpr size_t MAX_STRAT = 16;

namespace NTP {
    enum class LeapIndicator : uint8_t
    {
        NoWarning = 0,
        LastMinuteOfTheDayHas61s = 1,
        LastMinuteOfTheDayHas59s = 2,
        ClockUnsychronized = 3,
    };

    enum class Mode : uint8_t
    {
        Reserved = 0,
        SymmetricActive = 1,
        SymmetricPassive = 2,
        Client = 3,
        Server = 4,
        BroadcastServer = 5,
        BroadcastClient = 6,
        ReservedForPrivateUse = 7,
    };

    //                0                   1                   2                   3
    //                0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    //                |LI | VN  |Mode |    Stratum     |     Poll      |  Precision   |
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    //                |                         Root Delay                            |
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    //                |                         Root Dispersion                       |
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    //                |                          Reference ID                         |
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    //                |                                                               |
    //                +                     Reference Timestamp (64)                  +
    //                |                                                               |
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    //                |                                                               |
    //                +                      Origin Timestamp (64)                    +
    //                |                                                               |
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    //                |                                                               |
    //                +                      Receive Timestamp (64)                   +
    //                |                                                               |
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    //                |                                                               |
    //                +                      Transmit Timestamp (64)                  +
    //                |                                                               |
    //                +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

    template<typename T>
    constexpr auto bytes_to(std::span<const std::byte> bytes) -> T
    {
        T value{};
        std::memcpy(&value, bytes.data(), sizeof(T));
        return value;
    }

    struct RawHeaderPacket {
        std::array<std::byte, NTP_PACKET_SIZE> data;

        // LI
        constexpr auto get_leap_indicator() -> LeapIndicator
        {
            constexpr std::byte LEAP_INDICATOR_MASK{0b0000'0011};
            return static_cast<LeapIndicator>(data[0] & LEAP_INDICATOR_MASK);
        }

        // VN
        constexpr auto get_version_number() -> uint8_t
        {
            constexpr std::byte VERSION_NUMBER_MASK{0b0001'1100};
            return static_cast<uint8_t>(data[0] & VERSION_NUMBER_MASK);
        };

        // Mode
        constexpr auto get_mode() -> Mode
        {
            constexpr std::byte MODE_MASK{0b1110'0000};
            return static_cast<Mode>(data[0] & MODE_MASK);
        }

        // Stratum
        constexpr auto get_stratum() -> uint8_t
        {
            return static_cast<uint8_t>(data[1]);
        }

        // Poll
        constexpr auto get_poll_exponent() -> int8_t
        {
            return static_cast<int8_t>(data[2]);
        }

        //Precision
        constexpr auto get_precision_exponent() -> int8_t
        {
            return static_cast<int8_t>(data[3]);
        }

        constexpr auto get_root_delay() -> uint32_t
        {
            auto little_endian_value = bytes_to<uint32_t>({&data[4], 4});
            return std::byteswap(little_endian_value);
        }

        constexpr auto get_root_dispersion() -> uint32_t
        {
            auto little_endian_value = bytes_to<uint32_t>({&data[8], 4});
            return std::byteswap(little_endian_value);
        }

        constexpr auto get_reference_id() -> uint32_t
        {
            auto little_endian_value = bytes_to<uint32_t>({&data[12], 4});
            return std::byteswap(little_endian_value);
        }

        constexpr auto get_reference_timestamp() -> uint64_t
        {
            auto little_endian_value = bytes_to<uint64_t>({&data[16], 8});
            return std::byteswap(little_endian_value);
        }

        constexpr auto get_origin_timestamp() -> uint64_t
        {
            auto little_endian_value = bytes_to<uint64_t>({&data[24], 8});
            return std::byteswap(little_endian_value);
        }

        constexpr auto get_receive_timestamp() -> uint64_t
        {
            auto little_endian_value = bytes_to<uint64_t>({&data[32], 8});
            return std::byteswap(little_endian_value);
        }

        constexpr auto get_transmit_timestamp() -> uint64_t
        {
            auto little_endian_value = bytes_to<uint64_t>({&data[40], 8});
            return std::byteswap(little_endian_value);
        }
    };

    struct HeaderPacket {
        LeapIndicator leap_indicator;
        Mode mode;
        uint8_t version_number;
        uint8_t poll_exponent;
        int8_t stratum;
        int8_t precision_exponent;
        uint32_t root_delay;
        uint32_t root_dispersion;
        uint32_t reference_id;
        uint64_t reference_timestamp;
        uint64_t origin_timestamp;
        uint64_t receive_timestamp;
        uint64_t transmit_timestamp;
    };
}// namespace NTP

int main()
{

    std::cout << "start running" << std::endl;

    sockaddr_in socket_address{};
    socket_address.sin_family = AF_INET;
    socket_address.sin_port = htons(PORT);
    socket_address.sin_addr.s_addr = htonl(INADDR_ANY);

    std::array<std::byte, NTP_PACKET_SIZE> buffer{};

    int udp_rx_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_rx_socket <= 0)
    {
        std::cerr << "Failed to create a socket" << std::endl;
        return -1;
    }


    char ip_str[INET_ADDRSTRLEN]{};
    inet_ntop(AF_INET, &socket_address.sin_addr, ip_str, sizeof ip_str);

    std::cout << "Listening on " << ip_str << ":"
              << ntohs(socket_address.sin_port) << std::endl;

    int result =
            bind(udp_rx_socket, reinterpret_cast<const sockaddr *>(&socket_address),
                 sizeof(socket_address));
    if (result < 0)
    {
        std::cerr << "Failed to bind a socket" << std::endl;
        return -1;
    }

    while (true)
    {
        size_t bytes_received =
                recv(udp_rx_socket, buffer.data(), NTP_PACKET_SIZE, 0);
        if (bytes_received < 0)
        {
            std::cerr << "Failed to receive bytes" << std::endl;
            return -1;
        }

        std::cout << "bytes received: " << std::endl;
        for (const auto i: buffer)
        {
            std::cout << std::hex << static_cast<uint16_t>(i);
        }
        std::cout << std::endl;
    }
}
