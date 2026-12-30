#pragma once
#include <cstdint>
#include <variant>
#include <array>

#include <type_traits>
#include <optional>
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

class UPResourceInformation {
private:
	uint8_t bitmask{0};
	std::optional<std::pair<uint8_t,uint8_t>> teidRange{std::nullopt};
	std::optional<IPv4Address> v4Address{std::nullopt};
	std::optional<IPv6Address> v6Address{ std::nullopt };
	std::optional<std::string> networkInstance{std::nullopt};
	std::optional<SourceInterface> srcInterface{ std::nullopt };
public:
	UPResourceInformation(std::optional<std::pair<uint8_t,uint8_t>> tr = std::nullopt, std::optional<IPv4Address> v4 = std::nullopt, std::optional<IPv6Address> v6 = std::nullopt, std::optional<std::string> nI = std::nullopt, std::optional<SourceInterface> srcIntf = std::nullopt) :
		teidRange(tr), v4Address(v4), v6Address(v6), networkInstance(nI), srcInterface(srcIntf){

		if (srcInterface.has_value()) {
			bitmask |= 0x40;
		}

		if (networkInstance.has_value()) {
			bitmask |= 0x20;
		}

		if (teidRange.has_value()) {
			bitmask |= (teidRange.value().first << 2);
		}

		if (v6Address.has_value()) {
			bitmask |= 0x20;
		}

		if (v4Address.has_value()) {
			bitmask |= 0x01;
		}

	}
	uint8_t getBitmask() const {
		return bitmask;
	}
	const std::optional<std::pair<uint8_t, uint8_t>> getTeidRange() const {
		return teidRange;
	}
	const std::optional<IPv4Address>& getV4Address() const {
		return v4Address;
	}
	const std::optional<IPv6Address>& getV6Address() const {
		return v6Address;
	}
	const std::optional<std::string>& getNetworkInstance() const {
		return networkInstance;
	}
	const std::optional<SourceInterface>& getSourceInterface() const {
		return srcInterface;
	}
};

class FSEID {
private:
	uint8_t bitmask{ 0 };
	uint64_t seid{ 0 };
	std::optional<IPv4Address> v4Address{ std::nullopt };
	std::optional<IPv6Address> v6Address{ std::nullopt };
public:
	FSEID(uint64_t sid, std::optional<IPv4Address> v4 = std::nullopt, std::optional<IPv6Address> v6 = std::nullopt) :
		seid(sid), v4Address(v4), v6Address(v6) {

		if (v4Address.has_value()) {
			bitmask |= 0x02;
		}

		if (v6Address.has_value()) {
			bitmask |= 0x01;
		}
	}
	uint8_t getBitmask() const {
		return bitmask;
	}
	uint64_t getSeid() const {
		return seid;
	}
	const std::optional<IPv4Address>& getV4Address() const {
		return v4Address;
	}
	const std::optional<IPv6Address>& getV6Address() const {
		return v6Address;
	}

};