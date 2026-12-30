#pragma once
#include <cstdint>

struct Flags
{
	uint8_t Version : 3; // 3 bits for Version
	uint8_t spare1 : 1; // 1 bit for spare
	uint8_t spare2 : 1; // 1 bit for spare
	uint8_t FO : 1; // 1 bit for Follow On
	uint8_t MP : 1; // 1 bit for Message Priority
	uint8_t S : 1; // 1 bit for S
};

struct CommonHeader
{
	Flags flags;
	MessageType messageType;
	uint16_t length;
	uint64_t SEID;
	uint32_t sequenceNumber;
	uint8_t msgPriority;

};