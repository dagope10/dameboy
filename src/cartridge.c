#include "../include/cartridge.h"
#include <stdio.h>
#include <stdlib.h>

cartridge_t *load_cartridge(const char *filename) {
  FILE *rom = fopen(filename, "rb");
  if (rom == NULL) {
    perror("Error opening ROM");
    return NULL;
  }

  if (fseek(rom, 0L, SEEK_END) != 0) {
    perror("Error seeking to end");
    fclose(rom);
    return NULL;
  }

  long file_size_long = ftell(rom);
  if (file_size_long == -1L) {
    perror("Error getting file size");
    fclose(rom);
    return NULL;
  }

  if (fseek(rom, 0L, SEEK_SET) != 0) {
    perror("Error seeking to start");
    fclose(rom);
    return NULL;
  }

  size_t file_size = (size_t)file_size_long;
  if (file_size == 0) {
    fprintf(stderr, "Error: ROM size is 0 bytes\n");
    fclose(rom);
    return NULL;
  }

  uint8_t *bytes = (uint8_t *)malloc(file_size);
  if (bytes == NULL) {
    perror("Error allocating ROM buffer");
    fclose(rom);
    return NULL;
  }

  size_t read_count = fread(bytes, 1, file_size, rom);
  if (read_count != file_size) {
    fprintf(stderr, "Error: read %zu of %zu bytes\n", read_count, file_size);
    fclose(rom);
    free(bytes);
    return NULL;
  }

  fclose(rom);

  cartridge_t *cartridge = (cartridge_t *)malloc(sizeof(cartridge_t));
  if (cartridge == NULL) {
    perror("Error allocating cartridge struct");
    free(bytes);
    return NULL;
  }

  cartridge->bytes = bytes;
  cartridge->size = file_size;
  return cartridge;
}
