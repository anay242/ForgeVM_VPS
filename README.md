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
| `0x20` | `PHA` | 1 byte | Push `A` onto stack | None |
| `0x21` | `PHX` | 1 byte | Push `X` onto stack | None |
| `0x22` | `PHY` | 1 byte | Push `Y` onto stack | None |
| `0x23` | `PHP` | 1 byte | Push status `flags` onto stack | None |
| `0x24` | `PLA` | 1 byte | Pull `A` from stack | `Z`, `S` |
| `0x25` | `PLX` | 1 byte | Pull `X` from stack | `Z`, `S` |
| `0x26` | `PLY` | 1 byte | Pull `Y` from stack | `Z`, `S` |
| `0x27` | `PLP` | 1 byte | Pull status `flags` from stack | `Z`, `C`, `S`, `V` |
| `0x30` | `ADC #imm` | 2 bytes | Add immediate 8-bit value to `A` with carry | `Z`, `C`, `S`, `V` |
| `0x31` | `ADC addr` | 3 bytes | Add value at 16-bit address to `A` with carry | `Z`, `C`, `S`, `V` |
| `0x32` | `SBC #imm` | 2 bytes | Subtract immediate 8-bit value from `A` with borrow | `Z`, `C`, `S`, `V` |
| `0x33` | `SBC addr` | 3 bytes | Subtract value at 16-bit address from `A` with borrow | `Z`, `C`, `S`, `V` |
| `0x34` | `INA` | 1 byte | Increment `A` | `Z`, `S` |
| `0x35` | `INX` | 1 byte | Increment `X` | `Z`, `S` |
| `0x36` | `INY` | 1 byte | Increment `Y` | `Z`, `S` |
| `0x37` | `DEA` | 1 byte | Decrement `A` | `Z`, `S` |
| `0x38` | `DEX` | 1 byte | Decrement `X` | `Z`, `S` |
| `0x39` | `DEY` | 1 byte | Decrement `Y` | `Z`, `S` |
| `0x3A` | `INC addr` | 3 bytes | Increment value at 16-bit memory address | `Z`, `S` |
| `0x3B` | `DEC addr` | 3 bytes | Decrement value at 16-bit memory address | `Z`, `S` |
| `0x40` | `AND #imm` | 2 bytes | Bitwise AND `A` with immediate 8-bit value | `Z`, `S` |
| `0x41` | `AND addr` | 3 bytes | Bitwise AND `A` with value at 16-bit address | `Z`, `S` |
| `0x42` | `ORA #imm` | 2 bytes | Bitwise OR `A` with immediate 8-bit value | `Z`, `S` |
| `0x43` | `ORA addr` | 3 bytes | Bitwise OR `A` with value at 16-bit address | `Z`, `S` |
| `0x44` | `EOR #imm` | 2 bytes | Bitwise XOR `A` with immediate 8-bit value | `Z`, `S` |
| `0x45` | `EOR addr` | 3 bytes | Bitwise XOR `A` with value at 16-bit address | `Z`, `S` |
| `0x46` | `ANDX #imm` | 2 bytes | Bitwise AND `X` with immediate 8-bit value | `Z`, `S` |
| `0x47` | `ANDX addr` | 3 bytes | Bitwise AND `X` with value at 16-bit address | `Z`, `S` |
| `0x48` | `ORX #imm` | 2 bytes | Bitwise OR `X` with immediate 8-bit value | `Z`, `S` |
| `0x49` | `ORX addr` | 3 bytes | Bitwise OR `X` with value at 16-bit address | `Z`, `S` |
| `0x4A` | `EORX #imm` | 2 bytes | Bitwise XOR `X` with immediate 8-bit value | `Z`, `S` |
| `0x4B` | `EORX addr` | 3 bytes | Bitwise XOR `X` with value at 16-bit address | `Z`, `S` |
| `0x4C` | `ANDY #imm` | 2 bytes | Bitwise AND `Y` with immediate 8-bit value | `Z`, `S` |
| `0x4D` | `ANDY addr` | 3 bytes | Bitwise AND `Y` with value at 16-bit address | `Z`, `S` |
| `0x4E` | `ORY #imm` | 2 bytes | Bitwise OR `Y` with immediate 8-bit value | `Z`, `S` |
| `0x4F` | `ORY addr` | 3 bytes | Bitwise OR `Y` with value at 16-bit address | `Z`, `S` |
| `0x50` | `EORY #imm` | 2 bytes | Bitwise XOR `Y` with immediate 8-bit value | `Z`, `S` |
| `0x51` | `EORY addr` | 3 bytes | Bitwise XOR `Y` with value at 16-bit address | `Z`, `S` |
| `0x52` | `ASL A` | 1 byte | Arithmetic shift left `A` | `Z`, `C`, `S` |
| `0x53` | `LSR A` | 1 byte | Logical shift right `A` | `Z`, `C`, `S` |
| `0x54` | `ROL A` | 1 byte | Rotate left `A` | `Z`, `C`, `S` |
| `0x55` | `ROR A` | 1 byte | Rotate right `A` | `Z`, `C`, `S` |
| `0x56` | `ASL X` | 1 byte | Arithmetic shift left `X` | `Z`, `C`, `S` |
| `0x57` | `LSR X` | 1 byte | Logical shift right `X` | `Z`, `C`, `S` |
| `0x58` | `ROL X` | 1 byte | Rotate left `X` | `Z`, `C`, `S` |
| `0x59` | `ROR X` | 1 byte | Rotate right `X` | `Z`, `C`, `S` |
| `0x5A` | `ASL Y` | 1 byte | Arithmetic shift left `Y` | `Z`, `C`, `S` |
| `0x5B` | `LSR Y` | 1 byte | Logical shift right `Y` | `Z`, `C`, `S` |
| `0x5C` | `ROL Y` | 1 byte | Rotate left `Y` | `Z`, `C`, `S` |
| `0x5D` | `ROR Y` | 1 byte | Rotate right `Y` | `Z`, `C`, `S` |
| `0x60` | `CMP #imm` | 2 bytes | Compare `A` with immediate 8-bit value | `Z`, `C`, `S` |
| `0x61` | `CMP addr` | 3 bytes | Compare `A` with value at 16-bit address | `Z`, `C`, `S` |
| `0x62` | `CPX #imm` | 2 bytes | Compare `X` with immediate 8-bit value | `Z`, `C`, `S` |
| `0x63` | `CPX addr` | 3 bytes | Compare `X` with value at 16-bit address | `Z`, `C`, `S` |
| `0x64` | `CPY #imm` | 2 bytes | Compare `Y` with immediate 8-bit value | `Z`, `C`, `S` |
| `0x65` | `CPY addr` | 3 bytes | Compare `Y` with value at 16-bit address | `Z`, `C`, `S` |
| `0x66` | `JMP addr` | 3 bytes | Jump to 16-bit address | None |
| `0x67` | `JSR addr` | 3 bytes | Jump to subroutine at 16-bit address | None |
| `0x68` | `RTS` | 1 byte | Return from subroutine | None |
| `0x69` | `BEQ rel` | 2 bytes | Branch if Equal (`Z == true`) | None |
| `0x6A` | `BNE rel` | 2 bytes | Branch if Not Equal (`Z == false`) | None |
| `0x6B` | `BCS rel` | 2 bytes | Branch if Carry Set (`C == true`) | None |
| `0x6C` | `BCC rel` | 2 bytes | Branch if Carry Clear (`C == false`) | None |
| `0x6D` | `BMI rel` | 2 bytes | Branch if Minus (`S == true`) | None |
| `0x6E` | `BPL rel` | 2 bytes | Branch if Plus (`S == false`) | None |
| `0x6F` | `BVS rel` | 2 bytes | Branch if Overflow Set (`V == true`) | None |
| `0x70` | `BVC rel` | 2 bytes | Branch if Overflow Clear (`V == false`) | None |
| `0x71` | `CLC` | 1 byte | Clear `C` flag to `0`| `C` |
| `0x72` | `SEC` | 1 byte | Set `C` flag  to `1` | `C` |
| `0x73` | `CLV` | 1 byte | Clear `V` flag to `0`| `V` |
| `0x74` | `SYS` | 1 byte | Invoke VM syscall selected by `A` (arguments/returns in `X`, `Y`) | None |  
| `0xFF` | `HLT` | 1 byte | Halt CPU execution | None |

