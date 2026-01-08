#ifndef CARTRIDGE_H
#define CARTRIDGE_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
  uint8_t *bytes;
  size_t size;
} cartridge_t;

// Loads an entire ROM into memory.
// Returns a heap-allocated cartridge_t with data and size, or NULL on error.
// Caller owns the returned pointer and must free both `bytes` and the struct.
cartridge_t *load_cartridge(const char *filename);

#endif // CARTRIDGE_H
