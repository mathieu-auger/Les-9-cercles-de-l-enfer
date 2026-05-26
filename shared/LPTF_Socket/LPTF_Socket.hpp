#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <vector>

class LPTF_Socket {

private:
    SOCKET              _serverSocket;
    std::vector<SOCKET> _clientSockets;
    int                 _port;
    bool                _running;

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
    bool        sendTo(SOCKET client, const std::string& data);
    std::string receiveFrom(SOCKET client);
    void        disconnectClient(SOCKET client);

    // ── Méthodes client ─────────────────────────────────
    bool        connectTo(const std::string& ip, int port);
    bool        sendData(const std::string& data);
    std::string receiveData();
    void        disconnect();

    // ── Getters ─────────────────────────────────────────
    bool                        isRunning()  const;
    int                         getPort()    const;
    const std::vector<SOCKET>&  getClients() const;
};