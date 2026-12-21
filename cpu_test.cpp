#include "cpu.hpp"
#include "instruction.hpp"
#include <cassert>

int main() {
    CPU cpu;

    // add/get check
    cpu.setRegister(0, 200);
    cpu.setRegister(1, 100);

    assert(cpu.addRegisters(0, 1));
    assert(cpu.getRegister(0) == 44);
    assert(cpu.CF);
    assert(!cpu.ZF);
    cpu.reset();

    // flag check
    cpu.setRegister(1, 100);
    cpu.setRegister(2, 156);

    assert(cpu.addRegisters(1, 2));
    assert(cpu.ZF);
    assert(cpu.CF);
    assert(!cpu.addRegisters(1, 5));
    assert(!cpu.addRegisters(5, 1));
    cpu.reset();

    // subtract check
    cpu.setRegister(0, 5);
    cpu.setRegister(1, 3);

    assert(cpu.subtractRegisters(1, 0));
    assert(cpu.getRegister(1) == 254);
    assert(cpu.CF);
    assert(!cpu.ZF);
    cpu.reset();

    // and check
    cpu.setRegister(0, 0b0100);
    cpu.setRegister(1, 0b1010);

    assert(cpu.andRegisters(0, 1));
    assert(cpu.getRegister(0) == 0);
    assert(!cpu.CF);
    assert(cpu.ZF);
    assert(!cpu.andRegisters(0, 5));
    assert(!cpu.andRegisters(5, 0));
    cpu.reset();

    // or check
    cpu.setRegister(0, 0b1100);
    cpu.setRegister(1, 0b1010);

    assert(cpu.orRegisters(0, 1));
    assert(cpu.getRegister(0) == 0b1110);
    assert(!cpu.CF);
    assert(!cpu.ZF);
    cpu.reset();

    // xor check
    cpu.setRegister(0, 0b1100);
    cpu.setRegister(1, 0b1010);

    assert(cpu.xorRegisters(0, 1));
    assert(cpu.getRegister(0) == 0b0110);
    assert(!cpu.CF);
    assert(!cpu.ZF);
    cpu.reset();

    // not check
    cpu.setRegister(0, 0b00000100);

    assert(cpu.notRegisters(0));
    assert(cpu.getRegister(0) == 0b11111011);
    assert(!cpu.CF);
    assert(!cpu.ZF);
    cpu.reset();

    // shift left check
    cpu.setRegister(0, 0b10010001);

    assert(cpu.shiftLeftRegisters(0));
    assert(cpu.getRegister(0) == 0b00100010);
    assert(cpu.CF);
    assert(!cpu.ZF);
    cpu.reset();

    // shift right check
    cpu.setRegister(0, 0b10010011);

    assert(cpu.shiftRightRegisters(0));
    assert(cpu.getRegister(0) == 0b01001001);
    assert(cpu.CF);
    assert(!cpu.ZF);
    cpu.reset();

    cpu.setMemory(0, 5);
    cpu.setMemory(255, 2);

    assert(cpu.getMemory(0) == 5);
    assert(cpu.getMemory(255) == 2);
    cpu.reset();

    // program counter running = true check
    cpu.pc = 254;
    cpu.advancePC();
    assert(cpu.pc == 255);
    cpu.reset();

    //program counter overflow check
    cpu.pc = 255;
    cpu.advancePC();
    assert(cpu.running == false);
    cpu.reset();

    // instruction write check: ADD R0, R1

    cpu.setMemory(0, static_cast<uint8_t>(Opcode::ADD));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 1);

    assert(cpu.getMemory(0) == static_cast<uint8_t>(Opcode::ADD));
    assert(cpu.getMemory(1) == 0);
    assert(cpu.getMemory(2) == 1);

    // next instruction ADD check
    cpu.setRegister(0, 200);
    cpu.setRegister(1, 100);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 44);
    assert(cpu.CF);
    assert(!cpu.ZF);
    assert(cpu.pc == 3);
    assert(!cpu.executeNextInstruction());

    cpu.pc = 0;
    cpu.setMemory(0, static_cast<uint8_t>(Opcode::ADD));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 5);
    assert(!cpu.executeNextInstruction());
    assert(cpu.pc == 0);

    // next instruction SUB check
    cpu.pc = 3;
    cpu.setMemory(3, static_cast<uint8_t>(Opcode::SUB));
    cpu.setMemory(4, 0);
    cpu.setMemory(5, 1);

    cpu.setRegister(0, 3);
    cpu.setRegister(1, 5);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 254);
    assert(cpu.CF);
    assert(!cpu.ZF);
    assert(cpu.pc == 6);
    assert(!cpu.executeNextInstruction());
    cpu.reset();

    cpu.pc = 3;
    cpu.setMemory(3, static_cast<uint8_t>(Opcode::SUB));
    cpu.setMemory(4, 0);
    cpu.setMemory(5, 1);

    cpu.setRegister(0, 5);
    cpu.setRegister(1, 5);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 0);
    assert(!cpu.CF);
    assert(cpu.ZF);
    assert(cpu.pc == 6);
    assert(!cpu.executeNextInstruction());
    cpu.reset();

    // next instruction SHIFT_LEFT check
    cpu.setMemory(0, static_cast<uint8_t>(Opcode::SHIFT_LEFT));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 0);

    cpu.setRegister(0, 0b10010001);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 0b00100010);
    assert(cpu.CF);
    assert(!cpu.ZF);
    assert(cpu.pc == 3);
    cpu.reset();

    // next instruction SHIFT_RIGHT check
    cpu.setMemory(0, static_cast<uint8_t>(Opcode::SHIFT_RIGHT));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 0);

    cpu.setRegister(0, 0b10010011);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 0b01001001);
    assert(cpu.CF);
    assert(!cpu.ZF);
    assert(cpu.pc == 3);
    cpu.reset();

    // next instruction AND check
    cpu.setMemory(0, static_cast<uint8_t>(Opcode::AND));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 1);

    cpu.setRegister(0, 0b1100);
    cpu.setRegister(1, 0b1010);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 0b1000);
    assert(!cpu.CF);
    assert(!cpu.ZF);
    assert(cpu.pc == 3);
    cpu.reset();

    // next instruction OR check
    cpu.setMemory(0, static_cast<uint8_t>(Opcode::OR));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 1);

    cpu.setRegister(0, 0b0101);
    cpu.setRegister(1, 0b1000);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 0b1101);
    assert(!cpu.ZF);
    assert(!cpu.CF);
    assert(cpu.pc == 3);
    cpu.reset();

    //next instruction XOR check
    cpu.setMemory(0, static_cast<uint8_t>(Opcode::XOR));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 1);

    cpu.setRegister(0, 0b1100);
    cpu.setRegister(1, 0b1010);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 0b0110);
    assert(!cpu.ZF);
    assert(!cpu.CF);
    assert(cpu.pc == 3);
    cpu.reset();

    //next instruction NOT check
    cpu.setMemory(0, static_cast<uint8_t>(Opcode::NOT));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 0);

    cpu.setRegister(0, 0b11110000);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 0b00001111);
    assert(!cpu.ZF);
    assert(!cpu.CF);
    assert(cpu.pc == 3);
    cpu.reset();

    // pc overflow check
    cpu.pc = 252;
    cpu.setMemory(cpu.pc, static_cast<uint8_t>(Opcode::ADD));
    cpu.setMemory(cpu.pc+1, 0);
    cpu.setMemory(cpu.pc+2, 1);

    cpu.setRegister(0, 2);
    cpu.setRegister(1, 2);

    assert(cpu.executeNextInstruction());
    assert(cpu.getRegister(0) == 4);
    assert(!cpu.ZF);
    assert(!cpu.CF);
    assert(cpu.pc == 255);

    assert(!cpu.executeNextInstruction());
    assert(!cpu.running);
    assert(cpu.pc == 255);
    cpu.reset();

    // halt check
    cpu.setMemory(cpu.pc, static_cast<uint8_t>(Opcode::HALT));
    cpu.setMemory(cpu.pc + 1, 0);
    cpu.setMemory(cpu.pc + 2, 0);
    assert(cpu.executeNextInstruction());
    assert(!cpu.running);
    assert(cpu.pc == 3);
    cpu.reset();

    // run check
    cpu.setMemory(0, static_cast<uint8_t>(Opcode::ADD));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 1);

    cpu.setMemory(3, static_cast<uint8_t>(Opcode::HALT));
    cpu.setMemory(4, 0);
    cpu.setMemory(5, 0);

    cpu.setRegister(0, 2);
    cpu.setRegister(1, 2);

    cpu.run();
    assert(cpu.getRegister(0) == 4);
    assert(!cpu.running);
    assert(cpu.pc == 6);

    cpu.printState();
    cpu.reset();

    // load & store check

    cpu.setMemory(0, static_cast<uint8_t>(Opcode::ADD));
    cpu.setMemory(1, 0);
    cpu.setMemory(2, 1);

    cpu.setMemory(3, static_cast<uint8_t>(Opcode::STORE));
    cpu.setMemory(4, 13);
    cpu.setMemory(5, 0);

    cpu.setMemory(6, static_cast<uint8_t>(Opcode::LOAD));
    cpu.setMemory(7, 2);
    cpu.setMemory(8, 13);

    cpu.setMemory(9, static_cast<uint8_t>(Opcode::HALT));
    cpu.setMemory(10, 0);
    cpu.setMemory(11, 0);

    cpu.setRegister(0, 2);
    cpu.setRegister(1, 2);

    cpu.run();
    assert(cpu.getRegister(0) == 4);
    assert(cpu.getMemory(13) == 4);
    assert(cpu.getRegister(2) == 4);
    assert(cpu.pc == 12);
    assert(!cpu.running);


}
