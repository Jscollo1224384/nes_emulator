#include "opcodes.h"

#include <stdio.h>

//All opcode functions return cycles;

// LDA immediate (0xA9) - Load accumulator with immediate value
int op_lda_immediate(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    cpu->A = operand;
    update_zero_negative_flags(cpu, cpu->A);
    return 2;
}

// LDA zero page (0xA5) - Load accumulator from zero page memory
int op_lda_zero_page(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->A = mem[address];
    update_zero_negative_flags(cpu, cpu->A);
    return 3;
}

// LDA absolute (0xAD) - Load accumulator from a full 16-bit memory address
int op_lda_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    cpu->A = mem[address];
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// LDA zero page x (0xB5) - Adds x register to base address
int op_lda_zero_page_x(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->A = mem[(uint8_t)(address + cpu->X)]; //cast as uint8_t to maintain 8 bits and keep zero page.
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// LDA absolute x (0xBD) - Adds x register to a full 16-bit memory address
int op_lda_absolute_x(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = (uint16_t)(address + cpu->X);
    cpu->A = mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// LDA absolute Y (0xB9) - Adds Y register to a full 16-bit memory address
int op_lda_absolute_y(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = (uint16_t)(address + cpu->Y);
    cpu->A = mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// LDA indirect X (0xA1) - Takes the next byte from a zero page address, adds the X register as an offset (wrapping within zero page) that holds a pointer to the value to load into the accumulator.
int op_lda_indirect_x(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t pointer = (uint8_t)(operand + cpu->X);
    uint8_t lo = mem[pointer];
    uint8_t hi = mem[(uint8_t)(pointer + 1)];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    cpu->A = mem[address];
    update_zero_negative_flags(cpu, cpu->A);
    return 6;
}

// LDA indirect Y (0xB1) - Takes a zero page address, reads a 16-bit pointer from it, adds the Y register as an offset to that pointer (accounting for page cross), and loads the value at the resulting address into the accumulator.
int op_lda_indirect_y(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t lo = mem[operand];
    uint8_t hi = mem[(uint8_t)(operand + 1)];
    uint16_t address = ((uint16_t)(hi << 8) | lo);
    uint16_t effective_address = (uint16_t)address + cpu->Y;
    cpu->A = mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 6 : 5;
}

// STA zero page (0x85) - Store accumulator to zero page memory
int op_sta_zero_page(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    mem[address] = cpu->A;
    return 3;
}

// STA zero page X (0x95)
int op_sta_zero_page_x(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    mem[(uint8_t)(address + cpu->X)] = cpu->A; //cast as uint8_t to maintain 8 bits and keep zero page.
    return 4;
}

// STA absolute (0x8D) - Store accumulator to a full 16-bit memory address
int op_sta_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    mem[address] = cpu->A;
    return 4;
}

// STA absolute X (0x9D) - Store accumulator to a full 16-bit address offset by X
int op_sta_absolute_x(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = (uint16_t)(address + cpu->X);
    mem[effective_address] = cpu->A;
    return 5;
}

// STA absolute Y (0x99) - Store accumulator to a full 16-bit address offset by Y
int op_sta_absolute_y(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = (uint16_t)(address + cpu->Y);
    mem[effective_address] = cpu->A;
    return 5;
}

//STA indirect X (0x81) -  Store accumulator to address pointed to by zero page pointer offset by X
int op_sta_indirect_x(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++]; //step 1
    uint8_t zp_index = (uint8_t)(operand + cpu->X); //step2
    uint8_t lo = mem[zp_index];
    uint8_t hi = mem[(uint8_t)(zp_index + 1)];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    mem[address] = cpu->A;
    return 6;
}

//STA indirect Y (0x(91) -  Store accumulator to address pointed to by zero page pointer offset by Y
int op_sta_indirect_y(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++]; //step 1
    uint8_t lo = mem[operand];
    uint8_t hi = mem[(uint8_t)(operand + 1)];
    uint16_t address = ((uint16_t)(hi << 8) | lo) + cpu->Y;
    mem[address] = cpu->A;
    return 6;
}

// LDX immediate (0xA2) - Load X register with immediate value
int op_ldx_immediate(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    cpu->X = operand;
    update_zero_negative_flags(cpu, cpu->X);
    return 2;
}

