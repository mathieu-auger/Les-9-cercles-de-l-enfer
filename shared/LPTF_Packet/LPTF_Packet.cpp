#include "LPTF_Packet.hpp"
#include <cstring>

// ── Constructeur par défaut ──────────────────────────────────────────────────
LPTF_Packet::LPTF_Packet()
{
    _header.magic[0]    = 'L';
    _header.magic[1]    = 'P';
    _header.magic[2]    = 'T';
    _header.magic[3]    = 'F';
    _header.version     = 1;
    _header.type        = PacketType::PING;
    _header.status      = PacketStatus::REQUEST;
    _header.payloadSize = 0;
}

// ── Constructeur par copie ───────────────────────────────────────────────────
LPTF_Packet::LPTF_Packet(const LPTF_Packet& other)
    : _header(other._header)
    , _payload(other._payload)
{
}

// ── Opérateur d'affectation ──────────────────────────────────────────────────
LPTF_Packet& LPTF_Packet::operator=(const LPTF_Packet& other)
{
    if (this != &other) {
        _header  = other._header;
        _payload = other._payload;
    }
    return *this;
}

// ── Destructeur ──────────────────────────────────────────────────────────────
LPTF_Packet::~LPTF_Packet()
{
}

// ── Setters ──────────────────────────────────────────────────────────────────
void LPTF_Packet::setType(PacketType type)
{
    _header.type = type;
}

void LPTF_Packet::setStatus(PacketStatus status)
{
    _header.status = status;
}

void LPTF_Packet::setPayload(const std::string& data)
{
    _payload.assign(data.begin(), data.end());
    _header.payloadSize = (uint32_t)_payload.size();
}

void LPTF_Packet::setPayload(const std::vector<uint8_t>& data)
{
    _payload = data;
    _header.payloadSize = (uint32_t)_payload.size();
}

// ── serialize() ──────────────────────────────────────────────────────────────
std::vector<uint8_t> LPTF_Packet::serialize() const
{
    std::vector<uint8_t> result;

    const uint8_t* headerBytes = reinterpret_cast<const uint8_t*>(&_header);
    result.insert(result.end(), headerBytes, headerBytes + sizeof(PacketHeader));

    result.insert(result.end(), _payload.begin(), _payload.end());

    return result;
}

// ── deserialize() ────────────────────────────────────────────────────────────
bool LPTF_Packet::deserialize(const std::vector<uint8_t>& data)
{
    if (data.size() < sizeof(PacketHeader))
        return false;

    memcpy(&_header, data.data(), sizeof(PacketHeader));

    if (_header.magic[0] != 'L' || _header.magic[1] != 'P' ||
        _header.magic[2] != 'T' || _header.magic[3] != 'F')
        return false;

    _payload.assign(data.begin() + sizeof(PacketHeader), data.end());

    return true;
}

// ── Getters ──────────────────────────────────────────────────────────────────
PacketType LPTF_Packet::getType() const
{
    return _header.type;
}

PacketStatus LPTF_Packet::getStatus() const
{
    return _header.status;
}

std::string LPTF_Packet::getPayloadStr() const
{
    return std::string(_payload.begin(), _payload.end());
}

const std::vector<uint8_t>& LPTF_Packet::getPayload() const
{
    return _payload;
}

uint32_t LPTF_Packet::getPayloadSize() const
{
    return _header.payloadSize;
}