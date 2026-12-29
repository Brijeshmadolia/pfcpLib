#pragma once
#include <vector>
#include <cstdint>
#include "CommonClass.h"

class EncoderBase
{
private:
	std::vector<uint8_t> buffer;
public:
	EncoderBase() = default;
	~EncoderBase() = default;

	void EncodeCommonHeader(const CommonHeader & ch, std::vector<uint8_t>& encodedData){
		std::cout << "Encoding PFCP Association Setup Request..." << std::endl;
		encodedData.push_back((ch.flags.Version << 5) | (ch.flags.spare1 << 4) | (ch.flags.spare2 << 3) | (ch.flags.FO << 2) | (ch.flags.MP << 1) | ch.flags.S);
		encodedData.push_back(static_cast<uint8_t>(ch.messageType));
		encodedData.push_back(static_cast<uint8_t>((ch.length & 0xff00) >> 8));
		encodedData.push_back(static_cast<uint8_t>(ch.length & 0x00ff));
		encodedData.push_back(static_cast<uint8_t>((ch.sequenceNumber & 0x00ff0000) >> 16));
		encodedData.push_back(static_cast<uint8_t>((ch.sequenceNumber & 0x0000ff00) >> 8));
		encodedData.push_back(static_cast<uint8_t>(ch.sequenceNumber & 0x000000ff));
		encodedData.push_back(static_cast<uint8_t>(0));
	}

	void EncodeNodeID(const NodeID nodeID, std::vector<uint8_t>& encodedData) {
		encodedData.push_back(0x00);
		encodedData.push_back(0x3c);
		encodedData.push_back(0x00);
		encodedData.push_back(0x05);
		encodedData.push_back(0x00);

		auto node = nodeID.getAddress();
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
	
	void EncodeCause(const Cause& cause, std::vector<uint8_t>& encodedData) {
		encodedData.push_back(0x00);
		encodedData.push_back(0x13);
		encodedData.push_back(0x00);
		encodedData.push_back(0x01);
		encodedData.push_back(static_cast<uint8_t>(cause));
	}

	void EncodeRecoveryTimeStamp(const RecoveryTimeStamp& rts, std::vector<uint8_t>& encodedData) {
		encodedData.push_back(0x00);
		encodedData.push_back(0x60);
		encodedData.push_back(0x00);
		encodedData.push_back(0x04);
		encodedData.push_back(static_cast<uint8_t>((rts.getTimeStamp() & 0xff000000) >> 24));
		encodedData.push_back(static_cast<uint8_t>((rts.getTimeStamp() & 0x00ff0000) >> 16));
		encodedData.push_back(static_cast<uint8_t>((rts.getTimeStamp() & 0x0000ff00) >> 8));
		encodedData.push_back(static_cast<uint8_t>((rts.getTimeStamp() & 0x000000ff)));
	}

	void EncodeControlPlaneFunctionFeatures(const CPFunctionFeatures& cpFuncFeatures, std::vector<uint8_t>& encodedData) {
		encodedData.push_back(0x00);
		encodedData.push_back(0x59);
		encodedData.push_back(0x00);
		encodedData.push_back(0x01);
		encodedData.push_back(cpFuncFeatures.getFeatures());
	}

	void EncodeUserPlaneResourceInfo(const UPResourceInformation& upResInfo, std::vector<uint8_t>& encodedData) {
		encodedData.push_back(0x00);
		encodedData.push_back(0x74);
		encodedData.push_back(0x00);
		encodedData.push_back(0x0f);
		encodedData.push_back(upResInfo.getBitmask());

		if (upResInfo.getTeidRange().has_value()) {
			encodedData.push_back(upResInfo.getTeidRange().value().second);
		}
		if (upResInfo.getV4Address().has_value()) {
			for (auto oct : upResInfo.getV4Address().value()) {
				encodedData.push_back(oct);
			}
		}
		if (upResInfo.getV6Address().has_value()) {
			for (auto oct : upResInfo.getV6Address().value()) {
				encodedData.push_back(oct);
			}
		}
		if (upResInfo.getNetworkInstance().has_value()) {
			encodedData.push_back(upResInfo.getNetworkInstance().value().size());
			for (auto oct : upResInfo.getNetworkInstance().value()) {
				encodedData.push_back(oct);
			}
		}
		if (upResInfo.getSourceInterface().has_value()) {
			encodedData.push_back(static_cast<uint8_t>(upResInfo.getSourceInterface().value()));
		}
	}
};