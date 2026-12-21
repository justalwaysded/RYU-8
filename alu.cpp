#include "alu.hpp"

ALUResult ALU::add(uint8_t a, uint8_t b) {
    const auto result = static_cast<uint16_t>(a) + b;
    const auto value = static_cast<uint8_t>(result);

    return {value, result > 255, value == 0};
}

ALUResult ALU::bitAnd(uint8_t a, uint8_t b) {
    const auto value = static_cast<uint8_t>(a & b);

    return {value, false, value == 0};
}

ALUResult ALU::bitOr(uint8_t a, uint8_t b) {
    const auto value = static_cast<uint8_t>(a | b);

    return {value, false, value == 0};
}

ALUResult ALU::bitXor(uint8_t a, uint8_t b) {
    const auto value = static_cast<uint8_t>(a ^ b);

    return {value, false, value == 0};
}

ALUResult ALU::bitNot(uint8_t value) {
    const auto result = static_cast<uint8_t>(~value);

    return {result, false, result == 0};
}

ALUResult ALU::subtract(uint8_t a, uint8_t b) {
    const auto result = static_cast<uint8_t>(a - b);

    return {result, a < b, result == 0};
}

ALUResult ALU::shiftLeft(uint8_t value) {
    const auto result = static_cast<uint8_t>(value << 1);

    return {result, (value & 0x80) != 0, result == 0};
}

ALUResult ALU::shiftRight(uint8_t value) {
    const auto result = static_cast<uint8_t>(value >> 1);

    return {result, (value & 0x01) != 0, result == 0};
}
