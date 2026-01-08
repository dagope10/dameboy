#include "../include/memory.h"
#include "cartridge.h"
#include <stdint.h>
#include <stdio.h>
const char *filename = "../roms/tetris.gb";
#define ERROR -1

uint8_t read_dir(uint16_t address, memory_t *memory) {
  // This address is on the cartridge
  if (address < 8000) {
    return memory->cartridge->bytes[address];
  }

  // In case the address is between both dir, it'll access VRAM
  else if (address >= 0x8000 && address <= 0x9FFF) {
    return memory->vram[address - 0x8000];
  }

  // In this case, we search for the command in the cartridge
  else if (address >= 0xA000 && address <= 0xBFFF) {
    return 0xFF;
  }

  // Read WRAM
  else if (address >= 0xC000 && address <= 0xDFFF) {
    return memory->wram[address - 0xC000];
  }

  // We search in the OAM
  else if (address >= 0xFE00 && address <= 0xFE9F) {
    return memory->oam[address - 0xFE00];
  }

  // We search in the HRAM
  else if (address >= 0xFF80 && address <= 0xFFFE) {
    return memory->hram[address - 0xFF80];
  }

  // Unusable memory
  else if (address >= 0xFEA0 && address <= 0xFEFF) {
    return 0x00;
  }

  // There will be a big switch for the IO Registers
  else if (address >= 0xFF00 && address <= 0xFF7F) {
    return 0x00;
  }

  fprintf(stderr, "Error: index out of bounds at %04X\n", address);
  return 0xFF;
}

// Write data depending on address
void write_bytes(uint8_t data, uint16_t address, memory_t *memory) {
  if (address < 8000) {
    // read_cartridge(address);
    return;
  }

  // In case the address is between both dir, it'll access VRAM
  else if (address >= 0x8000 && address <= 0x9FFF) {
    memory->vram[address - 0x8000] = data;
  }

  // In this case, we search for the command in the cartridge
  else if (address >= 0xA000 && address <= 0xBFFF) {
    return;
  }

  // Read WRAM
  else if (address >= 0xC000 && address <= 0xDFFF) {
    memory->wram[address - 0xC000] = data;
  }

  // We search in the OAM
  else if (address >= 0xFE00 && address <= 0xFE9F) {
    memory->oam[address - 0xFE00] = data;
  }

  // We search in the HRAM
  else if (address >= 0xFF80 && address <= 0xFFFE) {
    memory->hram[address - 0xFF80] = data;
  }

  // Unusable memory
  else if (address >= 0xFEA0 && address <= 0xFEFF) {
    return;
  }

  // There will be a big switch for the IO Registers
  else if (address >= 0xFF00 && address <= 0xFF7F) {
    return;
  }

  fprintf(stderr, "Error: index out of bounds at %04X\n", address);
  return;
}

void init_memory(memory_t *memory, cartridge_t *cartridge) {
  memory->cartridge = cartridge;
}
