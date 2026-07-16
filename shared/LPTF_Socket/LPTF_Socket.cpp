#include "LPTF_Socket.hpp"
#include <iostream>
#include <cstring>

// ── Constructeur par défaut ──────────────────────────────────────────────────
LPTF_Socket::LPTF_Socket()
    : _serverSocket(INVALID_SOCKET)
    , _port(0)
    , _running(false)
    , _callback(nullptr)
{
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
}

// ── Constructeur par copie ───────────────────────────────────────────────────
LPTF_Socket::LPTF_Socket(const LPTF_Socket& other)
    : _serverSocket(INVALID_SOCKET)
    , _port(other._port)
    , _running(false)
    , _callback(other._callback)
{
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
}

// ── Opérateur d'affectation ──────────────────────────────────────────────────
LPTF_Socket& LPTF_Socket::operator=(const LPTF_Socket& other)
{
    if (this != &other) {
        stop();
        _port         = other._port;
        _running      = false;
        _serverSocket = INVALID_SOCKET;
        _clientSockets.clear();
        _callback     = other._callback;
    }
    return *this;
}

// ── Destructeur ──────────────────────────────────────────────────────────────
LPTF_Socket::~LPTF_Socket()
{
    stop();
    WSACleanup();
}

// ── init() ───────────────────────────────────────────────────────────────────
bool LPTF_Socket::init(int port)
{
    _port = port;

    _serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (_serverSocket == INVALID_SOCKET) {
        std::cerr << "Erreur création socket : " << WSAGetLastError() << std::endl;
        return false;
    }

    int opt = 1;
    setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR,
               (const char*)&opt, sizeof(opt));

    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family      = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port        = htons(_port);

    if (bind(_serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Erreur bind : " << WSAGetLastError() << std::endl;
        closesocket(_serverSocket);
        return false;
    }

    if (listen(_serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Erreur listen : " << WSAGetLastError() << std::endl;
        closesocket(_serverSocket);
        return false;
    }

    std::cout << "Serveur en écoute sur le port " << _port << std::endl;
    return true;
}

// ── run() ────────────────────────────────────────────────────────────────────
bool LPTF_Socket::run()
{
    _running = true;

    while (_running) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(_serverSocket, &readfds);

        for (const SOCKET& client : _clientSockets)
            FD_SET(client, &readfds);

        int activity = select(0, &readfds, NULL, NULL, NULL);
        if (activity == SOCKET_ERROR) {
            std::cerr << "Erreur select : " << WSAGetLastError() << std::endl;
            break;
        }

        // Nouvelle connexion entrante
        if (FD_ISSET(_serverSocket, &readfds)) {
            SOCKET newClient = accept(_serverSocket, NULL, NULL);
            if (newClient != INVALID_SOCKET) {
                _clientSockets.push_back(newClient);
                std::cout << "Nouveau client connecté" << std::endl;
            }
        }

        // Données reçues d'un client existant
        for (int i = 0; i < (int)_clientSockets.size(); i++) {
            SOCKET client = _clientSockets[i];

            if (FD_ISSET(client, &readfds)) {
                std::vector<uint8_t> data = receiveRaw(client);

                if (data.empty()) {
                    std::cout << "Client déconnecté" << std::endl;
                    if (_callback)
                        _callback(client, {});
                    disconnectClient(client);
                    i--;
                } else if (_callback) {
                    // On appelle le callback avec la socket et les données brutes
                    _callback(client, data);
                }
            }
        }
    }
    return true;
}

// ── setCallback() ────────────────────────────────────────────────────────────
void LPTF_Socket::setCallback(const PacketCallback& callback)
{
    _callback = callback;
}

// ── stop() ───────────────────────────────────────────────────────────────────
void LPTF_Socket::stop()
{
    _running = false;

    for (SOCKET& client : _clientSockets)
        closesocket(client);
    _clientSockets.clear();

    if (_serverSocket != INVALID_SOCKET) {
        closesocket(_serverSocket);
        _serverSocket = INVALID_SOCKET;
    }
}

