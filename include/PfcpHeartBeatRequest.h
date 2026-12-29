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
	CommonHeader commonHeader;
	std::optional<RecoveryTimeStamp> recoveryTimeStamp;

	std::optional<std::vector<uint8_t>> encode(EncoderBase& e) {
		std::vector<uint8_t> encodedData{};
		e.EncodeCommonHeader(commonHeader, encodedData);
		if (recoveryTimeStamp.has_value()) {
			e.EncodeRecoveryTimeStamp(recoveryTimeStamp.value(), encodedData);
		}
		return std::optional<std::vector<uint8_t>>{encodedData};
	}

	std::optional<std::vector<uint8_t>> decode(DecoderBase& d) {
		uint8_t offset{ 0 };
		d.DecodeCommonHeader(commonHeader, offset);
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
					recoveryTimeStamp = d.DecodeRecoveryTimeStamp(offset);
					offset += ieLength; // Move offset by the length of the IE
				}
				break;
				default:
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
	) : MessageBase<M>(), commonHeader{f, mt, len, seqNum}, recoveryTimeStamp(rts) {
		static_assert(M == Mode::ENCODER, "ENCODER MODE ;");
		commonHeader.flags = f;
	}
	explicit PfcpHeartBeatRequest(const std::vector<uint8_t>& buffer) : MessageBase<M>(buffer) {
		static_assert(M == Mode::DECODER, "DECODER, passing buffer is required");
	}
	void printDecodedData() {
		std::cout << "PFCP HeartBeat Request Data:\n";
		std::cout << "Version : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.flags.Version) << "\n"
			<< "Follow On : " << static_cast<bool>(commonHeader.flags.FO) << "\n"
			<< "Message Priority : " << static_cast<bool>(commonHeader.flags.MP) << "\n"
			<< "SEID : " << static_cast<bool>(commonHeader.flags.S) << "\n"
			<< "Message Type : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int> (commonHeader.messageType) << "\n"
			<< "Length : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.length) << "\n"
			<< "Sequence Number : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.sequenceNumber) << std::endl;
		if (recoveryTimeStamp.has_value()) {
			std::cout << "Recovery Time Stamp : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(recoveryTimeStamp->getTimeStamp()) << std::endl;
		}
	}
};