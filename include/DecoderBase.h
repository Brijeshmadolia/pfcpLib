#pragma once
#include <cstdint>
#include <vector>

class DecoderBase
{
private:
	std::vector<uint8_t> encodedBuffer;
public:
	explicit DecoderBase(std::vector<uint8_t> buffer) : encodedBuffer(buffer) {
	}
	~DecoderBase() = default;
	std::vector<uint8_t> getEncodedBuffer() const { return encodedBuffer; }
	void decode() {
	}
};