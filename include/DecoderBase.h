#pragma once
#include <cstdint>
#include <vector>

class DecoderBase
{
	std::vector<uint8_t> encodedBuffer;
public:
	DecoderBase(std::vector<uint8_t> buffer) : encodedBuffer(buffer) {}
	std::vector<uint8_t> getEncodedBuffer() const { return encodedBuffer; }
	virtual ~DecoderBase() = default;
	virtual void decode() = 0;
};