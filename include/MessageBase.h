#pragma once
#include <vector>
#include <memory>
#include <cstdint>
#include "CommonEnums.h"
#include "CommonStructs.h"
#include "DecoderBase.h"
#include "EncoderBase.h"
#include <optional>

template<Mode M>		
class MessageBase
{
public:
	explicit MessageBase() : buffer_({}) {
		encoder_ = std::make_unique<EncoderBase>();
	}
	explicit MessageBase(const std::vector<uint8_t>& buffer) : buffer_(buffer) {
		decoder_ = std::make_unique<DecoderBase>(buffer_);
	}
    virtual ~MessageBase() = default;
	std::optional<std::vector<uint8_t>> execute() {
		if constexpr (M == Mode::ENCODER) {
			return encode(*encoder_);
		}
		else if constexpr ( M == Mode::DECODER) {
			return decode(*decoder_);
		}
		else {
			throw std::runtime_error("Invalid mode for MessageBase execution.");
		}
	}
protected:
	virtual std::optional<std::vector<uint8_t>> encode(EncoderBase& e) = 0;
	virtual std::optional<std::vector<uint8_t>> decode(DecoderBase& d) = 0;
	virtual void printDecodedData() = 0;
private:
	std::vector<uint8_t> buffer_;
	std::unique_ptr<EncoderBase> encoder_;
	std::unique_ptr<DecoderBase> decoder_;
};