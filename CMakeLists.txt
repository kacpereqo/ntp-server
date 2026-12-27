cmake_minimum_required(VERSION 4.2)
project(ntp_server)

set(CMAKE_CXX_STANDARD 26)

add_executable(ntp_server
        src/main.cpp
        src/ntp/constants.hpp
        src/ntp/raw_header.hpp
        src/ntp/types.hpp
        src/ntp/raw_header.cpp
        src/ntp/header.cpp
        src/ntp/header.hpp
        src/ntp/extension_field.cpp
        src/ntp/extension_field.hpp
        src/ntp/packet.cpp
        src/ntp/packet.hpp
        src/ntp/raw_packet.cpp
        src/ntp/raw_packet.hpp
        src/ntp/server.cpp
        src/ntp/server.hpp
        src/util/bytes.hpp
)