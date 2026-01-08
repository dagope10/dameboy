#ifndef MEMORY_H
#define MEMORY_H
#include "cartridge.h"
#include <stdint.h>
typedef struct {
  uint8_t vram[0x2000];
  uint8_t wram[0x2000];
  uint8_t oam[0xA0];
  uint8_t hram[0x7F];
  cartridge_t *cartridge;
} memory_t;

uint8_t read_dir(uint16_t, memory_t *);

void init_memory(memory_t *, cartridge_t *);
#endif // !CPU_H
