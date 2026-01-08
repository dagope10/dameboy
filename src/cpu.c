#include "../include/cpu.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void cpu_step(memory_t *memory, cpu_t *cpu) {
  uint8_t opcode = read_dir(cpu->PC, memory);
  cpu->PC++;

  switch (opcode) {
  case 0x00:
    break;
  default:
    fprintf(stderr, "Operation not recognized\n");
    break;
  }
}

cpu_t *init_cpu() {
  cpu_t *cpu = (cpu_t *)malloc(sizeof(cpu_t));
  cpu->A = 0x01;
  cpu->F = 0xB0;
  cpu->B = 0x00;
  cpu->C = 0x13;
  cpu->D = 0x00;
  cpu->E = 0xD8;
  cpu->H = 0x01;
  cpu->L = 0x4D;
  cpu->PC = 0x0100;
  cpu->SP = 0xFFFE;

  return cpu;
}
