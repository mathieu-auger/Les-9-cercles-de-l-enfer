#pragma once

#include <winsock2.h>
#include <string>
#include <vector>
#include <cstdint>

// ── Types de paquets ─────────────────────────────────────────────────────────
enum class PacketType : uint16_t {
    // Cercle 1 — Réseau
    PING            = 0x0001,
    PONG            = 0x0002,

    // Cercle 3 — Collecte
    GET_SYSINFO     = 0x0101,
    RES_SYSINFO     = 0x0102,
    START_KEYLOG    = 0x0103,
    STOP_KEYLOG     = 0x0104,
    RES_KEYLOG      = 0x0105,
    GET_PROCESSES   = 0x0106,
    RES_PROCESSES   = 0x0107,
    EXEC_CMD        = 0x0108,
    RES_CMD         = 0x0109,

    // Cercle 6 — Analyse
    REQ_ANALYSIS    = 0x0601,
    RES_ANALYSIS    = 0x0602,

    // Général
    PACKET_ERROR           = 0xFFFF
};

// ── Statuts ──────────────────────────────────────────────────────────────────
enum class PacketStatus : uint8_t {
    REQUEST  = 0x00,
    SUCCESS  = 0x01,
    PACKET_ERROR    = 0x02
};

// ── Header binaire ───────────────────────────────────────────────────────────
#pragma pack(push, 1)
struct PacketHeader {
    uint8_t      magic[4];      // 'L','P','T','F'
    uint8_t      version;       // version du protocole
    PacketType   type;          // type du paquet
    PacketStatus status;        // statut
    uint32_t     payloadSize;   // taille du payload en octets
};
#pragma pack(pop)

// ── Classe LPTF_Packet ───────────────────────────────────────────────────────
class LPTF_Packet {

private:
    PacketHeader         _header;
    std::vector<uint8_t> _payload;

public:
    // ── Forme canonique de Coplien ──────────────
    LPTF_Packet();
    LPTF_Packet(const LPTF_Packet& other);
    LPTF_Packet& operator=(const LPTF_Packet& other);
    ~LPTF_Packet();

    // ── Construction du paquet ──────────────────
    void setType(PacketType type);
    void setStatus(PacketStatus status);
    void setPayload(const std::string& data);
    void setPayload(const std::vector<uint8_t>& data);

    // ── Sérialisation ───────────────────────────
    std::vector<uint8_t> serialize() const;
    bool                 deserialize(const std::vector<uint8_t>& data);

    // ── Getters ─────────────────────────────────
    PacketType                   getType()        const;
    PacketStatus                 getStatus()      const;
    std::string                  getPayloadStr()  const;
    const std::vector<uint8_t>&  getPayload()     const;
    uint32_t                     getPayloadSize() const;
};