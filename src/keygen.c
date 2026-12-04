#include <openssl/evp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__i386__) || defined(__x86_64__)
#include <cpuid.h>
#endif

enum {
  HWID_LENGTH = 16,
  DIGEST_LENGTH = 16,
  KEY_LENGTH = DIGEST_LENGTH * 2
};

static void print_help(const char *program) {
  printf("Usage: %s [HWID]\n", program);
  puts("Generate a license key for the Lab2 application.");
  puts("Without HWID, read CPUID on the current machine (x86/x86-64).");
  puts("HWID must contain exactly 16 hexadecimal characters.");
  puts("Example: keygen 78563412F0DEBC9A");
}

static int get_hwid(char hwid[HWID_LENGTH + 1]) {
#if defined(__i386__) || defined(__x86_64__)
  unsigned int eax, ebx, ecx, edx;

  if (!__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
    fprintf(stderr, "CPUID leaf 1 is unavailable\n");
    return 0;
  }

  /* bswap32 меняет порядок четырёх байтов, как сдвиги в декомпиляции. */
  return snprintf(hwid, HWID_LENGTH + 1, "%08X%08X",
                  (unsigned int)__builtin_bswap32(eax),
                  (unsigned int)__builtin_bswap32(edx)) == HWID_LENGTH;
#else
  (void)hwid;
  fprintf(stderr, "Automatic HWID requires x86/x86-64. \n");
  return 0;
#endif
}

static int parse_hwid(const char *input, char hwid[HWID_LENGTH + 1]) {
  if (strlen(input) != HWID_LENGTH) return 0;

  for (size_t i = 0; i < HWID_LENGTH; i++) {
    char ch = input[i];
    if (ch >= 'a' && ch <= 'f') ch = (char)(ch - 'a' + 'A');
    if (!((ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'F'))) return 0;
    hwid[i] = ch;
  }

  hwid[HWID_LENGTH] = '\0';
  return 1;
}

static int generate_key(const char hwid[HWID_LENGTH + 1], char key[KEY_LENGTH + 1]) {
  unsigned char digest[EVP_MAX_MD_SIZE];
  unsigned int digestLength = 0;
  static const char hex[] = "0123456789abcdef";

  if (EVP_Digest(hwid, HWID_LENGTH, digest, &digestLength, EVP_md5(), NULL) != 1 ||
      digestLength != DIGEST_LENGTH) {
    fprintf(stderr, "Cannot calculate MD5\n");
    return 0;
  }

  for (size_t i = 0; i < DIGEST_LENGTH; i++) {
    unsigned char byte = digest[DIGEST_LENGTH - 1 - i];
    key[i * 2] = hex[byte >> 4];
    key[i * 2 + 1] = hex[byte & 0x0f];
  }

  key[KEY_LENGTH] = '\0';
  return 1;
}

int main(int argc, char *argv[]) {
  if (argc == 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
    print_help(argv[0]);
    return EXIT_SUCCESS;
  }

  if (argc > 2) {
    fprintf(stderr, "Usage: %s [HWID]\n", argv[0]);
    return EXIT_FAILURE;
  }

  char hwid[HWID_LENGTH + 1];
  char key[KEY_LENGTH + 1];

  if (argc == 1) {
    if (!get_hwid(hwid)) return EXIT_FAILURE;
  } else if (!parse_hwid(argv[1], hwid)) {
    fprintf(stderr, "HWID must contain exactly 16 hexadecimal characters\n");
    return EXIT_FAILURE;
  }

  if (!generate_key(hwid, key)) return EXIT_FAILURE;

  if (puts(key) == EOF || fflush(stdout) == EOF) return EXIT_FAILURE;
  return EXIT_SUCCESS;
}
