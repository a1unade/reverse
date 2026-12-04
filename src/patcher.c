#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  const long offset = 0x159e;
  const unsigned char expected[2] = {0x75, 0x07};
  const unsigned char replacement[2] = {0x90, 0x90};
  unsigned char bytes[2];

  FILE *file = fopen(argv[1], "r+b");
  if (!file) {
    perror("Cannot open file");
    return EXIT_FAILURE;
  }

  // Проверяем исходные байты, чтобы не менять неожиданные данные.
  if (fseek(file, offset, SEEK_SET) != 0 ||
      fread(bytes, 1, sizeof(bytes), file) != sizeof(bytes)) {
    fprintf(stderr, "Cannot read bytes at offset 0x%lX\n", offset);
    fclose(file);
    return EXIT_FAILURE;
  }

  if (memcmp(bytes, expected, sizeof(bytes)) != 0) {
    fprintf(stderr, "Unexpected bytes: %02X %02X\n",
            (unsigned int)bytes[0], (unsigned int)bytes[1]);
    fclose(file);
    return EXIT_FAILURE;
  }

  // Возвращаемся к смещению и заменяем ровно два байта.
  if (fseek(file, offset, SEEK_SET) != 0 ||
      fwrite(replacement, 1, sizeof(replacement), file) != sizeof(replacement)) {
    fprintf(stderr, "Cannot write patch\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  if (fclose(file) != 0) {
    perror("Cannot save file");
    return EXIT_FAILURE;
  }

  printf("Patched offset 0x%lX: 75 07 -> 90 90\n", offset);
  return EXIT_SUCCESS;
}