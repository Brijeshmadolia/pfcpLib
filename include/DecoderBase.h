#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <utility>
#include <iomanip>	// For std::setw and std::setfill
#include "CommonClass.h"

class DecoderBase
{
private:
	std::vector<uint8_t> encodedBuffer;
public:
	explicit DecoderBase(std::vector<uint8_t> buffer) : encodedBuffer(buffer) {
	}
	~DecoderBase() = default;
	std::vector<uint8_t> getEncodedBuffer() const { return encodedBuffer; }
	void DecodeCommonHeader(CommonHeader& ch, uint8_t& offset) const {
		ch.flags.Version = (getEncodedBuffer()[offset] >> 5) & 0x07; // Extracting the 3 bits for Version
		ch.flags.FO = (getEncodedBuffer()[offset] >> 2) & 0x01; // Extracting the 1 bit for FO
		ch.flags.MP = (getEncodedBuffer()[offset] >> 1) & 0x01; // Extracting the 1 bit for MP
		ch.flags.S = getEncodedBuffer()[offset] & 0x01; // Extracting the 1 bit for S

		offset++;
		ch.messageType = static_cast<MessageType>(getEncodedBuffer()[offset++]);
		ch.length = (static_cast<uint16_t>(getEncodedBuffer()[offset]) << 8) | getEncodedBuffer()[offset + 1];
		offset += 2;

		if (ch.flags.S)
		{
			std::memcpy(&ch.SEID, getEncodedBuffer().data() + offset, sizeof(ch.SEID));
			offset += 8;
		}
		ch.sequenceNumber = (static_cast<uint32_t>(getEncodedBuffer()[offset]) << 16)
			| (static_cast<uint32_t>(getEncodedBuffer()[offset + 1]) << 8)
			| getEncodedBuffer()[offset + 2];
		offset += 3;
		if (ch.flags.MP) {
			ch.msgPriority = getEncodedBuffer()[offset];
		}
		offset += 1;
	}
	NodeID DecodeNodeID(uint8_t& offset) const {
		// Process Node ID IE
		AddressType addressType = static_cast<AddressType>(getEncodedBuffer()[offset]);
		
		if (addressType == AddressType::IPv4) {
			return NodeID{ 
					NetworkEndpoint{ 
						IPv4Address{
							getEncodedBuffer()[offset + 1], 
							getEncodedBuffer()[offset + 2], 
							getEncodedBuffer()[offset + 3], 
							getEncodedBuffer()[offset + 4] 
						} 
					}
				};
		}
		else if (addressType == AddressType::IPv6) {
			IPv6Address ipv6Addr;
			std::memcpy(ipv6Addr.data(), &getEncodedBuffer()[offset], 16);
			return NodeID{ NetworkEndpoint{ ipv6Addr } };
		}
		else {
			//TBD
			FQDNAddress fqdn{};
			return NodeID{ NetworkEndpoint{ fqdn } };
		}
		
	}
	RecoveryTimeStamp DecodeRecoveryTimeStamp(uint8_t& offset) const {
		return RecoveryTimeStamp(
			static_cast<uint32_t>(getEncodedBuffer()[offset]) << 24 |
			static_cast<uint32_t>(getEncodedBuffer()[offset + 1]) << 16 |
			static_cast<uint32_t>(getEncodedBuffer()[offset + 2]) << 8 |
			static_cast<uint32_t>(getEncodedBuffer()[offset + 3]));
	}
	CPFunctionFeatures DecodeCPFunctionFeatures(uint8_t& offset) const {
		return CPFunctionFeatures(static_cast<CPFunctionFeatures>(getEncodedBuffer()[offset]));
	}
	UPResourceInformation DecoderUPResourceInformation(uint8_t& offset) const {
		uint8_t bitmask = getEncodedBuffer()[offset++];
		std::optional<std::pair<uint8_t,uint8_t>> teidri{ std::nullopt };
		std::optional<IPv4Address> n4Ip{ std::nullopt };
		std::optional<IPv6Address> n6Ip{ std::nullopt };
		std::optional<std::string> nI{ std::nullopt };
		std::optional<SourceInterface> sI{ std::nullopt };

		if (bitmask & 0x1c) {
			teidri = std::make_pair(static_cast<uint8_t>((bitmask & 0x1c )>> 2), getEncodedBuffer()[offset++]);
		}

		if (bitmask & 0x01) {
			n4Ip = IPv4Address{
				getEncodedBuffer()[offset],
				getEncodedBuffer()[offset + 1],
				getEncodedBuffer()[offset + 2],
				getEncodedBuffer()[offset + 3]
			};
			offset += 4;
		}
		if (bitmask & 0x02) {
			n6Ip = IPv6Address{
				getEncodedBuffer()[offset],
				getEncodedBuffer()[offset + 1],
				getEncodedBuffer()[offset + 2],
				getEncodedBuffer()[offset + 3],
				getEncodedBuffer()[offset + 4],
				getEncodedBuffer()[offset + 5],
				getEncodedBuffer()[offset + 6],
				getEncodedBuffer()[offset + 7],
				getEncodedBuffer()[offset + 8],
				getEncodedBuffer()[offset + 9],
				getEncodedBuffer()[offset + 10],
				getEncodedBuffer()[offset + 11],
				getEncodedBuffer()[offset + 12],
				getEncodedBuffer()[offset + 13],
				getEncodedBuffer()[offset + 14],
				getEncodedBuffer()[offset + 15]
			};
			offset += 16;
		}
		if (bitmask & 0x20) {
			uint8_t length = static_cast<int>(getEncodedBuffer()[offset++]);
			nI = std::string(reinterpret_cast<const char*>(&getEncodedBuffer()[offset]), length);
		}
		if (bitmask & 0x40) {
			sI = static_cast<SourceInterface>(getEncodedBuffer()[offset++]);
		}
		return UPResourceInformation{ teidri, n4Ip, n6Ip, nI, sI };
	}
	FSEID DecodeFseid(uint8_t& offset) const {
		std::optional<IPv4Address> n4Ip{ std::nullopt };
		std::optional<IPv6Address> n6Ip{ std::nullopt };
		uint8_t bitmask = getEncodedBuffer()[offset++];
		uint64_t seid{0};
		std::memcpy(&seid, getEncodedBuffer().data() + offset, sizeof(seid));
		offset += 8;

		if (bitmask & 0x02) {
			n4Ip = IPv4Address{
				getEncodedBuffer()[offset],
				getEncodedBuffer()[offset + 1],
				getEncodedBuffer()[offset + 2],
				getEncodedBuffer()[offset + 3]
			};
			offset += 4;
		}
		if (bitmask & 0x01) {
			n6Ip = IPv6Address{
				getEncodedBuffer()[offset],
				getEncodedBuffer()[offset + 1],
				getEncodedBuffer()[offset + 2],
				getEncodedBuffer()[offset + 3],
				getEncodedBuffer()[offset + 4],
				getEncodedBuffer()[offset + 5],
				getEncodedBuffer()[offset + 6],
				getEncodedBuffer()[offset + 7],
				getEncodedBuffer()[offset + 8],
				getEncodedBuffer()[offset + 9],
				getEncodedBuffer()[offset + 10],
				getEncodedBuffer()[offset + 11],
				getEncodedBuffer()[offset + 12],
				getEncodedBuffer()[offset + 13],
				getEncodedBuffer()[offset + 14],
				getEncodedBuffer()[offset + 15]
			};
			offset += 16;
		}

		return FSEID{ seid, n4Ip, n6Ip};
	}
};