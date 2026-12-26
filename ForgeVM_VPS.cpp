#include <cstdint>
struct CPU {
	uint8_t r[8] = {};
	uint8_t memory[65536] = {};
	uint16_t pc = 0;
	uint16_t sp = 0xFFFF;
	bool running = false;
	bool zero_flag = false;
	bool carry_flag = false;
	bool sign_flag = false;
	bool overflow_flag = false;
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
	CPU cpu;
	cpu.start();
}
void CPU::start() {
	setFlags(0);
	setFlags(0, 0, 0, 0);
}