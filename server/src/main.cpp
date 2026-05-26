#include <iostream>
#include "LPTF_Socket/LPTF_Socket.hpp"

int main()
{
    LPTF_Socket server;

    if (!server.init(9090)) {
        std::cerr << "Échec initialisation du serveur" << std::endl;
        return 1;
    }

    server.run();

    return 0;
}