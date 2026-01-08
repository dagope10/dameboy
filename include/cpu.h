#ifndef CPU_H
#define CPU_H

#include "./memory.h"
#include <stdint.h>
// Gameboy CPU. It has different registers for interacting with
// memory, whether it comes from there or the cartridge
typedef struct {
  uint8_t A;
  uint8_t B;
  uint8_t C;
  uint8_t D;
  uint8_t E;
  uint8_t H;
  uint8_t L;
  uint8_t F;
  uint16_t SP;
  uint16_t PC;

} cpu_t;

void cpu_step(memory_t *, cpu_t *);
cpu_t *init_cpu();
#endif // !CPU_H
