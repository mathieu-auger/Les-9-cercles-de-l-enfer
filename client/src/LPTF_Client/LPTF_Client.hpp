#pragma once

#include <string>
#include <vector>
#include <chrono>
#include "LPTF_Socket/LPTF_Socket.hpp"
#include "LPTF_Packet/LPTF_Packet.hpp"
#include <memory>  
#include "../../../shared/ISystemFunctions.hpp"

class LPTF_Client {

private:
    LPTF_Socket                                     _socket;
    //bool                                            _keylogging;
    std::unique_ptr<ISystemFunctions>     _sys; 
    std::chrono::steady_clock::time_point           _lastKeylogSend;

    // ── Méthodes privées de collecte ────────────────────
    std::string getSysInfo();
    std::string getProcessList();
    std::string execCommand(const std::string& cmd);
    void        startKeylog();
    void        stopKeylog();
    void        sendKeylogBuffer();
    

public:
    // ── Forme canonique de Coplien ──────────────────────
    LPTF_Client();
    LPTF_Client(const LPTF_Client& other);
    LPTF_Client& operator=(const LPTF_Client& other);
    ~LPTF_Client();

    // ── Connexion ───────────────────────────────────────
    bool connect(const std::string& ip, int port);
    void disconnect();
    void run();
    void sendPing(); 

    // ── Getters ─────────────────────────────────────────
    bool isKeylogging() const;
};