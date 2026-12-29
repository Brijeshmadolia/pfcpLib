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
class PfcpAssociationSetupRequest : public MessageBase<M>
{
	CommonHeader commonHeader;
	std::optional<NodeID> nodeID;
	std::optional<RecoveryTimeStamp> recoveryTimeStamp;
	std::optional<CPFunctionFeatures> cpFunctionFeatures;

	std::optional<std::vector<uint8_t>> encode(EncoderBase& e) {
		std::vector<uint8_t> encodedData{};
		e.EncodeCommonHeader(commonHeader, encodedData);
		if (nodeID.has_value()) {
			e.EncodeNodeID(nodeID.value(), encodedData);
		}
		if (recoveryTimeStamp.has_value()) {
			e.EncodeRecoveryTimeStamp(recoveryTimeStamp.value(), encodedData);
		}
		if (cpFunctionFeatures.has_value()) {
			e.EncodeControlPlaneFunctionFeatures(cpFunctionFeatures.value(), encodedData);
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
				case IEType::PFCP_NODE_ID: // Node ID 
				{
					// Process Node ID IE
					nodeID = d.DecodeNodeID(offset);
					offset += ieLength; // Move offset by the length of the IE
				}
				break;
				case IEType::PFCP_RECOVERY_TIME_STAMP: // Recovery Time Stamp
				{
					recoveryTimeStamp = d.DecodeRecoveryTimeStamp(offset);
					offset += ieLength; // Move offset by the length of the IE
				}
				break;
				case IEType::PFCP_CP_FUNCTION_FEATURES: // CP Function Features
				{
					// Process CP Function Features IE
					d.DecodeCPFunctionFeatures(offset);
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
	explicit PfcpAssociationSetupRequest(
		Flags f,
		MessageType mt,
		uint16_t len,
		uint32_t seqNum,
		std::optional<NodeID> nid,
		std::optional<RecoveryTimeStamp> rts,
		std::optional<CPFunctionFeatures> cff
	) : MessageBase<M>() , commonHeader{ f, mt, len, seqNum }, nodeID(nid), recoveryTimeStamp(rts), cpFunctionFeatures(cff) {
		static_assert(M == Mode::ENCODER, "ENCODER MODE ;");
	}
	explicit PfcpAssociationSetupRequest(const std::vector<uint8_t>& buffer) : MessageBase<M>(buffer) {
		static_assert(M == Mode::DECODER, "DECODER, passing buffer is required");
	}
	void printDecodedData() {
		std::cout << "PFCP Association Setup Request Data:\n";
		std::cout << "Version : " <<std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.flags.Version) <<"\n"
			<< "Follow On : " << static_cast<bool>(commonHeader.flags.FO) << "\n"
			<< "Message Priority : " << static_cast<bool>(commonHeader.flags.MP) << "\n"
			<< "SEID : " << static_cast<bool>(commonHeader.flags.S) << "\n"
			<< "Message Type : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int> (commonHeader.messageType) << "\n"
			<< "Length : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.length) << "\n"
			<< "Sequence Number : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.sequenceNumber) << std::endl;
		if (nodeID.has_value()) {
			std::cout << "Node ID : " << std::hex << std::setw(2) << std::setfill('0') << nodeID.value() << std::endl;
		}
		if (recoveryTimeStamp.has_value()) {
			std::cout << "Recovery Time Stamp : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(recoveryTimeStamp->getTimeStamp()) << std::endl;
		}
		if (cpFunctionFeatures.has_value()) {
			std::cout << "CP Function Features : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(cpFunctionFeatures->getFeatures()) << std::endl;
		}
	}
};