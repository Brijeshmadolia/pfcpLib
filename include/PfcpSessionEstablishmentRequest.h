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
class PfcpSessionEstablishmentRequest : public MessageBase<M>
{
	CommonHeader commonHeader;
	std::optional<NodeID> nodeID;
	std::optional<FSEID> fseid;
	std::optional<std::vector<uint8_t>> encode(EncoderBase& e) {
		std::vector<uint8_t> encodedData{};
		e.EncodeCommonHeader(commonHeader, encodedData);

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
				case IEType::PFCP_FSEID:	//F-SEID
				{
					// F-SEID
					fseid = d.DecodeFseid(offset);
					offset += ieLength;
				}
				break;
				case IEType::PFCP_CREATE_PDR: 
				{
					std::cout << "CREATE PDR" << std::endl;
					offset += ieLength;
				}
				break;
				case IEType::PFCP_CREATE_FAR:
				{
					std::cout << "CREATE FAR" << std::endl;
					offset += ieLength;
				}
				break;
				case IEType::PFCP_PDN_TYPE:
				{
					std::cout << "PDN TYPE" << std::endl;
					offset += ieLength;
				}
				break;
				default:
				{	
					offset += ieLength;
				}
				break;
			}
		}

		return std::nullopt;
	}
public:
	explicit PfcpSessionEstablishmentRequest(
		Flags f,
		MessageType mt,
		uint16_t len,
		uint32_t seqNum/*,
		std::optional<NodeID> nid,
		std::optional<RecoveryTimeStamp> rts,
		std::optional<CPFunctionFeatures> cff*/
	) : MessageBase<M>(), commonHeader{ f, mt, len, seqNum }/*, nodeID(nid), recoveryTimeStamp(rts), cpFunctionFeatures(cff)*/ {
		static_assert(M == Mode::ENCODER, "ENCODER MODE ;");
	}
	explicit PfcpSessionEstablishmentRequest(const std::vector<uint8_t>& buffer) : MessageBase<M>(buffer) {
		static_assert(M == Mode::DECODER, "DECODER, passing buffer is required");
	}
	void printDecodedData() {
		std::cout << "PFCP Session Establishment Request Data:\n";
		std::cout << "Version : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.flags.Version) << "\n"
			<< "Follow On : " << static_cast<bool>(commonHeader.flags.FO) << "\n"
			<< "Message Priority : " << static_cast<bool>(commonHeader.flags.MP) << "\n"
			<< "SEID : " << static_cast<bool>(commonHeader.flags.S) << "\n"
			<< "Message Type : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int> (commonHeader.messageType) << "\n"
			<< "Length : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.length) << "\n";
		if (commonHeader.flags.S) {
			std::cout << "SEID : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.SEID) << "\n";
		}
		std::cout << "Sequence Number : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.sequenceNumber) << std::endl;
		if (commonHeader.flags.MP) {
			std::cout << "Message Priority : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.msgPriority) << "\n";
		}
		if (nodeID.has_value()) {
			std::cout << "Node ID : " << std::hex << std::setw(2) << std::setfill('0') << nodeID.value() << std::endl;
		}
		if (fseid.has_value()) {
			std::cout << "FSEID           : " << std::endl;
			std::cout << "     BitMask    : " << std::hex << std::setw(2) << std::setfill('0') << fseid.value().getBitmask() << std::endl;
			std::cout << "     SEID       : " << std::hex << std::setw(2) << std::setfill('0') << fseid.value().getSeid() << std::endl;
			//std::cout << "     V4 Address : " << std::hex << std::setw(2) << std::setfill('0') << fseid.value().getV4Address() << std::endl;
			//std::cout << "     V6 Address : " << std::hex << std::setw(2) << std::setfill('0') << fseid.value().getV6Address() << std::endl;
		}
	}
};