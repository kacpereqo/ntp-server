cmake_minimum_required(VERSION 4.2)
project(ntp_server)

set(CMAKE_CXX_STANDARD 26)

include(FetchContent)

FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE
)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
)

FetchContent_MakeAvailable(spdlog googletest)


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
        src/ntp/ntp_time.cpp
        src/ntp/ntp_time.hpp
)

set(SPDLOG_USE_STD_FORMAT ON CACHE BOOL "" FORCE)
target_link_libraries(ntp_server PRIVATE spdlog::spdlog)
