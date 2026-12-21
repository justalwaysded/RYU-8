#ifndef RYU_8_INSTRUCTION_HPP
#define RYU_8_INSTRUCTION_HPP

#include <cstdint>

enum class Opcode : uint8_t {
    ADD = 1,
    SUB = 2,
    AND = 3,
    OR = 4,
    XOR = 5,
    NOT = 6,
    SHIFT_LEFT = 7,
    SHIFT_RIGHT = 8,
    HALT = 9,
    LOAD = 10,
    STORE = 11,
};

#endif //RYU_8_INSTRUCTION_HPP
