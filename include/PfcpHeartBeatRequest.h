#pragma once
#include "MessageBase.h"
#include "CommonEnums.h"
#include "CommonStructs.h"
#include "CommonClass.h"
#include "cstring"  // For std::memcpy
#include <iomanip>	// For std::setw and std::setfill
#include <vector>
#include <optional>

template<Mode M>
class PfcpHeartBeatRequest : public MessageBase<M>
{
	Flags flags;
	MessageType messageType;
	uint16_t length;
	uint32_t sequenceNumber;
	std::optional<RecoveryTimeStamp> recoveryTimeStamp;

	std::optional<std::vector<uint8_t>> encode(EncoderBase& e) {
		std::vector<uint8_t> encodedData{};
		encodedData.push_back((flags.Version << 5) | (flags.spare1 << 4) | (flags.spare2 << 3) | (flags.FO << 2) | (flags.MP << 1) | flags.S);
		encodedData.push_back(static_cast<uint8_t>(messageType));
		encodedData.push_back(static_cast<uint8_t>((length & 0xff00) >> 8));
		encodedData.push_back(static_cast<uint8_t>(length & 0x00ff));
		encodedData.push_back(static_cast<uint8_t>((sequenceNumber & 0x00ff0000) >> 16));
		encodedData.push_back(static_cast<uint8_t>((sequenceNumber & 0x0000ff00) >> 8));
		encodedData.push_back(static_cast<uint8_t>(sequenceNumber & 0x000000ff));
		encodedData.push_back(static_cast<uint8_t>(0));

		if (recoveryTimeStamp.has_value()) {
			encodedData.push_back(0x00);
			encodedData.push_back(0x60);
			encodedData.push_back(0x00);
			encodedData.push_back(0x04);
			encodedData.push_back(static_cast<uint8_t>((recoveryTimeStamp.value().getTimeStamp() & 0xff000000) >> 24));
			encodedData.push_back(static_cast<uint8_t>((recoveryTimeStamp.value().getTimeStamp() & 0x00ff0000) >> 16));
			encodedData.push_back(static_cast<uint8_t>((recoveryTimeStamp.value().getTimeStamp() & 0x0000ff00) >> 8));
			encodedData.push_back(static_cast<uint8_t>((recoveryTimeStamp.value().getTimeStamp() & 0x000000ff)));
		}

		return std::optional<std::vector<uint8_t>>{encodedData};
	}

	std::optional<std::vector<uint8_t>> decode(DecoderBase& d) {
		uint8_t offset{ 0 };
		flags.Version = (d.getEncodedBuffer()[offset] >> 5) & 0x07; // Extracting the 3 bits for Version
		flags.FO = (d.getEncodedBuffer()[offset] >> 2) & 0x01; // Extracting the 1 bit for FO
		flags.MP = (d.getEncodedBuffer()[offset] >> 1) & 0x01; // Extracting the 1 bit for MP
		flags.S = d.getEncodedBuffer()[offset] & 0x01; // Extracting the 1 bit for S

		offset++;
		messageType = static_cast<MessageType>(d.getEncodedBuffer()[offset++]);
		length = (static_cast<uint16_t>(d.getEncodedBuffer()[offset]) << 8) | d.getEncodedBuffer()[offset + 1];
		offset += 2;
		sequenceNumber = (static_cast<uint32_t>(d.getEncodedBuffer()[offset]) << 16)
			| (static_cast<uint32_t>(d.getEncodedBuffer()[offset + 1]) << 8)
			| d.getEncodedBuffer()[offset + 2];
		offset += 3;
		offset += 1; // Skip spare byte

		while (offset < d.getEncodedBuffer().size())
		{
			uint16_t ieType = static_cast<uint16_t>(d.getEncodedBuffer()[offset] << 8) | d.getEncodedBuffer()[offset + 1];
			offset += 2;
			uint16_t ieLength = static_cast<uint16_t>(d.getEncodedBuffer()[offset] << 8) | d.getEncodedBuffer()[offset + 1];
			offset += 2;
			// Process the IE based on its type and length
			switch (static_cast<IEType>(ieType)) {
				case IEType::PFCP_RECOVERY_TIME_STAMP: // Recovery Time Stamp
				{
					// Process Recovery Time Stamp IE
					recoveryTimeStamp = std::make_optional<RecoveryTimeStamp>(
						static_cast<uint32_t>(d.getEncodedBuffer()[offset]) << 24 |
						static_cast<uint32_t>(d.getEncodedBuffer()[offset + 1]) << 16 |
						static_cast<uint32_t>(d.getEncodedBuffer()[offset + 2]) << 8 |
						static_cast<uint32_t>(d.getEncodedBuffer()[offset + 3]));
					offset += ieLength; // Move offset by the length of the IE
				}
				break;
			}

		}
		return std::nullopt;
	}
public:
	explicit PfcpHeartBeatRequest(
		Flags f,
		MessageType mt,
		uint16_t len,
		uint32_t seqNum,
		std::optional<RecoveryTimeStamp> rts
	) : MessageBase<M>(), flags(f), messageType(mt), length(len), sequenceNumber(seqNum), recoveryTimeStamp(rts) {
		static_assert(M == Mode::ENCODER, "ENCODER MODE ;");
	}
	explicit PfcpHeartBeatRequest(const std::vector<uint8_t>& buffer) : MessageBase<M>(M, buffer) {
		static_assert(M == Mode::DECODER, "DECODER, passing buffer is required");
	}
	void printDecodedData() {
		std::cout << "PFCP HeartBeat Request Data:\n";
		std::cout << "Version : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(flags.Version) << "\n"
			<< "Follow On : " << static_cast<bool>(flags.FO) << "\n"
			<< "Message Priority : " << static_cast<bool>(flags.MP) << "\n"
			<< "SEID : " << static_cast<bool>(flags.S) << "\n"
			<< "Message Type : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int> (messageType) << "\n"
			<< "Length : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(length) << "\n"
			<< "Sequence Number : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(sequenceNumber) << std::endl;

		if (recoveryTimeStamp.has_value()) {
			std::cout << "Recovery Time Stamp : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(recoveryTimeStamp->getTimeStamp()) << std::endl;
		}
	}
};