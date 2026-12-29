#include "MessageBase.h"
#include "CommonEnums.h"
#include "CommonStructs.h"
#include "CommonClass.h"

template<Mode M>
class PfcpAssociationSetupResponse : public MessageBase<M>
{
	CommonHeader commonHeader;
	std::optional<NodeID> nodeID;
	std::optional<Cause> cause;
	std::optional<RecoveryTimeStamp> recoveryTimeStamp;
	std::optional<UPResourceInformation> upResInfo;
	
	std::optional<std::vector<uint8_t>> encode(EncoderBase& e) {
		std::vector<uint8_t> encodedData{};
		e.EncodeCommonHeader(commonHeader, encodedData);
		if (nodeID.has_value()) {
			e.EncodeNodeID(nodeID.value(), encodedData);
		}
		if (cause.has_value()) {
			e.EncodeCause(cause.value(), encodedData);
		}
		if (recoveryTimeStamp.has_value()) {
			e.EncodeRecoveryTimeStamp(recoveryTimeStamp.value(), encodedData);
		}
		if (upResInfo.has_value()) {
			e.EncodeUserPlaneResourceInfo(upResInfo.value(), encodedData);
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
					nodeID = d.DecodeNodeID(offset);
					offset += ieLength; // Move offset by the length of the IE
				}
				break;
				case IEType::PFCP_CAUSE:
				{
					//std::optional<Cause> cause;
					cause = std::make_optional<Cause > (Cause{ d.getEncodedBuffer()[offset] });
					offset++;
				}
				break;
				case IEType::PFCP_RECOVERY_TIME_STAMP: // Recovery Time Stamp
				{
					recoveryTimeStamp = d.DecodeRecoveryTimeStamp(offset);
					offset += ieLength; // Move offset by the length of the IE
				}
				break;
				case IEType::PFCP_UP_IP_RESOURCE_INFO:
				{	
					upResInfo = d.DecoderUPResourceInformation(offset);
					offset += ieLength;
				}
				break;
				default:
					break;
			}
		}

		return std::nullopt;
	}
public:
	explicit PfcpAssociationSetupResponse(
		Flags f,
		MessageType mt,
		uint16_t len,
		uint32_t seqNum,
		std::optional<NodeID> nid,
		std::optional<Cause> cs,
		std::optional<RecoveryTimeStamp> rts,
		std::optional<UPResourceInformation> upri
	) : MessageBase<M>(), commonHeader{ f, mt, len, seqNum }, nodeID(nid), cause(cs), recoveryTimeStamp(rts), upResInfo(upri) {
		static_assert(M == Mode::ENCODER, "ENCODER MODE ;");
	}
	explicit PfcpAssociationSetupResponse(const std::vector<uint8_t>& buffer) :MessageBase<M>(buffer) {
		static_assert(M == Mode::DECODER, "DECODER, passing buffer is required");
	}
	void printDecodedData() {
		std::cout << "PFCP Association Setup Response Data:\n";
		std::cout << "Version : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.flags.Version) << "\n"
			<< "Follow On : " << static_cast<bool>(commonHeader.flags.FO) << "\n"
			<< "Message Priority : " << static_cast<bool>(commonHeader.flags.MP) << "\n"
			<< "SEID : " << static_cast<bool>(commonHeader.flags.S) << "\n"
			<< "Message Type : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int> (commonHeader.messageType) << "\n"
			<< "Length : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.length) << "\n"
			<< "Sequence Number : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(commonHeader.sequenceNumber) << std::endl;
		if (nodeID.has_value()) {
			std::cout << "Node ID : " << std::hex << std::setw(2) << std::setfill('0') << nodeID.value() << std::endl;
		}
		if (cause.has_value()) {
			std::cout << "Cause : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(cause.value()) << std::endl;
		}
		if (recoveryTimeStamp.has_value()) {
			std::cout << "Recovery Time Stamp : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(recoveryTimeStamp->getTimeStamp()) << std::endl;
		}
		if (upResInfo.has_value()) {
			std::cout << "UP Resource Info : " << std::endl;
			std::cout << "    Bitmask      : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(upResInfo.value().getBitmask()) << std::endl;
			if (upResInfo.value().getTeidRange().has_value()) {
				std::cout << "    teidRange    : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(upResInfo.value().getTeidRange().value().second) << std::endl;
			}
			
			if (upResInfo.value().getV4Address().has_value()) {
				std::cout << "    IPV4 Address    : " ;
				for (auto oct : upResInfo.value().getV4Address().value()) {
					std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(oct) << " ";
				}
				std::cout << std::endl;
			}
			if (upResInfo.value().getV6Address().has_value()) {
				std::cout << "    IPV6 Address    : ";
				for (auto oct : upResInfo.value().getV6Address().value()) {
					std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(oct) << " ";
				}
				std::cout << std::endl;
			}
			if (upResInfo.value().getNetworkInstance().has_value()) {
				std::cout << "    NetworkInstance    : " << upResInfo.value().getNetworkInstance().value() << std::endl;
			}
			if (upResInfo.value().getSourceInterface().has_value()) {
				std::cout << "    SourceInterface    : " << static_cast<int>(upResInfo.value().getSourceInterface().value()) << std::endl;
			}
		}

	}
};