//LDX zero page (0xA6) - Load X register from zero page memory
int op_ldx_zero_page(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->X = mem[address];
    update_zero_negative_flags(cpu, cpu->X);
    return 3;
}

// LDX zero page Y (0xB6) - Adds Y register to base address
int op_ldx_zero_page_y(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->X = mem[(uint8_t)(address + cpu->Y)]; //cast as uint8_t to maintain 8 bits and keep zero page.
    update_zero_negative_flags(cpu, cpu->X);
    return 4;
}

// LDX absolute - (0xAE) - Load X register from a full 16-bit memory address
int op_ldx_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    cpu->X = mem[address];
    update_zero_negative_flags(cpu, cpu->X);
    return 4;
}

// LDX absolute Y (0xBE) - Adds Y register to a full 16-bit memory address in X
int op_ldx_absolute_y(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = (uint16_t)(address + cpu->Y);
    cpu->X = mem[effective_address];
    update_zero_negative_flags(cpu, cpu->X);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// LDY immediate (0xA0) - Load Y register with immediate value
int op_ldy_immediate(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    cpu->Y = operand;
    update_zero_negative_flags(cpu, cpu->Y);
    return 2;
}

// LDY zero page (0xA4) - Load Y register from zero page memory
int op_ldy_zero_page(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->Y = mem[address];
    update_zero_negative_flags(cpu, cpu->Y);
    return 3;
}

// LDY zero page X (0xB4) - Adds X register to base address
int op_ldy_zero_page_x(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->Y = mem[(uint8_t)(address + cpu->X)]; //cast as uint8_t to maintain 8 bits and keep zero page.
    update_zero_negative_flags(cpu, cpu->Y);
    return 4;
}

// LDY absolute (0xAC) - Load Y register from a full 16-bit memory address
int op_ldy_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    cpu->Y = mem[address];
    update_zero_negative_flags(cpu, cpu->Y);
    return 4;
}

// LDY absolute X (0xBC) - Adds X register to a full 16-bit memory address in Y
int op_ldy_absolute_x(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = (uint16_t)(address + cpu->X);
    cpu->Y = mem[effective_address];
    update_zero_negative_flags(cpu, cpu->Y);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// STX zero page (0x86) - Store X register to zero page memory
int op_stx_zero_page(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    mem[address] = cpu->X;
    return 3;
}

// STX zero page Y (0x96) - Y register stores X
int op_stx_zero_page_y(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    mem[(uint8_t)(address + cpu->Y)] = cpu->X; //cast as uint8_t to maintain 8 bits and keep zero page.
    return 4;
}

// STX absolute (0x8E) - Store X register to a full 16-bit memory address
int op_stx_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    mem[address] = cpu->X;
    return 4;
}

// STY zero page (0x84) - Store Y register to zero page memory
int op_sty_zero_page(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    mem[address] = cpu->Y;
    return 3;
}

// STY zero page X (0x94) - X register stores Y
int op_sty_zero_page_x(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    mem[(uint8_t)(address + cpu->X)] = cpu->Y; //cast as uint8_t to maintain 8 bits and keep zero page.
    return 4;
}

// STY absolute (0x8C) - Store Y register to a full 16-bit memory address
int op_sty_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    mem[address] = cpu->Y;
    return 4;
}

// TAX implied (0xAA) - Transfer accumulator to X
int op_tax_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->X = cpu->A;
    update_zero_negative_flags(cpu, cpu->X);
    return 2;
}

// TAY implied (0xA8) - Transfer accumulator to Y
int op_tay_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->Y = cpu->A;
    update_zero_negative_flags(cpu, cpu->Y);
    return 2;
}

// TXA implied (0x8A) - Transfer X to accumulator
int op_txa_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->A = cpu->X;
    update_zero_negative_flags(cpu, cpu->A);
    return 2;
}

// TYA implied (0x98) - Transfer Y to accumulator
int op_tya_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->A = cpu->Y;
    update_zero_negative_flags(cpu, cpu->A);
    return 2;
}

// TSX implied (0xBA) - Transfer Stack Pointer to X
int op_tsx_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->X = cpu->SP;
    update_zero_negative_flags(cpu, cpu->X);
    return 2;
}

