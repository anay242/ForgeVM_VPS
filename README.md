# ForgeVM_VPS

A lightweight C++20 8-bit Virtual Machine (VM) and Virtual Private Server (VPS) emulator featuring a 16-bit address space, custom instruction execution, and stack management.

## Architecture Overview

| Component | Specification |
| :--- | :--- |
| **Data Width** | 8-bit (`uint8_t`) |
| **Address Space** | 64 KB (`0x0000` – `0xFFFF`) |
| **Instruction Width** | Variable-length (1, 2, or 3 bytes; Little-Endian addresses) |
| **General Registers** | 3 × 8-bit (`A`, `X`, `Y`) |
| **Program Counter (`pc`)** | 16-bit (`uint16_t`), initializes at `0x0000` |
| **Stack Pointer (`sp`)** | 16-bit (`uint16_t`), initializes at `0xFFFF` (grows downward) |
| **Status Flags** | Zero (`Z`), Carry (`C`), Sign (`S`), Overflow (`V`) |

## Memory Map

```text
0x0000 ┌──────────────────────────┐
       │   Program Instructions   │ (Grows upward: 1–3 bytes per instruction)
       │            ▼             │
       │                          │
       │      Available RAM       │
       │                          │
       │            ▲             │
       │        Call Stack        │ (Grows downward from 0xFFFF)
0xFFFF └──────────────────────────┘
## Core API (`struct CPU`)
```
* **Memory Access:**
  * `read8(addr)` / `write8(addr, value)` — Read or write a single byte.
  * `read16(addr)` / `write16(addr, value)` — Read or write a 16-bit Little-Endian word.
* **Register Access:**
  * `read(reg)` / `write(reg, value)` — Read or write a general-purpose register by index (`0` = `A`, `1` = `X`, `2` = `Y`).
* **Stack Operations:**
  * `push8(value)` — Writes `value` to `memory[sp]` and decrements `sp`.
  * `pop8()` — Increments `sp` and returns `memory[sp]`.
* **Execution & Flags:**
  * `setFlags(value)` / `setFlags(zero, carry, sign, overflow)` — Updates CPU condition flags (`Z`, `C`, `S`, `V`).
  * `start()` — Resets registers, sets `pc = 0x0000`, `sp = 0xFFFF`, and starts execution.

## Building & Running

### Prerequisites
* C++20 compatible compiler (`g++`, `clang++`, or MSVC)
* CMake 3.16+ (optional, for project builds)

### Compile with `g++`
```bash
g++ -std=c++20 -O2 -Wall -Wextra "ForgeVM_VPS.cpp" -o forgevm_vps
./forgevm_vps
```
### Compile with CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
```
## Quick Usage Example

```cpp
int main() {
    CPU cpu;

    // Load variable-length instructions starting at 0x0000
    cpu.write8(0x0000, 0x10);    // LDA immediate (opcode)
    cpu.write8(0x0001, 0x05);    // Value 0x05 (1-byte operand)
    cpu.write8(0x0002, 0x13);    // STA absolute (opcode)
    cpu.write16(0x0003, 0x0200); // Address 0x0200 (2-byte Little-Endian operand)
    cpu.write8(0x0005, 0xFF);    // Halt

    cpu.start();
    cpu.run();
    return 0;
}
```
## License

Apache 2.0 License
