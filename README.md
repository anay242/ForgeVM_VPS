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

## Instruction Set (Opcodes)

| Opcode | Mnemonic | Size | Description | Flags Affected |
| :--- | :--- | :--- | :--- | :--- |
| `0x00` | `NOP` | 1 byte | No operation | None |
| `0x10` | `LDA #imm` | 2 bytes | Load immediate 8-bit value into `A` | `Z`, `S` |
| `0x11` | `LDX #imm` | 2 bytes | Load immediate 8-bit value into `X` | `Z`, `S` |
| `0x12` | `LDY #imm` | 2 bytes | Load immediate 8-bit value into `Y` | `Z`, `S` |
| `0x13` | `STA addr` | 3 bytes | Store `A` into 16-bit memory address | None |
| `0x14` | `STX addr` | 3 bytes | Store `X` into 16-bit memory address | None |
| `0x15` | `STY addr` | 3 bytes | Store `Y` into 16-bit memory address | None |
| `0x16` | `LDA addr` | 3 bytes | Load `A` from 16-bit memory address | `Z`, `S` |
| `0x17` | `LDX addr` | 3 bytes | Load `X` from 16-bit memory address | `Z`, `S` |
| `0x18` | `LDY addr` | 3 bytes | Load `Y` from 16-bit memory address | `Z`, `S` |
| `0x19` | `TXA` | 1 byte | Transfer `X` to `A` | `Z`, `S` |
| `0x1A` | `TYA` | 1 byte | Transfer `Y` to `A` | `Z`, `S` |
| `0x1B` | `TAX` | 1 byte | Transfer `A` to `X` | `Z`, `S` |
| `0x1C` | `TYX` | 1 byte | Transfer `Y` to `X` | `Z`, `S` |
| `0x1D` | `TAY` | 1 byte | Transfer `A` to `Y` | `Z`, `S` |
| `0x1E` | `TXY` | 1 byte | Transfer `X` to `Y` | `Z`, `S` |
| `0xFF` | `HLT` | 1 byte | Halt CPU execution | None |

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