// ── sendTo() ─────────────────────────────────────────────────────────────────
bool LPTF_Socket::sendTo(SOCKET client, const std::string& data)
{
    if (client == INVALID_SOCKET)
        return false;

    int result = send(client, data.c_str(), (int)data.size(), 0);
    if (result == SOCKET_ERROR) {
        std::cerr << "Erreur sendTo : " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

// ── sendRaw() ────────────────────────────────────────────────────────────────
bool LPTF_Socket::sendRaw(SOCKET client, const std::vector<uint8_t>& data)
{
    if (client == INVALID_SOCKET)
        return false;

    int result = send(client,
                      reinterpret_cast<const char*>(data.data()),
                      (int)data.size(), 0);
    if (result == SOCKET_ERROR) {
        std::cerr << "Erreur sendRaw : " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

// ── receiveFrom() ────────────────────────────────────────────────────────────
std::string LPTF_Socket::receiveFrom(SOCKET client)
{
    if (client == INVALID_SOCKET)
        return "";

    char buffer[4096];
    int bytesReceived = recv(client, buffer, sizeof(buffer) - 1, 0);

    if (bytesReceived <= 0)
        return "";

    buffer[bytesReceived] = '\0';
    return std::string(buffer);
}

// ── receiveRaw() ─────────────────────────────────────────────────────────────
std::vector<uint8_t> LPTF_Socket::receiveRaw(SOCKET client)
{
    if (client == INVALID_SOCKET)
        return {};

    uint8_t buffer[4096];
    int bytesReceived = recv(client,
                             reinterpret_cast<char*>(buffer),
                             sizeof(buffer), 0);

    if (bytesReceived <= 0)
        return {};

    return std::vector<uint8_t>(buffer, buffer + bytesReceived);
}

// ── disconnectClient() ───────────────────────────────────────────────────────
void LPTF_Socket::disconnectClient(SOCKET client)
{
    closesocket(client);

    for (int i = 0; i < (int)_clientSockets.size(); i++) {
        if (_clientSockets[i] == client) {
            _clientSockets.erase(_clientSockets.begin() + i);
            break;
        }
    }
}

// ── connectTo() ──────────────────────────────────────────────────────────────
bool LPTF_Socket::connectTo(const std::string& ip, int port)
{
    _port = port;

    _serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (_serverSocket == INVALID_SOCKET) {
        std::cerr << "Erreur création socket : " << WSAGetLastError() << std::endl;
        return false;
    }

    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port   = htons(port);
    inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr);

    if (connect(_serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Erreur connect : " << WSAGetLastError() << std::endl;
        closesocket(_serverSocket);
        return false;
    }

    u_long mode = 1;
    ioctlsocket(_serverSocket, FIONBIO, &mode);

    _running = true;
    return true;
}

// ── sendData() ───────────────────────────────────────────────────────────────
bool LPTF_Socket::sendData(const std::string& data)
{
    if (_serverSocket == INVALID_SOCKET)
        return false;

    int result = send(_serverSocket, data.c_str(), (int)data.size(), 0);
    if (result == SOCKET_ERROR) {
        std::cerr << "Erreur sendData : " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

// ── sendRawData() ────────────────────────────────────────────────────────────
bool LPTF_Socket::sendRawData(const std::vector<uint8_t>& data)
{
    if (_serverSocket == INVALID_SOCKET)
        return false;

    int result = send(_serverSocket,
                      reinterpret_cast<const char*>(data.data()),
                      (int)data.size(), 0);
    if (result == SOCKET_ERROR) {
        std::cerr << "Erreur sendRawData : " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

// ── receiveData() ────────────────────────────────────────────────────────────
std::string LPTF_Socket::receiveData()
{
    if (_serverSocket == INVALID_SOCKET)
        return "";

    char buffer[4096];
    int bytesReceived = recv(_serverSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytesReceived <= 0)
        return "";

    buffer[bytesReceived] = '\0';
    return std::string(buffer);
}

// ── receiveRawData() ─────────────────────────────────────────────────────────
std::vector<uint8_t> LPTF_Socket::receiveRawData()
{
    if (_serverSocket == INVALID_SOCKET)
        return {};

    uint8_t buffer[4096];
    int bytesReceived = recv(_serverSocket,
                             reinterpret_cast<char*>(buffer),
                             sizeof(buffer), 0);

    if (bytesReceived > 0) {
        // On a reçu des données, les retourner sous forme de vecteur d'octets
        return std::vector<uint8_t>(buffer, buffer + bytesReceived);
    }
    else if (bytesReceived == 0) {
        // Connection fermée par le serveur
        _running = false;
        return {};
    }
    else {
        // bytesReceived == -1
        #ifdef _WIN32
        int err = WSAGetLastError();
        if (err == WSAEWOULDBLOCK) {
            return {};
        }
        #else
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            return {};
        }
        #endif
        _running = false;
        return {};
    }
}

// ── disconnect() ─────────────────────────────────────────────────────────────
void LPTF_Socket::disconnect()
{
    if (_serverSocket != INVALID_SOCKET) {
        closesocket(_serverSocket);
        _serverSocket = INVALID_SOCKET;
    }
    _running = false;
}

// ── Getters ──────────────────────────────────────────────────────────────────
bool LPTF_Socket::isRunning() const
{
    return _running;
}

int LPTF_Socket::getPort() const
{
    return _port;
}

const std::vector<SOCKET>& LPTF_Socket::getClients() const
{
    return _clientSockets;
}