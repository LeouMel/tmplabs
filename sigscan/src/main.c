#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

extern long find_sig(const uint8_t *, long, const uint8_t *, long);
extern long scan_file(const char *, const uint8_t *, long);
extern long count_sig(const char *, const uint8_t *, long);
extern long scan_dir(const char *, const uint8_t *, long);

static const uint8_t SIGNATURE[] = {
#if VARIANT == 1
    0xCA,0xFE,0xBA,0xBE,0x00,0x01
#elif VARIANT == 2
    0x4D,0x5A,0x90,0x00,0xDE,0xC0,0xDE
#elif VARIANT == 3
    0x13,0x37,0xC0,0xDE,0x13,0x37
#elif VARIANT == 4
    0xBA,0xAD,0xF0,0x0D,0x56,0x31,0x52
#elif VARIANT == 5
    0x0B,0xAD,0xC0,0xFF,0xEE
#elif VARIANT == 6
    0xFE,0xED,0xFA,0xCE,0x47,0x52,0x50,0x34
#elif VARIANT == 7
    0x55,0x89,0xE5,0xEB,0xFE,0x90,0x90
#elif VARIANT == 8
    0xAB,0xAB,0xAB,0xAC
#else
#error Invalid variant
#endif
};

void report_result(const char *path, long result) {
    if (result >= 0) printf("[DETECTED] %s (offset 0x%lx)\n", path, (unsigned long)result);
    else printf("[%s] %s\n", result == -1 ? "clean" : "error", path);
}

int main(int argc, char **argv) {
    int count = argc == 3 && !strcmp(argv[1], "--count");
    if (argc != 2 && !count) {
        fprintf(stderr, "Usage: %s <file|directory> OR --count <file>\n", argv[0]);
        return 1;
    }
    const char *path = argv[argc-1];
    struct stat st;
    if (stat(path, &st)) { perror(path); return 1; }
    const long m = sizeof SIGNATURE;
    if (S_ISDIR(st.st_mode) && !count) {
        long n = scan_dir(path, SIGNATURE, m);
        if (n < 0) { fprintf(stderr, "Cannot scan directory\n"); return 1; }
        printf("Infected files: %ld\n", n);
    } else if (S_ISREG(st.st_mode)) {
        long r = count ? count_sig(path, SIGNATURE, m) : scan_file(path, SIGNATURE, m);
        if (count && r >= 0) printf("Occurrences: %ld\n", r);
        else report_result(path, r);
        if (r == -2) return 1;
    } else { fprintf(stderr, "Expected a regular file\n"); return 1; }
    return 0;
}
