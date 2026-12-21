#pragma once

#include <cstdint>
#include <array>

struct CPU {
    std::array<uint8_t, 4> registers{};

    std::array<uint8_t, 256> memory{};

    // program counter
    uint8_t pc = 0;

    // CF (Carry); ZF (Zero)
    bool CF = false;
    bool ZF = false;
    bool running = true;

    void reset();
    bool halt();
    void advancePC();

    void setRegister(uint8_t index, uint8_t value);
    [[nodiscard]] uint8_t getRegister(uint8_t index) const;
    bool addRegisters(uint8_t destination, uint8_t source);
    bool subtractRegisters(uint8_t destination, uint8_t source);
    bool andRegisters(uint8_t destination, uint8_t source);
    bool orRegisters(uint8_t destination, uint8_t source);
    bool xorRegisters(uint8_t destination, uint8_t source);
    bool notRegisters(uint8_t destination);
    bool shiftLeftRegisters(uint8_t destination);
    bool shiftRightRegisters(uint8_t destination);

    void setMemory(uint8_t address, uint8_t value);
    [[nodiscard]] uint8_t getMemory(uint8_t address) const;

    [[nodiscard]] bool executeNextInstruction();
    void run();

    void printState() const;

    bool load(uint8_t destination, uint8_t source);
    bool store(uint8_t destination, uint8_t source);

};