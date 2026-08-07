# Les 9 Cercles de l'Enfer

> *"L'enfer est trop petit pour tout le monde."* — Claire de Lamirande

---

## Table of Contents

- [English](#english)
- [Français](#français)

---

## English

### About

This is a C++ educational project inspired by Dante's *Divine Comedy*.
Each of the 9 circles of Hell represents a new level of functionality
for a client-server Remote Access Tool (RAT). The server features a Qt GUI
and a PostgreSQL database. The client runs silently on the target machine.

Developed at **La Plateforme** — *La grande école du numérique pour tous*

---

### Technologies

| Technology | Purpose |
|:-----------|:--------|
| C++17 | Main language |
| CMake | Build system |
| Qt6 Widgets | Server GUI |
| PostgreSQL + libpqxx | Database |
| WinAPI / POSIX | OS-specific functions |
| Google Test | Unit testing |
| Qt Test | GUI testing |

---

### Project Structure
9-cercles/
│

├── CMakeLists.txt

├── README.md

│

├── shared/

│ ├── ISystemFunctions.hpp # Abstract interface for OS functions

│ ├── LPTF_Socket/

│ │ ├── LPTF_Socket.hpp # Cross-platform socket wrapper

│ │ └── LPTF_Socket.cpp

│ └── LPTF_Packet/

│ ├── LPTF_Packet.hpp # Binary protocol

│ └── LPTF_Packet.cpp

│

├── client/

│ └── src/

│ ├── main.cpp

│ └── LPTF_Client/

│ ├── LPTF_Client.hpp/.cpp

│ ├── LPTF_Client_Windows.hpp/.cpp

│ └── LPTF_Client_Linux.hpp/.cpp

│

├── server/

│ └── src/


│ ├── main.cpp # Console version

│ ├── main_gui.cpp # GUI entry point

│ ├── gui/

│ │ ├── MainWindow.hpp/.cpp

│ │ ├── StartDialog.hpp/.cpp

│ │ └── AnalysisDialog.hpp/.cpp

│ ├── LPTF_Database/

│ │ └── LPTF_Database.hpp/.cpp

│ └── LPTF_Analysis/

│ └── LPTF_Analysis.hpp/.cpp

│

├── tests/

│ ├── test_packet.cpp # 7 tests

│ ├── test_database.cpp # 6 tests

│ ├── test_client.cpp # 5 tests

│ └── test_gui.cpp # 5 tests

│

└── protocol/

└── RFC_LPTF.md



---


### The 9 Circles

| # | Circle | Status | Description |
|:-:|:-------|:------:|:------------|
| 0 | Ante-Hell | Done | Coding rules: Coplien form, smart pointers, `const`, private attributes, git tags |
| 1 | Limbo | Done | `LPTF_Socket` wraps all network syscalls. Server handles multiple clients via `select()` without threads or fork |
| 2 | Lust | Done | Binary protocol `LPTF`: packet serialization/deserialization. RFC document written |
| 3 | Gluttony | Done | Client executes: system info, process list, shell commands, keylogger |
| 4 | Greed | Done | Qt6 GUI: client list with IP, command panel, response display, history, disconnect |
| 5 | Wrath | Done | PostgreSQL via `LPTF_Database`: clients and logs saved, online/offline visual status |
| 6 | Heresy | Done | `LPTF_Analysis`: regex to extract phone numbers, emails, passwords, credit card numbers |
| 7 | Violence | Done | Cross-platform: `ISystemFunctions` with Windows and Linux implementations, `#ifdef` |
| 8 | Fraud | Not done | Stealth: hide console, wrapper program, hidden install, auto-reconnect |
| 9 | Treachery | Not done | Spread the client to other machines for testing |

---

### Build

```bash
cmake -B build -G "MinGW Makefiles" \
  -DCMAKE_PREFIX_PATH="C:/Program Files/msys64/mingw64"

cmake --build build
```

### Run

```bash
# GUI Server
.\build\server\server_gui.exe

# Console Server
.\build\server\server.exe

# Client
.\build\client\client.exe
```

### Tests

```bash
.\build\tests\test_packet.exe
.\build\tests\test_database.exe
.\build\tests\test_client.exe
.\build\tests\test_gui.exe
```

---

### Database Setup

```sql
CREATE DATABASE lptf_db;
CREATE USER lptf_user WITH PASSWORD 'yourpassword';
GRANT ALL PRIVILEGES ON DATABASE lptf_db TO lptf_user;
GRANT ALL ON SCHEMA public TO lptf_user;
ALTER DEFAULT PRIVILEGES IN SCHEMA public
  GRANT ALL ON TABLES TO lptf_user;
ALTER DEFAULT PRIVILEGES IN SCHEMA public
  GRANT ALL ON SEQUENCES TO lptf_user;
```

---

### Git Tags

| Tag | Circle |
|:---:|:-------|
| `v1.0` | Circle 1 — Sockets |
| `v2.0` | Circle 2 — Protocol |
| `v3.0` | Circle 3 — Client commands |
| `v4.0` | Circle 4 — Qt GUI |
| `v5.0` | Circle 5 — PostgreSQL |
| `v6.0` | Circle 6 — Analysis |
| `v7.0` | Circle 7 — Cross-platform |

---

### Team

| Developer | Responsibilities |
|:---------:|:----------------|
| DEV 1 | Server, Qt GUI, PostgreSQL, LPTF_Analysis, unit tests |
| DEV 2 | Client, Windows/Linux implementations, keylogger |

---

## Français

### À propos

Ce projet C++ éducatif s'inspire de la *Divine Comédie* de Dante.
Chacun des 9 cercles de l'Enfer représente un nouveau niveau de fonctionnalité
pour un outil d'accès à distance (RAT) client-serveur. Le serveur dispose
d'une interface graphique Qt et d'une base de données PostgreSQL.

Développé à **La Plateforme** — *La grande école du numérique pour tous*

---

### Technologies

| Technologie | Rôle |
|:------------|:-----|
| C++17 | Langage principal |
| CMake | Système de build |
| Qt6 Widgets | Interface graphique |
| PostgreSQL + libpqxx | Base de données |
| WinAPI / POSIX | Fonctions spécifiques OS |
| Google Test | Tests unitaires |
| Qt Test | Tests interface |

---

### Les 9 Cercles

| # | Cercle | Statut | Description |
|:-:|:-------|:------:|:------------|
| 0 | Ante-Enfer | Fait | Règles : forme canonique de Coplien, smart pointers, `const`, attributs privés, tags git |
| 1 | Les Limbes | Fait | `LPTF_Socket` encapsule tous les syscalls réseau. Serveur multi-clients via `select()` sans thread ni fork |
| 2 | Luxure | Fait | Protocole binaire `LPTF` : sérialisation/désérialisation. Document RFC rédigé |
| 3 | Gourmandise | Fait | Le client exécute : infos système, processus, commandes shell, keylogger |
| 4 | Avarice | Fait | Interface Qt6 : liste clients avec IP, commandes, réponses, historique, déconnexion |
| 5 | Colère | Fait | PostgreSQL via `LPTF_Database` : clients et logs sauvegardés, statut online/offline |
| 6 | Hérésie | Fait | `LPTF_Analysis` : regex pour téléphones, emails, mots de passe, numéros de carte |
| 7 | Violence | Fait | Cross-platform : interface `ISystemFunctions` avec implémentations Windows et Linux |
| 8 | Ruse | Non fait | Furtivité : console cachée, wrapper, installation discrète, reconnexion automatique |
| 9 | Trahison | Non fait | Propagation du client sur d'autres machines pour test |

---

### Compilation

```bash
cmake -B build -G "MinGW Makefiles" \
  -DCMAKE_PREFIX_PATH="C:/Program Files/msys64/mingw64"

cmake --build build
```

### Exécution

```bash
# Serveur GUI
.\build\server\server_gui.exe

# Serveur console
.\build\server\server.exe

# Client
.\build\client\client.exe
```

### Tests

```bash
.\build\tests\test_packet.exe
.\build\tests\test_database.exe
.\build\tests\test_client.exe
.\build\tests\test_gui.exe
```

---

### Configuration base de données

```sql
CREATE DATABASE lptf_db;
CREATE USER lptf_user WITH PASSWORD 'votremotdepasse';
GRANT ALL PRIVILEGES ON DATABASE lptf_db TO lptf_user;
GRANT ALL ON SCHEMA public TO lptf_user;
ALTER DEFAULT PRIVILEGES IN SCHEMA public
  GRANT ALL ON TABLES TO lptf_user;
ALTER DEFAULT PRIVILEGES IN SCHEMA public
  GRANT ALL ON SEQUENCES TO lptf_user;
```

---

### Tags Git

| Tag | Cercle |
|:---:|:-------|
| `v1.0` | Cercle 1 — Sockets |
| `v2.0` | Cercle 2 — Protocole |
| `v3.0` | Cercle 3 — Commandes client |
| `v4.0` | Cercle 4 — Interface Qt |
| `v5.0` | Cercle 5 — PostgreSQL |
| `v6.0` | Cercle 6 — Analyse |
| `v7.0` | Cercle 7 — Cross-platform |

---

### Équipe

| Développeur | Responsabilités |
|:-----------:|:---------------|
| DEV 1 | Serveur, Qt, PostgreSQL, LPTF_Analysis, tests |
| DEV 2 | Client, implémentations Windows/Linux, keylogger |

---

*Projet réalisé à La Plateforme — La grande école du numérique pour tous*
