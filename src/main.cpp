
#include "ntp/constants.hpp"
#include "ntp/server.hpp"

int main()
{
    NTPServer server{INADDR_LOOPBACK, PORT};
    server.run();
}
