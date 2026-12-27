#include "MessageBase.h"
#include "CommonEnums.h"
#include "CommonStructs.h"
#include "CommonClass.h"

template<Mode M>
class PfcpAssociationSetupResponse : public MessageBase<M>
{
	Flags flags;
	MessageType messageType;
	uint16_t length;
	uint32_t sequenceNumber;
	std::optional<NodeID> nodeID;
	std::optional<Cause> cause;
	std::optional<RecoveryTimeStamp> recoveryTimeStamp;
	std::optional<UPResourceInformation> upResInfo;
	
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
		if (nodeID.has_value()) {
			encodedData.push_back(0x00);
			encodedData.push_back(0x3c);
			encodedData.push_back(0x00);
			encodedData.push_back(0x05);
			encodedData.push_back(0x00);

			auto node = nodeID.value().getAddress();
			if (std::holds_alternative<IPv4Address>(node)) {
				std::cout << "Contains IPv4Address:" << '\n';
				auto v = std::get<IPv4Address>(node);
				encodedData.push_back(v[0]);
				encodedData.push_back(v[1]);
				encodedData.push_back(v[2]);
				encodedData.push_back(v[3]);
			}
			else if (std::holds_alternative<IPv6Address>(node)) {
				std::cout << "Contains IPv6Address:" << '\n';
				std::cout << "TBD" << "\n";
			}
		}
		if (cause.has_value()) {
			encodedData.push_back(0x00);
			encodedData.push_back(0x13);
			encodedData.push_back(0x00);
			encodedData.push_back(0x01);
			encodedData.push_back(static_cast<uint8_t>(cause.value()));
		}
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
		if (upResInfo.has_value()) {
			encodedData.push_back(0x00);
			encodedData.push_back(0x74);
			encodedData.push_back(0x00);
			encodedData.push_back(0x0f);
			encodedData.push_back(upResInfo.value().getBitmask());

			if (upResInfo.value().getTeidRange().has_value()) {
				encodedData.push_back(upResInfo.value().getTeidRange().value());
			}
			if (upResInfo.value().getV4Address().has_value()) {
				for (auto oct : upResInfo.value().getV4Address().value()) {
					encodedData.push_back(oct);
				}
			}
			if (upResInfo.value().getV6Address().has_value()) {
				for (auto oct : upResInfo.value().getV6Address().value()) {
					encodedData.push_back(oct);
				}
			}
			if (upResInfo.value().getNetworkInstance().has_value()) {
				encodedData.push_back(upResInfo.value().getNetworkInstance().value().size());
				for (auto oct : upResInfo.value().getNetworkInstance().value()) {
					encodedData.push_back(oct);
				}
			}
			if (upResInfo.value().getSourceInterface().has_value()) {
				encodedData.push_back(static_cast<uint8_t>(upResInfo.value().getSourceInterface().value()));
			}

			//std::optional<UPResourceInformation> upResInfo;
			//uint8_t bitmask;
			//std::optional<uint8_t> teidRange{ std::nullopt };
			//std::optional<NetworkEndpoint> networkEndpoint{ std::nullopt };
			//std::optional<std::string> networkInstance{ std::nullopt };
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
				case IEType::PFCP_NODE_ID: // Node ID 
				{
					// Process Node ID IE
					AddressType addressType = static_cast<AddressType>(d.getEncodedBuffer()[offset]);

					if (addressType == AddressType::IPv4) {
						nodeID = std::make_optional<NodeID>(NetworkEndpoint{ IPv4Address{ d.getEncodedBuffer()[offset + 1], d.getEncodedBuffer()[offset + 2], d.getEncodedBuffer()[offset + 3], d.getEncodedBuffer()[offset + 4] } });
					}
					else if (addressType == AddressType::IPv6) {
						IPv6Address ipv6Addr;
						std::memcpy(ipv6Addr.data(), &d.getEncodedBuffer()[offset], 16);
						nodeID = std::make_optional<NodeID>(NetworkEndpoint{ ipv6Addr });
					}
					else {
						std::cerr << "Unsupported Node ID length: " << ieLength << std::endl;
					}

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
				case IEType::PFCP_RECOVERY_TIME_STAMP:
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
				case IEType::PFCP_UP_IP_RESOURCE_INFO:
				{	
					uint8_t startByte{ offset };
					uint8_t bitmask = d.getEncodedBuffer()[offset++];
					std::cout << "BITMASK ============>  " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(bitmask) << std::endl;

					std::optional<uint8_t> teidri{std::nullopt};
					std::optional<IPv4Address> n4Ip{ std::nullopt };
					std::optional<IPv6Address> n6Ip{ std::nullopt };
					std::optional<std::string> nI{ std::nullopt };
					std::optional<SourceInterface> sI{ std::nullopt };
					
					if (bitmask & 0x1c) {
						std::cout << "TEIDRI present" << std::endl;
						teidri = d.getEncodedBuffer()[offset++];
					}

					if (bitmask & 0x01) {
						std::cout << "IPv4 Present" << std::endl;
						n4Ip = IPv4Address{
							d.getEncodedBuffer()[offset],
							d.getEncodedBuffer()[offset + 1],
							d.getEncodedBuffer()[offset + 2],
							d.getEncodedBuffer()[offset + 3]
						};
						offset += 4;
					}
					if (bitmask & 0x02) {
						std::cout << "IPv6 Present" << std::endl;
						n6Ip = IPv6Address{
							d.getEncodedBuffer()[offset],
							d.getEncodedBuffer()[offset + 1],
							d.getEncodedBuffer()[offset + 2],
							d.getEncodedBuffer()[offset + 3],
							d.getEncodedBuffer()[offset + 4],
							d.getEncodedBuffer()[offset + 5],
							d.getEncodedBuffer()[offset + 6],
							d.getEncodedBuffer()[offset + 7],
							d.getEncodedBuffer()[offset + 8],
							d.getEncodedBuffer()[offset + 9],
							d.getEncodedBuffer()[offset + 10],
							d.getEncodedBuffer()[offset + 11],
							d.getEncodedBuffer()[offset + 12],
							d.getEncodedBuffer()[offset + 13],
							d.getEncodedBuffer()[offset + 14],
							d.getEncodedBuffer()[offset + 15]
						};
						offset += 16;
					}
					if (bitmask & 0x20) {
						std::cout << "ASONI Present" << std::endl;
						uint8_t length = static_cast<int>(d.getEncodedBuffer()[offset++]);
						nI = std::string(reinterpret_cast<const char*>(&d.getEncodedBuffer()[offset]), length);
					}
					if (bitmask & 0x40) {
						std::cout << "ASOSI Present" << std::endl;
						sI = static_cast<SourceInterface>(d.getEncodedBuffer()[offset++]);
					}
					upResInfo = std::make_optional<UPResourceInformation>(teidri, n4Ip, n6Ip, nI, sI);

					offset += ieLength;
				}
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
	) : MessageBase<M>(), flags(f), messageType(mt), length(len), sequenceNumber(seqNum), nodeID(nid), cause(cs),recoveryTimeStamp(rts), upResInfo(upri) {
		static_assert(M == Mode::ENCODER, "ENCODER MODE ;");
	}
	explicit PfcpAssociationSetupResponse(const std::vector<uint8_t>& buffer) :MessageBase<M>(M, buffer) {
		static_assert(M == Mode::DECODER, "DECODER, passing buffer is required");
	}
	void printDecodedData() {
		std::cout << "PFCP Association Setup Response Data:\n";
		std::cout << "Version : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(flags.Version) << "\n"
			<< "Follow On : " << static_cast<bool>(flags.FO) << "\n"
			<< "Message Priority : " << static_cast<bool>(flags.MP) << "\n"
			<< "SEID : " << static_cast<bool>(flags.S) << "\n"
			<< "Message Type : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int> (messageType) << "\n"
			<< "Length : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(length) << "\n"
			<< "Sequence Number : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(sequenceNumber) << std::endl;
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
				std::cout << "    teidRange    : " << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(upResInfo.value().getTeidRange().value()) << std::endl;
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