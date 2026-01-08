#include "cartridge.h"
#include "cpu.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
  cartridge_t *cartridge = load_cartridge("roms/tetris.gb");
  memory_t *memory = (memory_t *)malloc(sizeof(memory_t));
  init_memory(memory, cartridge);
  cpu_t *cpu = init_cpu();

  while (1) {
    cpu_step(memory, cpu);
    printf("Haciendo prueba");
  }
}
