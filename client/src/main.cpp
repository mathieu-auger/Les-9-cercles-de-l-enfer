#include "LPTF_Socket/LPTF_Socket.hpp"
#include "LPTF_Packet/LPTF_Packet.hpp"
#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    LPTF_Socket client;

    if (!client.connectTo("127.0.0.1", 9090)) {
        std::cerr << "Connexion échouée" << std::endl;
        system("pause");
        return 1;
    }

    std::cout << "Connecté au serveur !" << std::endl;

    // Envoi d'un PING pour tester le protocole
    LPTF_Packet pingPacket;
    pingPacket.setType(PacketType::PING);
    pingPacket.setStatus(PacketStatus::REQUEST);
    pingPacket.setPayload("Hello serveur !");

    std::vector<uint8_t> serialized = pingPacket.serialize();
    client.sendRawData(serialized);
    std::cout << "PING envoyé (" << serialized.size() << " octets)" << std::endl;

    // Attente d'une réponse
    std::vector<uint8_t> response = client.receiveRawData();
    if (!response.empty()) {
        LPTF_Packet responsePacket;
        if (responsePacket.deserialize(response)) {
            std::cout << "Réponse reçue - type: " << (int)responsePacket.getType()
                      << " payload: " << responsePacket.getPayloadStr() << std::endl;
        }
    }

    system("pause");
    client.disconnect();
    return 0;
}