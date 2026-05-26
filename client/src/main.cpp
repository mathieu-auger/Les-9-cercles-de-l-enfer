#include "LPTF_Socket/LPTF_Socket.hpp"
#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    LPTF_Socket client;

    std::cout << "Tentative de connexion..." << std::endl;

    if (!client.connectTo("127.0.0.1", 9090)) {
        std::cerr << "Connexion échouée" << std::endl;
        system("pause");
        return 1;
    }

    std::cout << "Connecté au serveur !" << std::endl;

    std::string message;
    while (true) {
        std::cout << "Message : ";
        std::getline(std::cin, message);

        if (message == "exit")
            break;

        client.sendData(message);

        std::string response = client.receiveData();
        if (!response.empty())
            std::cout << "Serveur : " << response << std::endl;
    }

    client.disconnect();
    return 0;
}