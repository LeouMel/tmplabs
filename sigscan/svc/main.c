#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/stat.h>

/* Функции, реализованные в scanner.asm */
extern long find_sig(const uint8_t *buf, long len,
                     const uint8_t *sig, long siglen);
extern long scan_file(const char *path, const uint8_t *sig, long siglen);
extern long scan_dir(const char *dir, const uint8_t *sig, long siglen);

/* Сигнатура: DE AD BE EF 'L' 'A' 'B' '1' */
static const uint8_t SIGNATURE[] = {
    0xDE, 0xAD, 0xBE, 0xEF, 0x4C, 0x41, 0x42, 0x31
};

/* Вызывается из ассемблера для каждого проверенного файла.
   result >= 0 : смещение найденной сигнатуры
   result == -1 : сигнатура не найдена
   result == -2 : ошибка открытия или чтения */
void report_result(const char *path, long result)
{
    if (result >= 0)
        printf("[DETECTED] %s (offset 0x%lx)\n", path, result);
    else if (result == -1)
        printf("[clean]    %s\n", path);
    else
        printf("[error]    %s\n", path);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file|directory>\n", argv[0]);
        return 1;
    }

    struct stat st;
    if (stat(argv[1], &st) != 0) {
        perror("stat");
        return 1;
    }

    long siglen = (long)sizeof(SIGNATURE);

    if (S_ISDIR(st.st_mode)) {
        long count = scan_dir(argv[1], SIGNATURE, siglen);
        if (count < 0) {
            fprintf(stderr, "Cannot scan directory\n");
            return 1;
        }
        printf("Infected files: %ld\n", count);
    } else {
        report_result(argv[1], scan_file(argv[1], SIGNATURE, siglen));
    }
    return 0;
}