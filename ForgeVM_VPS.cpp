#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
using namespace std;	
struct CPU {
	uint8_t r[3] = {};
	uint8_t& A = r[0];
	uint8_t& X = r[1];
	uint8_t& Y = r[2];
	uint8_t memory[65536] = {};
	uint16_t pc = 0;
	uint16_t sp = 0x0;
	bool running = false;
	bool zero_flag = false;
	bool carry_flag = false;
	bool sign_flag = false;
	bool overflow_flag = false;
	bool& Z = zero_flag;
	bool& C = carry_flag;
	bool& S = sign_flag;
	bool& V = overflow_flag;
	uint8_t flags = static_cast<uint8_t>(zero_flag) | (static_cast<uint8_t>(carry_flag) << 1) | (static_cast<uint8_t>(sign_flag) << 2) | (static_cast<uint8_t>(overflow_flag) << 3);
	void setFlags(uint8_t value);
	void setFlags(bool zero, bool carry, bool sign, bool overflow);
	uint8_t read8(uint16_t addr);
	uint16_t read16(uint16_t addr);
	void write8(uint16_t addr, uint8_t value);
	void write16(uint16_t addr, uint16_t value);
	void push8(uint8_t value);
	uint8_t pop8();
	void start();
	void write(uint8_t reg, uint8_t value);
	uint8_t read(uint8_t reg);
	void step();
	void halt();
	void run();
	void loadProgram(vector<uint16_t,allocator<uint16_t>> program, uint16_t addr = 0x0000);
};
void CPU::setFlags(uint8_t value) {
	zero_flag = value & 0x01;
	carry_flag = (value >> 1) & 0x01;
	sign_flag = (value >> 2) & 0x01;
	overflow_flag = (value >> 3) & 0x01;
	flags = value & 0x0F;
}
void CPU::setFlags(bool zero, bool carry, bool sign, bool overflow) {
	zero_flag = zero;
	carry_flag = carry;
	sign_flag = sign;
	overflow_flag = overflow;
	flags = static_cast<uint8_t>(zero_flag) | (static_cast<uint8_t>(carry_flag) << 1) | (static_cast<uint8_t>(sign_flag) << 2) | (static_cast<uint8_t>(overflow_flag) << 3);
}
void CPU::start() {
	setFlags(0);
	sp = 0xFFFF;
	running = true;
	pc = 0x0000;
	A = 0x00;
	X = 0x00;
	Y = 0x00;
	cout << "CPU started." << std::endl;
}
uint8_t CPU::read8(uint16_t addr) {
	return memory[addr];
}
uint16_t CPU::read16(uint16_t addr) {
	return static_cast<uint16_t>(memory[addr]) | (static_cast<uint16_t>(static_cast<uint16_t>(memory[static_cast<uint16_t>(addr + 1)])) << 8);
}
void CPU::write8(uint16_t addr, uint8_t value) {
	memory[addr] = value;
}
void CPU::write16(uint16_t addr, uint16_t value) {
	memory[addr] = value & 0xFF;
	memory[static_cast<uint16_t>(addr + 1)] = (value >> 8) & 0xFF;
}
void CPU::push8(uint8_t value) {
	write8(sp, value);
	sp--;
}
uint8_t CPU::pop8() {
	sp++;
	return read8(sp);
}
void CPU::write(uint8_t reg, uint8_t value) {
	if (reg < 3) {
		r[reg] = value;
	}
}
uint8_t CPU::read(uint8_t reg) {
	if (reg < 3) {
		return r[reg];
	}
	return 0x0;
}
void CPU::run() {
	while (running) {
		step();
	}
}
void CPU::halt() {
	running = false;
}
void CPU::step() {
	uint8_t opcode = read8(pc);
	pc++;
	switch (opcode) {
		case 0x00:			
			break;
		case 0x10:			
			A = read8(pc);
			pc++;
			Z = (A == 0);
			S = ((A & 0x80) != 0);	
			setFlags(Z, C, S, V);
			break;
		case 0x11:			
			X = read8(pc);
			pc++;
			Z = (X == 0);
			S = ((X & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		case 0x12:			
			Y = read8(pc);
			pc++;
			Z = (Y == 0);
			S = ((Y & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		case 0x13:
		{
			uint16_t addr = read16(pc);
			pc += 2;
			write8(addr, read(0));
			break;
		}
		case 0x14:
		{
			uint16_t addr = read16(pc);
			pc += 2;
			write8(addr, read(1));
			break;
		}
		case 0x15:
		{
			uint16_t addr = read16(pc);
			pc += 2;
			write8(addr, read(2));
			break;
		}
		case 0x16:
		{
			uint16_t addr = read16(pc);
			pc += 2;
			A = read8(addr);
			Z = (Y == 0);
			S = ((Y & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		}
		case 0x17:
		{
			uint16_t addr = read16(pc);
			pc += 2;
			X = read8(addr);
			Z = (Y == 0);
			S = ((Y & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		}
		case 0x18:
		{
			uint16_t addr = read16(pc);
			pc += 2;
			Y = read8(addr);
			Z = (Y == 0);
			S = ((Y & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		}
		case 0x19:
			A = X;
			Z = (X == 0);
			S = ((X & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		case 0x1A:
			A = Y;
			Z = (Y == 0);
			S = ((Y & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		case 0x1B:
			X = A;
			Z = (A == 0);
			S = ((A & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		case 0x1C:
			X = Y;
			Z = (Y == 0);
			S = ((Y & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		case 0x1D:
			Y = A;
			Z = (A == 0);
			S = ((A & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		case 0x1E:
			Y = X;
			Z = (X == 0);
			S = ((X & 0x80) != 0);
			setFlags(Z, C, S, V);
			break;
		case 0xFF:			
			halt();
			break;
		default:
			cout << "Unknown opcode" << endl;
			halt();
			break;
	}
}
int main()
{
	cout << "Welcome to ForgeVM!" << endl;
	CPU cpu;
	while (1) {
		cpu.start();
		cpu.run();
		if (cpu.running == false)
		{
			while (1) {
				cout << "CPU halted." << endl;
				cout << "Type exit to exit the program." << endl;
				cout << "Type reset to reset the CPU." << endl;
				string input;
				getline(cin, input);
				if (input == "exit")
				{
					return 0;
				}
				else if (input == "reset")
				{
					cpu.start();
					break;
				}
				else {
					continue;
				}
			}
		}
	}
}