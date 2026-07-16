#include "LPTF_Client/LPTF_Client.hpp"
#include "LPTF_Packet/LPTF_Packet.hpp"
#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    LPTF_Client client;

    if (!client.connect("192.168.56.1", 9090)) {
        std::cerr << "Connexion échouée" << std::endl;
        system("pause");
        return 1;
    }

    std::cout << "Connecté au serveur !" << std::endl;

    client.sendPing();

    client.run();

    return 0;
}