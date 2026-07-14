#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

constexpr std::uint8_t kFrameHead1 = 0xAA;
constexpr std::uint8_t kFrameHead2 = 0x55;
constexpr std::size_t kFrameHeaderSize = 5;
constexpr std::size_t kFrameChecksumSize = 1;

enum class Command : std::uint8_t {
    ReadTemperature = 0x01,
    SetMotorSpeed = 0x02,
    ReadAlarmStatus = 0x03,
    Error = 0x7F,
};

struct Frame {
    Command command{};
    std::vector<std::uint8_t> payload;
};

inline std::uint16_t read_u16_be(const std::uint8_t* p) {
    return static_cast<std::uint16_t>((p[0] << 8) | p[1]);
}

inline void write_u16_be(std::vector<std::uint8_t>& out, std::uint16_t value) {
    out.push_back(static_cast<std::uint8_t>((value >> 8) & 0xFF));
    out.push_back(static_cast<std::uint8_t>(value & 0xFF));
}

inline std::uint8_t checksum_xor(const std::vector<std::uint8_t>& bytes, std::size_t begin, std::size_t end) {
    std::uint8_t value = 0;
    for (std::size_t i = begin; i < end; ++i) {
        value ^= bytes[i];
    }
    return value;
}

inline std::vector<std::uint8_t> make_frame(Command command, const std::vector<std::uint8_t>& payload) {
    if (payload.size() > 255) {
        throw std::runtime_error("payload too large for this tutorial protocol");
    }

    std::vector<std::uint8_t> out;
    out.reserve(kFrameHeaderSize + payload.size() + kFrameChecksumSize);
    out.push_back(kFrameHead1);
    out.push_back(kFrameHead2);

    const auto body_length = static_cast<std::uint16_t>(1 + payload.size());
    write_u16_be(out, body_length);
    out.push_back(static_cast<std::uint8_t>(command));
    out.insert(out.end(), payload.begin(), payload.end());
    out.push_back(checksum_xor(out, 2, out.size()));
    return out;
}

inline std::vector<std::uint8_t> text_payload(const std::string& text) {
    return std::vector<std::uint8_t>(text.begin(), text.end());
}

inline std::string payload_to_text(const std::vector<std::uint8_t>& payload) {
    return std::string(payload.begin(), payload.end());
}

class FrameParser {
public:
    void append(const std::uint8_t* data, std::size_t size) {
        buffer_.insert(buffer_.end(), data, data + size);
    }

    bool next(Frame& frame) {
        while (buffer_.size() >= 2 && (buffer_[0] != kFrameHead1 || buffer_[1] != kFrameHead2)) {
            buffer_.erase(buffer_.begin());
        }

        if (buffer_.size() < kFrameHeaderSize) {
            return false;
        }

        const std::uint16_t body_length = read_u16_be(buffer_.data() + 2);
        const std::size_t full_size = kFrameHeaderSize + body_length - 1 + kFrameChecksumSize;
        if (body_length == 0) {
            buffer_.erase(buffer_.begin());
            return false;
        }

        if (buffer_.size() < full_size) {
            return false;
        }

        const std::uint8_t expected = checksum_xor(buffer_, 2, full_size - 1);
        const std::uint8_t actual = buffer_[full_size - 1];
        if (expected != actual) {
            buffer_.erase(buffer_.begin());
            return false;
        }

        frame.command = static_cast<Command>(buffer_[4]);
        frame.payload.assign(buffer_.begin() + kFrameHeaderSize, buffer_.begin() + full_size - 1);
        buffer_.erase(buffer_.begin(), buffer_.begin() + full_size);
        return true;
    }

private:
    std::vector<std::uint8_t> buffer_;
};