// TXS implied (0x9A) - Transfer X to Stack Pointer
int op_txs_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->SP = cpu->X;
    return 2;
}

// PHA implied (0x48) - Push value in accumulator onto the stack
int op_pha_implied(CPU *cpu, uint8_t *mem)
{
    mem[0x0100 + cpu->SP] = cpu->A;
    cpu->SP --;
    return 3;
}

// PLA implied (0x68) - Pull value from the stack and store it into the accumulator
int op_pla_implied(CPU *cpu, uint8_t *mem)
{
    cpu->SP ++;
    cpu->A = mem[0x0100 + cpu->SP];
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// PHP implied (0x08) - Push processor status register onto the stack
int op_php_implied(CPU *cpu, uint8_t *mem)
{
    mem[0x0100 + cpu->SP] = cpu->P | FLAG_B | (1 << 5); // B and unused bit set when pushed
    cpu->SP--;
    return 3;
}

// PLP implied (0x28) - Pull processor status from the stack and restore it.
int op_plp_implied(CPU *cpu, uint8_t *mem)
{
    cpu->SP++;
    cpu->P = mem[0x0100 + cpu->SP];
    cpu->P &= ~FLAG_B;      // B flag cleared when pulled
    cpu->P |= (1 << 5);     // unused bit always 1
    return 4;
}
// INX implied (0xE8) -  Increments the X register by 1.
int op_inx_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->X++;
    update_zero_negative_flags(cpu, cpu->X);
    return 2;
}

// INY implied (0xC8) -  Increments the Y register by 1.
int op_iny_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->Y++;
    update_zero_negative_flags(cpu, cpu->Y);
    return 2;
}

// DEX implied (0xCA) -  Decrements the X register by 1.
int op_dex_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->X--;
    update_zero_negative_flags(cpu, cpu->X);
    return 2;
}

// DEY implied (0x88) -  Decrements the Y register by 1.
int op_dey_implied(CPU *cpu, uint8_t *mem)
{
    (void)mem;
    cpu->Y--;
    update_zero_negative_flags(cpu, cpu->Y);
    return 2;
}

// JMP absolute (0x4C) - Jump to a 16-bit address specified directly in the operand.
int op_jmp_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    cpu->PC = address;
    return 3;
}

// JMP indirect (0x6C) - Jump to the address stored at the 16-bit pointer specified in the operand.
int op_jmp_indirect(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t pointer_to_address = (uint16_t)(hi << 8) | lo;
    lo = mem[pointer_to_address];
    hi = mem[(pointer_to_address & 0xFF00) | (uint8_t)(pointer_to_address + 1)]; // This line mimics a known hardware bug in the 6502. NES games were written to work with the bug, hence the bug needing to be emulated.
    uint16_t target_address = (uint16_t)(hi << 8) | lo;
    cpu->PC = target_address;
    return 5;
}

// JSR absolute (0x20) - Jumps to a subroutine by pushing the return address onto the stack and setting the PC to the address of the subroutine.
int op_jsr_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t return_address = cpu->PC -1;
    mem[0x0100 + cpu->SP] = (return_address >> 8) & 0xFF;
    cpu->SP--;
    mem[0x0100 + cpu->SP] = return_address & 0xFF;
    cpu->SP--;
    uint16_t target_address = (uint16_t)(hi << 8) | lo;
    cpu->PC = target_address;
    return 6;
}

// RTS indirect (0x60) - Returns from a subroutine by pulling the return address from the stack and setting the PC to PC + 1.
int op_rts_implied(CPU *cpu, uint8_t *mem)
{
    cpu->SP++;
    uint8_t lo = mem[0x0100 + cpu->SP];
    cpu->SP++;
    uint8_t hi = mem[0x0100 + cpu->SP];
    uint16_t return_address = (uint16_t)(hi << 8) | lo;
    cpu->PC = return_address + 1;
    return 6;
}

// AND immediate (0x29) - Takes the next byte and does an AND operation on the value stored in the accumulator.
int op_and_immediate(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    cpu->A = cpu->A & operand;
    update_zero_negative_flags(cpu, cpu->A);
    return 2;
}

