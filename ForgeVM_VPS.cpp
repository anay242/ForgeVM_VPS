#include <cstdint>
#include <iostream>
#include <string>
//CPU Struct
struct CPU {
	//Registers
	uint8_t r[3] = {};
	//Aliases
	uint8_t& A = r[0];
	uint8_t& X = r[1];
	uint8_t& Y = r[2];
	//Memory
	uint8_t memory[65536] = {};
	uint16_t pc = 0;
	uint16_t sp = 0x0;
	//Statuses
	bool running = false;
	bool zero_flag = false;
	bool carry_flag = false;
	bool sign_flag = false;
	bool overflow_flag = false;
	//Aliases
	bool& Z = zero_flag;
	bool& C = carry_flag;
	bool& S = sign_flag;
	bool& V = overflow_flag;
	//Flags
	uint8_t flags = static_cast<uint8_t>(zero_flag) | (static_cast<uint8_t>(carry_flag) << 1) | (static_cast<uint8_t>(sign_flag) << 2) | (static_cast<uint8_t>(overflow_flag) << 3);
	/*Functions
		Set Flags
	*/
	void setFlags(uint8_t value);
	void setFlags(bool zero, bool carry, bool sign, bool overflow);
	//Read
	uint8_t read8(uint16_t addr);
	uint16_t read16(uint16_t addr);
	//Write
	void write8(uint16_t addr, uint8_t value);
	void write16(uint16_t addr, uint16_t value);
	//Pop and Push
	void push8(uint8_t value);
	uint8_t pop8();
	// Start
	void start();
	//Write (registers)
	void write(uint8_t reg, uint8_t value);
	//Read (registers)
	uint8_t read(uint8_t reg);
};
using namespace std;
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
}
uint8_t CPU::read8(uint16_t addr) {
	return memory[addr];
}
uint16_t CPU::read16(uint16_t addr) {
	return static_cast<uint16_t>(memory[addr]) | (static_cast<uint16_t>(static_cast<uint16_t>(memory[addr + 1])) << 8);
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
int main()
{
	CPU cpu;
	cpu.start();
	/*Test
	string instruction;
	cout << "Give value to store in memory" << std::endl;
	getline(std::cin,instruction);
	cpu.write8(0x0000, static_cast<uint8_t>(stoi(instruction,nullptr,0)));
	uint8_t value = cpu.read8(0x0000);
	cout << "Value at 0x0000: " << hex << static_cast<int>(value) << std::endl;
	cpu.push8(0x10);
	cpu.push8(0x20);
	uint8_t popped_value = cpu.pop8();
	cout << "Popped value: " << hex << static_cast<int>(popped_value) << std::endl;
	*/
}