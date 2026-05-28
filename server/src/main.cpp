#include "LPTF_Socket/LPTF_Socket.hpp"
#include "LPTF_Packet/LPTF_Packet.hpp"
#include <iostream>
#include <windows.h>

// ── Callback appelé à chaque paquet reçu ────────────────────────────────────
void onPacketReceived(SOCKET client, const std::vector<uint8_t>& data)
{
    (void)client;
    LPTF_Packet packet;

    if (!packet.deserialize(data)) {
        std::cerr << "Paquet invalide reçu" << std::endl;
        return;
    }

    switch (packet.getType()) {
        case PacketType::PING:
            std::cout << "[PING] reçu" << std::endl;
            break;

        case PacketType::PONG:
            std::cout << "[PONG] reçu" << std::endl;
            break;

        case PacketType::RES_SYSINFO:
            std::cout << "[SYSINFO] " << packet.getPayloadStr() << std::endl;
            break;

        case PacketType::RES_KEYLOG:
            std::cout << "[KEYLOG] " << packet.getPayloadStr() << std::endl;
            break;

        case PacketType::RES_PROCESSES:
            std::cout << "[PROCESSES] " << packet.getPayloadStr() << std::endl;
            break;

        case PacketType::RES_CMD:
            std::cout << "[CMD] " << packet.getPayloadStr() << std::endl;
            break;

        default:
            std::cout << "[INCONNU] type=" << (int)packet.getType() << std::endl;
            break;
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    LPTF_Socket server;

    // On enregistre le callback avant de lancer le serveur
    server.setCallback(onPacketReceived);

    if (!server.init(9090)) {
        std::cerr << "Échec initialisation du serveur" << std::endl;
        return 1;
    }

    server.run();

    return 0;
}