// AND zero-page (0x25) - Takes the next byte and does an AND operation on the value stored in the accumulator from a zero-page address.
int op_and_zeropage(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t value_to_and = mem[operand];
    cpu->A = cpu->A & value_to_and;
    update_zero_negative_flags(cpu, cpu->A);
    return 3;
}

// AND absolute (0x2D) - Takes the next byte and does an AND operation on the value stored in the accumulator from a 16-bit address.
int op_and_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8)| lo;
    uint8_t value_to_and = mem[address];
    cpu->A = cpu->A & value_to_and;
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// AND zero page, X (0x35) - Takes the next byte as a zero page address, adds the X register as an offset (wrapping within zero page), and ANDs the value at that address with the accumulator.
int op_and_zero_page_x(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->A = cpu->A & mem[(uint8_t)(address + cpu->X)]; //cast as uint8_t to maintain 8 bits and keep zero page.
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// AND absolute X (0x3D) - Takes the low byte and a high byte to make a 16-bit address, adds the X register as an offset (accounts for page cross), and ANDs the value at that address with the accumulator.
int op_and_absolute_x(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = (uint16_t)address + cpu->X;
    cpu->A = cpu->A & mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// AND absolute Y (0x39) - Takes the low byte and a high byte to make a 16-bit address, adds the Y register as an offset (accounts for page cross), and ANDs the value at that address with the accumulator.
int op_and_absolute_y(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = (uint16_t)address + cpu->Y;
    cpu->A = cpu->A & mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// AND indirect X (0x21) - Takes the next byte from a zero page address, adds the X register as an offset (wrapping within zero page) that holds a pointer to the value to be ANDed  with the accumulator.
int op_and_indirect_x(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t pointer = (uint8_t)(operand + cpu->X);
    uint8_t lo = mem[pointer];
    uint8_t hi = mem[(uint8_t)(pointer + 1)];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    cpu->A = cpu->A & mem[(uint16_t)address];
    update_zero_negative_flags(cpu, cpu->A);
    return 6;
}

// AND indirect Y (0x31) - Takes a zero page address, reads a 16-bit pointer from it, adds the Y register as an offset to that pointer (accounting for page cross), and ANDs the value at the resulting address with the accumulator.
int op_and_indirect_y(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t lo = mem[operand];
    uint8_t hi = mem[(uint8_t)operand + 1];
    uint16_t address = ((uint16_t)(hi << 8) | lo);
    uint16_t effective_address = (uint16_t)address + cpu->Y;
    cpu->A = cpu->A & mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 6 : 5;
}

// ORA immediate (0x09) - Takes the next byte and does an OR operation on the value stored in the accumulator.
int op_ora_immediate(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    cpu->A = cpu->A | operand;
    update_zero_negative_flags(cpu, cpu->A);
    return 2;
}

// ORA zero-page (0x05) - Takes the next byte and does an OR operation on the value stored in the accumulator from a zero-page address.
int op_ora_zeropage(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t value_to_or = mem[operand];
    cpu->A = cpu->A | value_to_or;
    update_zero_negative_flags(cpu, cpu->A);
    return 3;
}

// ORA zero page, X (0x15) - Takes the next byte as a zero page address, adds the X register as an offset (wrapping within zero page), and ORs the value at that address with the accumulator.
int op_ora_zero_page_x(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->A = cpu->A | mem[(uint8_t)(address + cpu->X)]; //cast as uint8_t to maintain 8 bits and keep zero page.
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// ORA absolute (0x0D) - Takes the next byte and does an OR operation on the value stored in the accumulator from a 16-bit address.
int op_ora_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8)| lo;
    uint8_t value_to_or = mem[address];
    cpu->A = cpu->A | value_to_or;
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// ORA absolute X (0x1D) - Takes the low byte and a high byte to make a 16-bit address, adds the X register as an offset (accounts for page cross), and ORs the value at that address with the accumulator.
int op_ora_absolute_x(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = address + cpu->X;
    cpu->A = cpu->A | mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// ORA absolute Y (0x19) - Takes the low byte and a high byte to make a 16-bit address, adds the Y register as an offset (accounts for page cross), and ORs the value at that address with the accumulator.
int op_ora_absolute_y(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = address + cpu->Y;
    cpu->A = cpu->A | mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// ORA indirect X (0x01) - Takes the next byte from a zero page address, adds the X register as an offset (wrapping within zero page) that holds a pointer to the value to be ORed  with the accumulator.
int op_ora_indirect_x(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t pointer = (uint8_t)(operand + cpu->X);
    uint8_t lo = mem[pointer];
    uint8_t hi = mem[(uint8_t)(pointer + 1)];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    cpu->A = cpu->A | mem[(uint16_t)address];
    update_zero_negative_flags(cpu, cpu->A);
    return 6;
}

// ORA indirect Y (0x11) - Takes a zero page address, reads a 16-bit pointer from it, adds the Y register as an offset to that pointer (accounting for page cross), and ORs the value at the resulting address with the accumulator.
int op_ora_indirect_y(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t lo = mem[operand];
    uint8_t hi = mem[(uint8_t)(operand + 1)];
    uint16_t address = ((uint16_t)(hi << 8) | lo);
    uint16_t effective_address = (uint16_t)address + cpu->Y;
    cpu->A = cpu->A | mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 6 : 5;
}

// EOR immediate (0x49) - Takes the next byte and does an XOR operation on the value stored in the accumulator.
int op_eor_immediate(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    cpu->A = cpu->A ^ operand;
    update_zero_negative_flags(cpu, cpu->A);
    return 2;
}

// EOR zero-page (0x45) - Takes the next byte and does an XOR operation on the value stored in the accumulator from a zero-page address.
int op_eor_zeropage(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t value_to_and = mem[operand];
    cpu->A = cpu->A ^ value_to_and;
    update_zero_negative_flags(cpu, cpu->A);
    return 3;
}

// EOR zero-page (0x55) - Takes the next byte as a zero page address, adds the X register as an offset (wrapping within zero page), and EORs the value at that address with the accumulator.
int op_eor_zeropage_x(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    cpu->A = cpu->A ^ mem[(uint8_t)(address + cpu->X)]; //cast as uint8_t to maintain 8 bits and keep zero page.
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// EOR absolute (0x4D) - Takes the next byte and does an EOR operation on the value stored in the accumulator from a 16-bit address.
int op_eor_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8)| lo;
    uint8_t value_to_eor = mem[address];
    cpu->A = cpu->A ^ value_to_eor;
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// EOR absolute X (0x5D) - Takes the low byte and a high byte to make a 16-bit address, adds the X register as an offset (accounts for page cross), and EORs the value at that address with the accumulator.
int op_eor_absolute_x(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = address + cpu->X;
    cpu->A = cpu->A ^ mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

int op_eor_absolute_y(CPU *cpu, uint8_t *mem)
{
    uint8_t lo = mem[cpu->PC++];
    uint8_t hi = mem[cpu->PC++];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    uint16_t effective_address = address + cpu->Y;
    cpu->A = cpu->A ^ mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 5 : 4;
}

// EOR indirect X (0x41) - Takes the next byte from a zero page address, adds the X register as an offset (wrapping within zero page) that holds a pointer to the value to be EORed  with the accumulator.
int op_eor_indirect_x(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t pointer = (uint8_t)(operand + cpu->X);
    uint8_t lo = mem[pointer];
    uint8_t hi = mem[(uint8_t)(pointer + 1)];
    uint16_t address = (uint16_t)(hi << 8) | lo;
    cpu->A = cpu->A ^ mem[(uint16_t)address];
    update_zero_negative_flags(cpu, cpu->A);
    return 6;
}

// EOR indirect Y (0x51) - Takes a zero page address, reads a 16-bit pointer from it, adds the Y register as an offset to that pointer (accounting for page cross), and EORs the value at the resulting address with the accumulator.
int op_eor_indirect_y(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint8_t lo = mem[operand];
    uint8_t hi = mem[(uint8_t)(operand + 1)];
    uint16_t address = ((uint16_t)(hi << 8) | lo);
    uint16_t effective_address = (uint16_t)address + cpu->Y;
    cpu->A = cpu->A ^ mem[effective_address];
    update_zero_negative_flags(cpu, cpu->A);
    int page_crossed = (address & 0xFF00) != (effective_address & 0xFF00);
    return page_crossed ? 6 : 5;
}
// ADC immediate (0x69) - ADDs a value in operand to the value in the accumulator.
int op_adc_immediate(CPU *cpu, uint8_t *mem)
{
    uint8_t operand = mem[cpu->PC++];
    uint16_t result = cpu->A + operand + get_flag(cpu, FLAG_C);
    update_carry_flag(cpu, result);
    update_overflow_flag(cpu, cpu->A, operand, result);
    cpu->A = result & 0xFF;
    update_zero_negative_flags(cpu, cpu->A);
    return 2;
}
// ADC zero-page (0x65) - ADDs a value in operand to the value in the accumulator using a zero page address.
int op_adc_zero_page(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    uint8_t value = mem[address];
    uint16_t result = cpu->A + value + get_flag(cpu, FLAG_C);
    update_carry_flag(cpu, result);
    update_overflow_flag(cpu, cpu->A, value, result);
    cpu->A = result & 0xFF;
    update_zero_negative_flags(cpu, cpu->A);
    return 3;
}

// ADC zero-page (0x75) -Takes the next byte as a zero page address, adds the X register as an offset
// (wrapping within zero page), and adds the value at that address plus the carry flag to the accumulator.
int op_adc_zero_page_x(CPU *cpu, uint8_t *mem)
{
    uint8_t address = mem[cpu->PC++];
    uint8_t value = mem[(uint8_t)(address + cpu->X)];
    uint16_t result = cpu->A + value + get_flag(cpu, FLAG_C);
    update_carry_flag(cpu, result);
    update_overflow_flag(cpu, cpu->A, value, result);
    cpu->A = result & 0xFF;
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}

// ADC absolute (0x6D) - Adds the value at a 16-bit address, plus carry, to the accumulator.
int op_adc_absolute(CPU *cpu, uint8_t *mem)
{
    uint8_t low_byte = mem[cpu->PC++];
    uint8_t high_byte = mem[cpu->PC++];
    uint16_t address = ((uint16_t)(high_byte << 8) | low_byte);
    uint8_t value = mem[address];
    uint16_t result = cpu->A + value + get_flag(cpu, FLAG_C);
    update_carry_flag(cpu, result);
    update_overflow_flag(cpu, cpu->A, value, result);
    cpu->A = result & 0xFF;
    update_zero_negative_flags(cpu, cpu->A);
    return 4;
}
// Default handler for unimplemented opcodes
int op_unimplemented(CPU *cpu, uint8_t *mem)
{
    (void)cpu;
    (void)mem;  // Suppress unused parameter warnings
    return 1;
}

// 256-entry lookup table indexed by opcode
// Using designated initializers - all unmentioned entries default to 0 (null handler)
const OpcodeEntry opcode_table[256] = {
    [0xA9] = { op_lda_immediate,   "LDA immediate"   },
    [0xA5] = { op_lda_zero_page,   "LDA zero page"   },
    [0xAD] = { op_lda_absolute,    "LDA absolute"    },
    [0xB5] = { op_lda_zero_page_x, "LDA zero page X" },
    [0xBD] = { op_lda_absolute_x,  "LDA absolute X"  },
    [0xB9] = { op_lda_absolute_y,  "LDA absolute Y"  },
    [0xA1] = { op_lda_indirect_x,  "LDA indirect X"  },
    [0xB1] = { op_lda_indirect_y,  "LDA indirect Y"  },
    [0x85] = { op_sta_zero_page,   "STA zero page"   },
    [0x95] = { op_sta_zero_page_x, "STA zero page X" },
    [0x8D] = { op_sta_absolute,    "STA absolute"    },
    [0x9D] = { op_sta_absolute_x,  "STA absolute X " },
    [0x99] = { op_sta_absolute_y,  "STA absolute Y " },
    [0x81] = { op_sta_indirect_x,  "STA indirect X"  },
    [0x91] = { op_sta_indirect_y,  "STA indirect Y"  },
    [0xA2] = { op_ldx_immediate,   "LDX immediate"   },
    [0xA6] = { op_ldx_zero_page,   "LDX zero page"   },
    [0xB6] = { op_ldx_zero_page_y, "LDX zero page Y" },
    [0xAE] = { op_ldx_absolute,    "LDX absolute"    },
    [0xBE] = { op_ldx_absolute_y,  "LDX absolute Y"  },
    [0xA0] = { op_ldy_immediate,   "LDY immediate"   },
    [0xA4] = { op_ldy_zero_page,   "LDY zero page"   },
    [0xB4] = { op_ldy_zero_page_x, "LDY zero page X" },
    [0xAC] = { op_ldy_absolute,    "LDY absolute"    },
    [0xBC] = { op_ldy_absolute_x,  "LDY absolute X"  },
    [0x86] = { op_stx_zero_page,   "STX zero page"   },
    [0x96] = { op_stx_zero_page_y, "STX zero page Y" },
    [0x8E] = { op_stx_absolute,    "STX absolute"    },
    [0x84] = { op_sty_zero_page,   "STY zero page"   },
    [0x94] = { op_sty_zero_page_x, "STY zero page X" },
    [0x8C] = { op_sty_absolute,    "STY absolute"    },
    [0xAA] = { op_tax_implied,     "TAX implied"     },
    [0xA8] = { op_tay_implied,     "TAY implied"     },
    [0x8A] = { op_txa_implied,     "TXA implied"     },
    [0x98] = { op_tya_implied,     "TYA implied"     },
    [0xBA] = { op_tsx_implied,     "TSX implied"     },
    [0x9A] = { op_txs_implied,     "TXS implied"     },
    [0x48] = { op_pha_implied,     "PHA implied"     },
    [0x68] = { op_pla_implied,     "PLA implied"     },
    [0x08] = { op_php_implied,     "PHP implied"     },
    [0x28] = { op_plp_implied,     "PLP implied"     },
    [0xE8] = { op_inx_implied,     "INX implied"     },
    [0xC8] = { op_iny_implied,     "INY implied"     },
    [0xCA] = { op_dex_implied,     "DEX implied"     },
    [0x88] = { op_dey_implied,     "DEY implied"     },
    [0x4C] = { op_jmp_absolute,    "JMP absolute"    },
    [0x6C] = { op_jmp_indirect,    "JMP indirect"    },
    [0x20] = { op_jsr_absolute,    "JSR absolute"    },
    [0x60] = { op_rts_implied,     "RTS implied"     },
    [0x29] = { op_and_immediate,   "AND immediate"   },
    [0x25] = { op_and_zeropage,    "AND zero page"   },
    [0x2D] = { op_and_absolute,    "AND absolute"    },
    [0x35] = { op_and_zero_page_x, "AND Zero page X" },
    [0x3D] = { op_and_absolute_x,  "AND absolute X"  },
    [0x39] = { op_and_absolute_y,  "AND absolute Y"  },
    [0x21] = { op_and_indirect_x,  "AND indirect X"  },
    [0x31] = { op_and_indirect_y,  "AND indirect Y"  },
    [0x09] = { op_ora_immediate,   "ORA immediate"   },
    [0x05] = { op_ora_zeropage,    "ORA zero page"   },
    [0x15] = { op_ora_zero_page_x, "ORA zero page X" },
    [0x0D] = { op_ora_absolute,    "ORA Absolute"    },
    [0x1D] = { op_ora_absolute_x,  "ORA absolute X"  },
    [0x19] = { op_ora_absolute_y,  "ORA absolute Y"  },
    [0x01] = { op_ora_indirect_x,  "ORA indirect X"  },
    [0x11] = { op_ora_indirect_y,  "ORA indirect Y"  },
    [0x49] = { op_eor_immediate,   "EOR immediate"   },
    [0x45] = { op_eor_zeropage,    "EOR zero page"   },
    [0x55] = { op_eor_zeropage_x,  "EOR zero page X" },
    [0x4d] = { op_eor_absolute,    "EOR Absolute"    },
    [0x5d] = { op_eor_absolute_x,  "EOR Absolute X"  },
    [0x59] = { op_eor_absolute_y,  "EOR Absolute Y"  },
    [0x41] = { op_eor_indirect_x,  "EOR Indirect X"  },
    [0x51] = { op_eor_indirect_y,  "EOR Indirect Y"  },
    [0x69] = { op_adc_immediate,   "ADC Immediate"   },
    [0x65] = { op_adc_zero_page,   "ADC Zero Page"   },
    [0x75] = { op_adc_zero_page_x, "ADC Zero page X" },
    [0x6D] = { op_adc_absolute,    "ADC Absolute"    }
};
