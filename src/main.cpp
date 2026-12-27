
#include "ntp/constants.hpp"
#include "ntp/server.hpp"
#include <spdlog/spdlog.h>

int main()
{
    spdlog::set_level(spdlog::level::debug);
    NTPServer server{INADDR_LOOPBACK, PORT};
    server.run();
}
