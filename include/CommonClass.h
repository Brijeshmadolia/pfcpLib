#pragma once
#include <cstdint>
#include <variant>
#include <array>

#include <type_traits>
#include "CommonEnums.h"

using IPv4Address = std::array<uint8_t, 4>; // For IPv4
using IPv6Address = std::array<uint8_t, 16>; // For IPv6
using FQDNAddress = std::string; // For FQDN
using NetworkEndpoint = std::variant<IPv4Address, IPv6Address, FQDNAddress>;

class NodeID {
private:
	NetworkEndpoint	address;
public:
	NodeID(NetworkEndpoint ep) : address(std::move(ep)) {
	}
	NetworkEndpoint getAddress() const { return address; }
	friend std::ostream& operator<<(std::ostream& os, const NodeID& p);
};

std::ostream& operator<<(std::ostream& os, const NodeID& p) {
    os << "NodeID: ";
    std::visit([&os](const auto& addr) {
		using T = std::decay_t<decltype(addr)>;
		if constexpr (std::is_same_v < T, IPv4Address>) {
			os << std::to_string(addr[0]) + "." + std::to_string(addr[1]) + "." + std::to_string(addr[2]) + "." + std::to_string(addr[3]);
		} else if constexpr (std::is_same_v < T, IPv6Address>) {
			os << "IPV6Address";
		} else if constexpr (std::is_same_v < T, FQDNAddress>) {
			os << "FQDNAddress";
		}
    }, p.getAddress());
    return os;
}

class RecoveryTimeStamp {
private:
	uint32_t timeStamp;
public:
	RecoveryTimeStamp(uint32_t t) : timeStamp(t) {}
	uint32_t getTimeStamp() const { return timeStamp; }
};

class CPFunctionFeatures {
private:
	uint8_t features;
public:
	CPFunctionFeatures(uint8_t f) : features(f) {}
	uint8_t getFeatures() const { return features; }

};