### `0x74` (`SYS`) Syscall Table

| `A` | Name | Inputs | Outputs / Effect |
| :--- | :--- | :--- | :--- |
| `1` | Print Char | `X` (ASCII char) | Prints `X` as a character |
| `2` | Print 8-bit Int | `X` (`0`–`255`) | Prints `X` as a decimal integer |
| `3` | Read Char | None | Reads a character into `X` |
| `4` | Print 2-Byte String | `Y:X` (address) | Prints 2-byte little-endian string at `Y:X` |
| `5` | Print String | `Y:X` (address) | Prints null-terminated string at `Y:X` |
| `6` | Read Line | `Y:X` (buffer address) | Reads line into RAM at `Y:X` (`0x00`-terminated) |
| `7` | Print Newline | None | Prints `'\n'` and flushes output |
| `8` | Read 16-bit Int | None | Reads decimal `int16_t` into `Y:X` (little-endian) |
| `9` | Sleep / Delay | `Y:X` (milliseconds) | Pauses execution for `((Y << 8) \| X)` ms |
| `10` | Random Byte | None | Stores random `0`–`255` byte in `X` |
| `11` | Get Uptime | `X` (`0` = wall ms, `1` = cycle ms) | Stores 16-bit elapsed ms in `Y:X` |
| `12` | Exit | `X` (exit code) | Sets `exit_code = X` and halts CPU |
| `13` | Load Binary | `Y:X` (filename address) | Loads file from `vm_fs` to `0x2000`; `X = 0` OK, `1` err |
| `14` | Save RAM Slice | `Y:X` (6-byte param block) | Saves RAM slice to `vm_fs`; `X = 0` OK, `1` err |
| `15` | List Directory (`ls`) | None | Prints files in `vm_fs`; `X = 0` OK, `1` err |
| `16` | Clear Screen (`cls`) | None | Sends ANSI `\033[2J\033[H` |
| `17` | Set Cursor (`gotoxy`) | `X` (col), `Y` (row) | Moves cursor via ANSI `\033[<Y+1>;<X+1>H` |
| `18` | Print 16-bit Int | `Y:X` (`0`–`65535`) | Prints `((Y << 8) \| X)` as unsigned decimal |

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
