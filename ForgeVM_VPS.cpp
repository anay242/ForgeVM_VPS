#include <cstdint>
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
	void write8(uint16_t addr, uint8_t value);
	uint16_t read16(uint16_t addr);
	void write16(uint16_t addr, uint16_t value);
	void push8(uint8_t value);
	uint8_t pop8();
	void start();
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
int main()
{
	uint16_t instruction = 0x0000;
	CPU cpu;
	cpu.start();
}
void CPU::start() {
	setFlags(0);
	setFlags(0, 0, 0, 0);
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
	return static_cast<uint16_t>(memory[addr]) | (static_cast<uint16_t>(memory[addr + 1]) << 8);
}
void CPU::write8(uint16_t addr, uint8_t value) {
	memory[addr] = value;
}
void CPU::write16(uint16_t addr, uint16_t value) {
	memory[addr] = value & 0xFF;
	memory[addr + 1] = (value >> 8) & 0xFF;
}
void CPU::push8(uint8_t value) {
	write8(sp, value);
	sp--;
}
uint8_t CPU::pop8() {
	sp++;
	return read8(sp);
}