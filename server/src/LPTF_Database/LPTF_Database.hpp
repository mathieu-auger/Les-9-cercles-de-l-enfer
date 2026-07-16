#pragma once

#include <string>
#include <vector>
#include <pqxx/pqxx>

// ── Structure représentant un client dans la base de données ─────────────────────
struct ClientRecord {
    int         id;
    std::string hostname;
    std::string ip;
    std::string os_type;
    std::string last_seen;
    bool        is_online;
};

// ── Structure représentant un log de commande ────────────────────────────────
struct LogRecord {
    int         id;
    int         client_id;
    std::string command_type;
    std::string response;
    std::string created_at;
};

class LPTF_Database {
private:
    std::unique_ptr<pqxx::connection> _conn;
    std::string                       _connectionString;

public:
    // ── Forme canonique de Coplien ──────────────────────────────────────────
    LPTF_Database();
    LPTF_Database(const LPTF_Database& other);
    LPTF_Database& operator=(const LPTF_Database& other);
    ~LPTF_Database();

    // ── Connexion ───────────────────────────────────────────────────────────
    // Se connecte à PostgreSQL avec la chaîne de connexion fournie
    bool connect(const std::string& connectionString);

    // Vérifie si la connexion est active
    bool isConnected() const;

    // ── Schéma ──────────────────────────────────────────────────────────────
    // Crée les tables si elles n'existent pas encore
    // Appelé une seule fois au démarrage du serveur
    void initializeSchema();

    // ── Clients ─────────────────────────────────────────────────────────────
    // Insère un nouveau client ou met à jour s'il existe déjà (par IP)
    // Retourne l'id du client en base
    int upsertClient(const std::string& ip, const std::string& hostname,
                     const std::string& osType);

    // Met tous les clients en offline
    // Appelé au démarrage du serveur avant de charger la liste
    void setAllClientsOffline();

    // Met un client spécifique en online
    void setClientOnline(int clientId);

    // Met un client spécifique en offline
    void setClientOffline(int clientId);

    // Charge tous les clients (online et offline) pour l'affichage GUI
    std::vector<ClientRecord> loadAllClients();

    // ── Logs ────────────────────────────────────────────────────────────────
    // Sauvegarde une réponse reçue d'un client
    void saveLog(int clientId, const std::string& commandType,
                 const std::string& response);

    // Charge les logs d'un client spécifique
    std::vector<LogRecord> getLogs(int clientId);
};