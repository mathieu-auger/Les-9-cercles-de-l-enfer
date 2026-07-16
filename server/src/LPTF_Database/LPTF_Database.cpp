#include "LPTF_Database.hpp"
#include <iostream>

// ── Constructeur par défaut ──────────────────────────────────────────────────
LPTF_Database::LPTF_Database()
{}

// ── Constructeur par copie ───────────────────────────────────────────────────
// La connexion ne se copie pas — chaque objet a sa propre connexion
LPTF_Database::LPTF_Database(const LPTF_Database& other)
    : _connectionString(other._connectionString)
{}

// ── Opérateur d'affectation ──────────────────────────────────────────────────
LPTF_Database& LPTF_Database::operator=(const LPTF_Database& other)
{
    if (this != &other) {
        _connectionString = other._connectionString;
        _conn.reset();
    }
    return *this;
}

// ── Destructeur ──────────────────────────────────────────────────────────────
LPTF_Database::~LPTF_Database()
{
    _conn.reset();
}

// ── connect() ────────────────────────────────────────────────────────────────
bool LPTF_Database::connect(const std::string& connectionString)
{
    try {
        _connectionString = connectionString;
        _conn = std::make_unique<pqxx::connection>(connectionString);

        if (_conn->is_open()) {
            std::cout << "Base de données connectée : "
                      << _conn->dbname() << std::endl;
            return true;
        }
        return false;
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur connexion DB : " << e.what() << std::endl;
        return false;
    }
}

// ── isConnected() ────────────────────────────────────────────────────────────
bool LPTF_Database::isConnected() const
{
    return _conn && _conn->is_open();
}

// ── initializeSchema() ───────────────────────────────────────────────────────
// Crée les tables clients et logs si elles n'existent pas
void LPTF_Database::initializeSchema()
{
    if (!isConnected())
        return;

    try {
        pqxx::work txn(*_conn);

        // Table clients — stocke les informations de chaque client
        txn.exec(
            "CREATE TABLE IF NOT EXISTS clients ("
            "   id          SERIAL PRIMARY KEY,"
            "   ip          VARCHAR(45) UNIQUE NOT NULL,"
            "   hostname    VARCHAR(255),"
            "   os_type     VARCHAR(50),"
            "   last_seen   TIMESTAMP DEFAULT NOW(),"
            "   is_online   BOOLEAN DEFAULT FALSE"
            ");"
        );

        // Table logs — stocke chaque réponse reçue d'un client
        txn.exec(
            "CREATE TABLE IF NOT EXISTS logs ("
            "   id           SERIAL PRIMARY KEY,"
            "   client_id    INTEGER REFERENCES clients(id),"
            "   command_type VARCHAR(50),"
            "   response     TEXT,"
            "   created_at   TIMESTAMP DEFAULT NOW()"
            ");"
        );

        txn.commit();
        std::cout << "Schéma initialisé avec succès" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur initializeSchema : " << e.what() << std::endl;
    }
}

// ── upsertClient() ───────────────────────────────────────────────────────────
// Insère un client ou met à jour ses infos s'il existe déjà (par IP)
int LPTF_Database::upsertClient(const std::string& ip,
                                  const std::string& hostname,
                                  const std::string& osType)
{
    if (!isConnected())
        return -1;

    try {
        pqxx::work txn(*_conn);

        // ON CONFLICT sur l'IP — si le client existe déjà on met à jour
        pqxx::result r = txn.exec_params(
            "INSERT INTO clients (ip, hostname, os_type, last_seen, is_online) "
            "VALUES ($1, $2, $3, NOW(), TRUE) "
            "ON CONFLICT (ip) DO UPDATE SET "
            "   hostname  = EXCLUDED.hostname,"
            "   os_type   = EXCLUDED.os_type,"
            "   last_seen = NOW(),"
            "   is_online = TRUE "
            "RETURNING id",
            ip, hostname, osType
        );

        txn.commit();

        if (!r.empty())
            return r[0][0].as<int>();
        return -1;
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur upsertClient : " << e.what() << std::endl;
        return -1;
    }
}

