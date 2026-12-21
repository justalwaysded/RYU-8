#ifndef RYU_8_ALU_H
#define RYU_8_ALU_H
#include <cstdint>

struct ALUResult {
    uint8_t value;
    bool carry;
    bool zero;
};

struct ALU {
    static ALUResult add(uint8_t a, uint8_t b);
    static ALUResult bitAnd(uint8_t a, uint8_t b);
    static ALUResult bitOr(uint8_t a, uint8_t b);
    static ALUResult bitXor(uint8_t a, uint8_t b);
    static ALUResult bitNot(uint8_t value);
    static ALUResult subtract(uint8_t a, uint8_t b);
    static ALUResult shiftLeft(uint8_t value);
    static ALUResult shiftRight(uint8_t value);

};

#endif //RYU_8_ALU_H
