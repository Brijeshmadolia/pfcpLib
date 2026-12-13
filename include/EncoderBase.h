#pragma once
#include <vector>
#include <cstdint>

class EncoderBase
{
public:
	virtual ~EncoderBase() = default;
	virtual std::vector<uint8_t> encode() = 0;
};