// ── setAllClientsOffline() ───────────────────────────────────────────────────
void LPTF_Database::setAllClientsOffline()
{
    if (!isConnected())
        return;

    try {
        pqxx::work txn(*_conn);
        txn.exec("UPDATE clients SET is_online = FALSE");
        txn.commit();
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur setAllClientsOffline : " << e.what() << std::endl;
    }
}

// ── setClientOnline() ────────────────────────────────────────────────────────
void LPTF_Database::setClientOnline(int clientId)
{
    if (!isConnected())
        return;

    try {
        pqxx::work txn(*_conn);
        txn.exec_params(
            "UPDATE clients SET is_online = TRUE, last_seen = NOW() "
            "WHERE id = $1",
            clientId
        );
        txn.commit();
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur setClientOnline : " << e.what() << std::endl;
    }
}

// ── setClientOffline() ───────────────────────────────────────────────────────
void LPTF_Database::setClientOffline(int clientId)
{
    if (!isConnected())
        return;

    try {
        pqxx::work txn(*_conn);
        txn.exec_params(
            "UPDATE clients SET is_online = FALSE WHERE id = $1",
            clientId
        );
        txn.commit();
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur setClientOffline : " << e.what() << std::endl;
    }
}

// ── loadAllClients() ─────────────────────────────────────────────────────────
std::vector<ClientRecord> LPTF_Database::loadAllClients()
{
    std::vector<ClientRecord> clients;

    if (!isConnected())
        return clients;

    try {
        pqxx::work txn(*_conn);
        pqxx::result r = txn.exec(
            "SELECT id, ip, hostname, os_type, "
            "       TO_CHAR(last_seen, 'DD/MM/YYYY HH24:MI'), is_online "
            "FROM clients "
            "ORDER BY is_online DESC, last_seen DESC"
        );
        txn.commit();

        for (const auto& row : r) {
            ClientRecord record;
            record.id        = row[0].as<int>();
            record.ip        = row[1].as<std::string>();
            record.hostname  = row[2].is_null() ? "" : row[2].as<std::string>();
            record.os_type   = row[3].is_null() ? "" : row[3].as<std::string>();
            record.last_seen = row[4].is_null() ? "" : row[4].as<std::string>();
            record.is_online = row[5].as<bool>();
            clients.push_back(record);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur loadAllClients : " << e.what() << std::endl;
    }

    return clients;
}

// ── saveLog() ────────────────────────────────────────────────────────────────
void LPTF_Database::saveLog(int clientId,
                              const std::string& commandType,
                              const std::string& response)
{
    if (!isConnected())
        return;

    try {
        pqxx::work txn(*_conn);
        txn.exec_params(
            "INSERT INTO logs (client_id, command_type, response, created_at) "
            "VALUES ($1, $2, $3, NOW())",
            clientId, commandType, response
        );
        txn.commit();
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur saveLog : " << e.what() << std::endl;
    }
}

// ── getLogs() ────────────────────────────────────────────────────────────────
std::vector<LogRecord> LPTF_Database::getLogs(int clientId)
{
    std::vector<LogRecord> logs;

    if (!isConnected())
        return logs;

    try {
        pqxx::work txn(*_conn);
        pqxx::result r = txn.exec_params(
            "SELECT id, client_id, command_type, response, "
            "       TO_CHAR(created_at, 'DD/MM/YYYY HH24:MI:SS') "
            "FROM logs "
            "WHERE client_id = $1 "
            "ORDER BY created_at DESC",
            clientId
        );
        txn.commit();

        for (const auto& row : r) {
            LogRecord record;
            record.id           = row[0].as<int>();
            record.client_id    = row[1].as<int>();
            record.command_type = row[2].as<std::string>();
            record.response     = row[3].is_null() ? "" : row[3].as<std::string>();
            record.created_at   = row[4].is_null() ? "" : row[4].as<std::string>();
            logs.push_back(record);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur getLogs : " << e.what() << std::endl;
    }

    return logs;
}