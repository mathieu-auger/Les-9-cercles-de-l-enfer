#include <gtest/gtest.h>
#include "LPTF_Packet/LPTF_Packet.hpp"

// ── Test 1: Check the magic bytes in the header ────────────────────────────────
// Each packet should start with 'L','P','T','F'
// If the magic word is incorrect — the packet is rejected during deserialization
TEST(LPTFPacketTest, MagicBytesAreCorrect)
{
    LPTF_Packet packet;
    packet.setType(PacketType::PING);
    packet.setStatus(PacketStatus::REQUEST);

    std::vector<uint8_t> data = packet.serialize();

    EXPECT_EQ(data[0], 'L');
    EXPECT_EQ(data[1], 'P');
    EXPECT_EQ(data[2], 'T');
    EXPECT_EQ(data[3], 'F');
}

// ── Test 2: Serialize and deserialize the packet type ────────────────────────────
// After serialization and deserialization, the packet type should remain unchanged
TEST(LPTFPacketTest, SerializeDeserializeType)
{
    LPTF_Packet original;
    original.setType(PacketType::GET_SYSINFO);
    original.setStatus(PacketStatus::REQUEST);

    std::vector<uint8_t> data = original.serialize();

    LPTF_Packet restored;
    bool success = restored.deserialize(data);

    EXPECT_TRUE(success);
    EXPECT_EQ(restored.getType(), PacketType::GET_SYSINFO);
}

// ── Test 3: Serialize and deserialize the payload ────────────────────────────────
// Payload (useful data) should be preserved without changes
TEST(LPTFPacketTest, SerializeDeserializePayload)
{
    LPTF_Packet original;
    original.setType(PacketType::EXEC_CMD);
    original.setStatus(PacketStatus::REQUEST);
    original.setPayload("ls -la");

    std::vector<uint8_t> data = original.serialize();

    LPTF_Packet restored;
    restored.deserialize(data);

    EXPECT_EQ(restored.getPayloadStr(), "ls -la");
}

// ── Test 4: Check the payload size ────────────────────────────────────────────────
// payloadSize in the header should match the actual length of the data
TEST(LPTFPacketTest, PayloadSizeIsCorrect)
{
    LPTF_Packet packet;
    packet.setType(PacketType::RES_CMD);
    packet.setStatus(PacketStatus::SUCCESS);
    packet.setPayload("Hello World");

    EXPECT_EQ(packet.getPayloadSize(), 11u);
}

// ── Test 5: Deserialize invalid data returns false ──────────────────
// If the data is corrupted or invalid — deserialize should return false
TEST(LPTFPacketTest, DeserializeInvalidDataReturnsFalse)
{
    LPTF_Packet packet;
    std::vector<uint8_t> invalidData = {0x00, 0x01, 0x02};

    bool success = packet.deserialize(invalidData);

    EXPECT_FALSE(success);
}

// ── Test 6: Deserialize with wrong magic word returns false ─────────
// If the magic word is not 'LPTF' — the packet is rejected
TEST(LPTFPacketTest, DeserializeWrongMagicReturnsFalse)
{
    LPTF_Packet original;
    original.setType(PacketType::PING);
    original.setStatus(PacketStatus::REQUEST);

    std::vector<uint8_t> data = original.serialize();

    // Corrupt the magic word
    data[0] = 'X';
    data[1] = 'X';
    data[2] = 'X';
    data[3] = 'X';

    LPTF_Packet restored;
    bool success = restored.deserialize(data);

    EXPECT_FALSE(success);
}

// ── Test 7: Packet status is preserved after serialization ───────────────────
// PacketStatus::SUCCESS should remain after serialization and deserialization
TEST(LPTFPacketTest, StatusIsPreservedAfterSerialization)
{
    LPTF_Packet original;
    original.setType(PacketType::RES_SYSINFO);
    original.setStatus(PacketStatus::SUCCESS);
    original.setPayload("Windows 10");

    std::vector<uint8_t> data = original.serialize();

    LPTF_Packet restored;
    restored.deserialize(data);

    EXPECT_EQ(restored.getStatus(), PacketStatus::SUCCESS);
}