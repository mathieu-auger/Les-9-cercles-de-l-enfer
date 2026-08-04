#pragma once

#include <QMainWindow>
#include <QListWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QSplitter>

#include <thread>
#include <atomic>
#include <map>

#include "LPTF_Socket/LPTF_Socket.hpp"
#include "LPTF_Packet/LPTF_Packet.hpp"

#include "LPTF_Database/LPTF_Database.hpp"

#include "LPTF_Analysis/LPTF_Analysis.hpp"

// Struct pour stocker les informations d'un client connecté
struct ClientInfo {
    SOCKET      socket;
    std::string ip;
    int         id;
    int         dbId; 
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(int port, QWidget* parent = nullptr);
    ~MainWindow();
    MainWindow(const MainWindow& other) = delete;
    MainWindow& operator=(const MainWindow& other) = delete;

signals:
    // Signaux pour notifier l'application principale des événements réseau
    void clientConnected(int clientId, const QString& ip);
    void clientDisconnected(int clientId);
    void responseReceived(int clientId, const QString& type, const QString& response);

private slots:
    void onClientConnected(int clientId, const QString& ip);
    void onClientDisconnected(int clientId);
    void onResponseReceived(int clientId, const QString& type, const QString& response);
    void onSendCommandClicked();
    void onDisconnectClientClicked();
    void onClientSelectionChanged();
    void onAnalyzeClicked();
    
    

private:
    // ── Widgets ──────────────────────────────────────────────────────────────
    QListWidget* _clientList;
    QComboBox*   _commandSelector;
    QLineEdit*   _shellInput;
    QPushButton* _sendButton;
    QPushButton* _disconnectButton;
    QPushButton*     _analyzeButton;
    QTextEdit*   _responseDisplay;
    QTextEdit*   _historyDisplay;
    QLabel*      _statusLabel;
    

    // Analyse
    LPTF_Analysis    _analysis;
    
    // ── Réseau ───────────────────────────────────────────────────────────────
    LPTF_Socket          _server;
    std::thread          _serverThread;
    std::atomic<bool>    _running;
    int                  _port;

    // ── Base de données ───────────────────────────────────────────────────────
    LPTF_Database        _db;

    // ── État des clients ─────────────────────────────────────────────────────
    // Clé = id client, valeur = infos du client
    std::map<int, ClientInfo> _clients;
    int                       _nextClientId;
    int                       _selectedClientId;

    // ── Méthodes privées ─────────────────────────────────────────────────────
    void setupUi();
    void setupConnections();
    void startServer();
    void stopServer();
    void serverLoop();
    void onPacketReceived(SOCKET clientSocket,
                          const std::vector<uint8_t>& data);
    SOCKET getSelectedSocket() const;

    

// ── Base de données ───────────────────────────────────────────────────────
    void initDatabase();         
    void loadClientsFromDb();  

protected:
    // Appelé quand l'utilisateur ferme la fenêtre
    void closeEvent(QCloseEvent* event) override;
};