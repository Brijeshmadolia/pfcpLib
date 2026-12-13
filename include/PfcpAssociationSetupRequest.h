#pragma once
#include "EncoderBase.h"
#include "DecoderBase.h"
#include "CommonEnums.h"
#include "CommonStructs.h"
#include "CommonClass.h"
#include "cstring"  // For std::memcpy
#include <iomanip>	// For std::setw and std::setfill
#include <vector>
#include <optional>

class PfcpAssociationSetupRequest : public EncoderBase, public DecoderBase
{
	Flags flags;
	MessageType messageType;
	uint16_t length;
	uint32_t sequenceNumber;
	std::optional<NodeID> nodeID;
	std::optional<RecoveryTimeStamp> recoveryTimeStamp;
	std::optional<CPFunctionFeatures> cpFunctionFeatures;
public:
	PfcpAssociationSetupRequest() :DecoderBase({}) {}
	PfcpAssociationSetupRequest(std::vector<uint8_t> buffer) : DecoderBase(buffer) {}

	std::vector<uint8_t> encode() {
		return {};
	}
	void decode() {
		uint8_t offset{ 0 };
		flags.Version = (getEncodedBuffer()[offset] >> 5) & 0x07; // Extracting the 3 bits for Version
		flags.FO = (getEncodedBuffer()[offset] >> 2) & 0x01; // Extracting the 1 bit for FO
		flags.MP = (getEncodedBuffer()[offset] >> 1) & 0x01; // Extracting the 1 bit for MP
		flags.S = getEncodedBuffer()[offset] & 0x01; // Extracting the 1 bit for S
		
		offset++;
		messageType = static_cast<MessageType>(getEncodedBuffer()[offset++]);
		length = (static_cast<uint16_t>(getEncodedBuffer()[offset]) << 8) | getEncodedBuffer()[offset + 1];
		offset+=2;
		sequenceNumber = (static_cast<uint32_t>(getEncodedBuffer()[offset]) << 16)
			| (static_cast<uint32_t>(getEncodedBuffer()[offset + 1]) << 8) 
			| getEncodedBuffer()[offset + 2];
		offset+=3;
		offset += 1; // Skip spare byte

		while (offset < getEncodedBuffer().size())
		{
			uint16_t ieType = static_cast<uint16_t>(getEncodedBuffer()[offset] << 8) | getEncodedBuffer()[offset + 1];
			offset+=2;
			uint16_t ieLength = static_cast<uint16_t>(getEncodedBuffer()[offset] << 8) | getEncodedBuffer()[offset + 1];
			offset += 2;
			// Process the IE based on its type and length
			switch (static_cast<IEType>(ieType)) {
			case IEType::PFCP_NODE_ID: // Node ID 
					{
						// Process Node ID IE
						AddressType addressType = static_cast<AddressType>(getEncodedBuffer()[offset]);
						
						if (addressType == AddressType::IPv4) {
							nodeID = std::make_optional<NodeID>(NetworkEndpoint{IPv4Address{getEncodedBuffer()[offset+1], getEncodedBuffer()[offset + 2], getEncodedBuffer()[offset + 3], getEncodedBuffer()[offset + 4]}});
						}
						else if (addressType == AddressType::IPv6) {
							IPv6Address ipv6Addr;
							std::memcpy(ipv6Addr.data(), &getEncodedBuffer()[offset], 16);
							nodeID = std::make_optional<NodeID>(NetworkEndpoint{ ipv6Addr });
						}
						else {
							std::cerr << "Unsupported Node ID length: " << ieLength << std::endl;
						}
						
						offset += ieLength; // Move offset by the length of the IE
					}
					break;
			case IEType::PFCP_RECOVERY_TIME_STAMP: // Recovery Time Stamp
					{
						// Process Recovery Time Stamp IE
						recoveryTimeStamp = std::make_optional<RecoveryTimeStamp>(
							static_cast<uint32_t>(getEncodedBuffer()[offset]) << 24 |
							static_cast<uint32_t>(getEncodedBuffer()[offset + 1]) << 16 |
							static_cast<uint32_t>(getEncodedBuffer()[offset + 2]) << 8 |
							static_cast<uint32_t>(getEncodedBuffer()[offset + 3]));
						offset += ieLength; // Move offset by the length of the IE
					}
					break;
			case IEType::PFCP_CP_FUNCTION_FEATURES: // CP Function Features
					{
						// Process CP Function Features IE
						cpFunctionFeatures = std::make_optional<CPFunctionFeatures>(static_cast<CPFunctionFeatures>(getEncodedBuffer()[offset]));
						offset += ieLength; // Move offset by the length of the IE
					}
					break;
			}
		}
	}
	void printDecodedData() {
		std::cout << "PFCP Association Setup Request Data:\n";
		std::cout << "Version : " <<std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(flags.Version) <<"\n"
			<< "Follow On : " << static_cast<bool>(flags.FO) << "\n"
			<< "Message Priority : " << static_cast<bool>(flags.MP) << "\n"
			<< "SEID : " << static_cast<bool>(flags.S) << "\n"
			<< "Message Type : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int> (messageType) << "\n"
			<< "Length : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(length) << "\n"
			<< "Sequence Number : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(sequenceNumber) << std::endl;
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