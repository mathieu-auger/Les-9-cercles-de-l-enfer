#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <vector>
#include <cstdint>
#include <functional>

class LPTF_Socket {

public:
    // Callback appelé quand un paquet est reçu
    // Paramètres : socket du client, données brutes reçues
    using PacketCallback = std::function<void(SOCKET, const std::vector<uint8_t>&)>;

private:
    SOCKET              _serverSocket;
    std::vector<SOCKET> _clientSockets;
    int                 _port;
    bool                _running;
    PacketCallback      _callback;

public:
    // ── Forme canonique de Coplien ──────────────────────
    LPTF_Socket();
    LPTF_Socket(const LPTF_Socket& other);
    LPTF_Socket& operator=(const LPTF_Socket& other);
    ~LPTF_Socket();

    // ── Méthodes serveur ────────────────────────────────
    bool        init(int port);
    bool        run();
    void        stop();
    void        setCallback(const PacketCallback& callback);
    bool        sendTo(SOCKET client, const std::string& data);
    bool        sendRaw(SOCKET client, const std::vector<uint8_t>& data);
    std::string receiveFrom(SOCKET client);
    std::vector<uint8_t> receiveRaw(SOCKET client);
    void        disconnectClient(SOCKET client);

    // ── Méthodes client ─────────────────────────────────
    bool        connectTo(const std::string& ip, int port);
    bool        sendData(const std::string& data);
    bool        sendRawData(const std::vector<uint8_t>& data);
    std::string receiveData();
    std::vector<uint8_t> receiveRawData();
    void        disconnect();

    // ── Getters ─────────────────────────────────────────
    bool                        isRunning()  const;
    int                         getPort()    const;
    const std::vector<SOCKET>&  getClients() const;
};