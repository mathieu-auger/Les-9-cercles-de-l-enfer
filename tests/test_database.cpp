#include <gtest/gtest.h>
#include "LPTF_Database/LPTF_Database.hpp"

// Constants for database connection
static const std::string TEST_CONN =
    "host=localhost port=5432 dbname=lptf_db "
    "user=lptf_user password=0000";

// ── Test 1: Connect to the database ────────────────────────────────────────────────
// connect() should return true if the parameters are correct
TEST(LPTFDatabaseTest, ConnectSucceeds)
{
    LPTF_Database db;
    bool result = db.connect(TEST_CONN);
    EXPECT_TRUE(result);
    EXPECT_TRUE(db.isConnected());
}

// ── Test 2: connect() should return false if the password is incorrect ────────────────────────────────
TEST(LPTFDatabaseTest, ConnectFailsWithWrongPassword)
{
    LPTF_Database db;
    bool result = db.connect(
        "host=localhost port=5432 dbname=lptf_db "
        "user=lptf_user password=wrongpassword"
    );
    EXPECT_FALSE(result);
}

// ── Test 3: initializeSchema() should not throw an exception ─────────────────────────────
TEST(LPTFDatabaseTest, InitializeSchemaSucceeds)
{
    LPTF_Database db;
    db.connect(TEST_CONN);

    // Initialize the schema and expect no exceptions to be thrown
    EXPECT_NO_THROW(db.initializeSchema());
}

// ── Test 4: upsertClient should return a valid client ID ─────────────────────────────
TEST(LPTFDatabaseTest, UpsertClientReturnsValidId)
{
    LPTF_Database db;
    db.connect(TEST_CONN);
    db.initializeSchema();

    int id = db.upsertClient("192.168.1.100", "TestHost", "Linux");

    EXPECT_GT(id, 0);
}

// ── Test 5: saveLog should save the log without errors ─────────────────────────────────
// After saving the client, its command should also be saved
TEST(LPTFDatabaseTest, SaveLogSucceeds)
{
    LPTF_Database db;
    db.connect(TEST_CONN);
    db.initializeSchema();

    int clientId = db.upsertClient("192.168.1.101", "LogTestHost", "Windows");
    ASSERT_GT(clientId, 0);

    EXPECT_NO_THROW(db.saveLog(clientId, "SYSINFO", "Windows 10 TestHost"));
}

// ── Test 6: loadAllClients should return a non-empty list ────────────────────────
// After upsertClient, the list of clients should not be empty
TEST(LPTFDatabaseTest, LoadAllClientsReturnsNonEmpty)
{
    LPTF_Database db;
    db.connect(TEST_CONN);
    db.initializeSchema();

    db.upsertClient("192.168.1.102", "LoadTestHost", "Linux");

    std::vector<ClientRecord> clients = db.loadAllClients();

    EXPECT_FALSE(clients.empty());
}