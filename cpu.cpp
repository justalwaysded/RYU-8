#include "cpu.hpp"
#include "alu.hpp"
#include "instruction.hpp"
#include <iostream>
#include <iomanip>

void CPU::reset() {
    registers.fill(0);
    memory.fill(0);

    pc = 0;
    CF = false;
    ZF = false;

    running = true;
}

void CPU::advancePC() {
    if (pc == 255) {
        running = false;
    } else {
        pc += 1;
    }
}

void CPU::setRegister(uint8_t index, uint8_t value) {
    if (index >= registers.size()) {
        return;
    }

    registers[index] = value;
}

uint8_t CPU::getRegister(uint8_t index) const {
    if (index >= registers.size()) {
        return 0;
    }

    return registers[index];
}

bool CPU::addRegisters(uint8_t destination, uint8_t source) {
    if (destination >= registers.size() || source >= registers.size()){
        return false;
    }

    const auto result = ALU::add(registers[destination], registers[source]);

    registers[destination] = result.value;
    CF = result.carry;
    ZF = result.zero;

    return true;
}

bool CPU::subtractRegisters(uint8_t destination, uint8_t source) {
    if (destination >= registers.size() || source >= registers.size()){
        return false;
    }

    const auto result = ALU::subtract(registers[destination], registers[source]);

    registers[destination] = result.value;
    CF = result.carry;
    ZF = result.zero;

    return true;
}

bool CPU::andRegisters(uint8_t destination, uint8_t source) {
    if (destination >= registers.size() || source >= registers.size()){
        return false;
    }

    const auto result = ALU::bitAnd(registers[destination], registers[source]);

    registers[destination] = result.value;
    CF = result.carry;
    ZF = result.zero;

    return true;
}

bool CPU::orRegisters(uint8_t destination, uint8_t source) {
    if (destination >= registers.size() || source >= registers.size()){
        return false;
    }

    const auto result = ALU::bitOr(registers[destination], registers[source]);

    registers[destination] = result.value;
    CF = result.carry;
    ZF = result.zero;

    return true;
}

bool CPU::xorRegisters(uint8_t destination, uint8_t source) {
    if (destination >= registers.size() || source >= registers.size()){
        return false;
    }

    const auto result = ALU::bitXor(registers[destination], registers[source]);

    registers[destination] = result.value;
    CF = result.carry;
    ZF = result.zero;

    return true;
}

bool CPU::notRegisters(uint8_t destination) {
    if (destination >= registers.size()){
        return false;
    }

    const auto result = ALU::bitNot(registers[destination]);

    registers[destination] = result.value;
    CF = result.carry;
    ZF = result.zero;

    return true;
}

bool CPU::shiftLeftRegisters(uint8_t destination) {
    if (destination >= registers.size()){
        return false;
    }

    const auto result = ALU::shiftLeft(registers[destination]);
    registers[destination] = result.value;
    CF = result.carry;
    ZF = result.zero;

    return true;
}

bool CPU::shiftRightRegisters(uint8_t destination) {
    if (destination >= registers.size()){
        return false;
    }

    const auto result = ALU::shiftRight(registers[destination]);
    registers[destination] = result.value;
    CF = result.carry;
    ZF = result.zero;

    return true;
}

void CPU::setMemory(uint8_t address, uint8_t value) {
    memory[address] = value;
}

uint8_t CPU::getMemory(uint8_t address) const {
    return memory[address];
}

bool CPU::halt() {
    if (!running) {
        return false;
    }

    running = false;
    return true;
}

bool CPU::load(uint8_t destination, uint8_t source) {
    if (destination >= registers.size()){
        return false;
    }

    uint8_t value = getMemory(source);
    setRegister(destination, value);

    return true;
}

bool CPU::store(uint8_t destination, uint8_t source) {
    if (source >= registers.size()){
        return false;
    }

    uint8_t value = getRegister(source);
    setMemory(destination, value);

    return true;
}

bool CPU::executeNextInstruction() {
    if (pc >= 253) {
        running = false;
        return false;
    }

    uint8_t code = getMemory(pc);
    uint8_t destination = getMemory(pc + 1);
    uint8_t source = getMemory(pc + 2);

    // structure: [Instruction, Destination (1st register), Source (2nd register)]
    // example: [ADD, 0, 1]
    switch (code) {
        case static_cast<uint8_t>(Opcode::ADD):
            if (!addRegisters(destination, source)) {
                return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::SUB):
            if (!subtractRegisters(destination, source)) {
                return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::AND):
            if (!andRegisters(destination, source)) {
                return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::OR):
            if (!orRegisters(destination, source)) {
                return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::XOR):
            if (!xorRegisters(destination, source)) {
                return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::NOT):
            if (!notRegisters(destination)) {
            return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::SHIFT_LEFT):
            if (!shiftLeftRegisters(destination)) {
                return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::SHIFT_RIGHT):
            if (!shiftRightRegisters(destination)) {
                return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::HALT):
            if (!halt()) {
                return false;
            }
            pc +=3;
            return true;

        case static_cast<uint8_t>(Opcode::LOAD):
            if (!load(destination, source)) {
                return false;
            }
            pc += 3;
            return true;

        case static_cast<uint8_t>(Opcode::STORE):
            if (!store(destination, source)) {
                return false;
            }
            pc += 3;
            return true;

        default:
            return false;
    }
}

void CPU::run() {
    while (running) {
        const bool executed = executeNextInstruction();
        if (!executed) {
            running = false;
            break;
        }
        printState();
    }
}

void CPU::printState() const {
    std::cout << "=== CPU ===" << '\n';
    std::cout << "PC: " << static_cast<int>(pc) << "  Running: " << std::boolalpha << running << '\n';
    std::cout << "Registers: ";
    for (int i = 0; i < 4; i++) {
        std::cout << "R" << i << "=" << static_cast<int>(registers[i]) << ' ';
    }
    std::cout << '\n' << "Flags: CF=" << CF << "  ZF=" << ZF << '\n';
    std::cout << '\n' << "Memory (0-15): ";
    for (int i = 0; i < 16; i++) {
        std::cout << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(memory[i]) << std::dec << ' ';
    }

    std::cout << '\n';
    for (int i = 0; i < 30; i++) {
        std::cout << "=";
    }
    std::cout << '\n' << '\n';
}

