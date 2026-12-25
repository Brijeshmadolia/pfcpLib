#pragma once
#include <vector>
#include <cstdint>

class EncoderBase
{
private:
	std::vector<uint8_t> buffer;
public:
	EncoderBase() = default;
	~EncoderBase() = default;

	std::vector<uint8_t> encode(){
		std::cout << "Encoding PFCP Association Setup Request..." << std::endl;
	}
};