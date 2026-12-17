// Тесты к заданию 4 (вариант 1). Проверяют my_strlen, xor_buf, to_hex
// и индивидуальную функцию count_byte.
#include <cstdio>
#include <cstdint>
#include <cstring>
#include "../common/check.hpp"

extern "C" {
    int64_t arr_sum(const int32_t* a, size_t n); // готовая функция из методички (раздел 6.5)
    size_t my_strlen(const char* s);
    void xor_buf(uint8_t* buf, size_t n, uint8_t key);
    void to_hex(const uint8_t* src, size_t n, char* dst);
    size_t count_byte(const uint8_t* p, size_t n, uint8_t b); // вариант 1
}

int main() {
    // --- arr_sum: готовая пример из методички. Сумма накапливается в 64 битах,
    // поэтому переполнение int32_t её не ломает (см. раздел 6.5). ---
    {
        int32_t a[6] = {999999997, 3, 999999997, 3, 999999997, 3};
        CHECK_EQ(arr_sum(a, 6), (int64_t)3000000000); // > INT32_MAX!
    }
    {
        int32_t a[3] = {1, 2, 3};
        CHECK_EQ(arr_sum(a, 3), (int64_t)6);
        CHECK_EQ(arr_sum(a, 0), (int64_t)0); // n = 0 - сумма пуста
    }

    // --- my_strlen ---
    CHECK_EQ(my_strlen(""), (size_t)0);
    CHECK_EQ(my_strlen("a"), (size_t)1);
    CHECK_EQ(my_strlen("Hello, world!"), (size_t)13);
    {
        char buf[64];
        std::strcpy(buf, "The quick brown fox");
        CHECK_EQ(my_strlen(buf), (size_t)19);
    }

    // --- xor_buf: ровно n байтов, ни одним больше ---
    {
        uint8_t data[] = {0x00, 0xFF, 0x41, 0x7F, 0x80, 0xFE, 0x12, 0x34};
        uint8_t buf[10];
        std::memset(buf, 0xCC, sizeof(buf)); // заполнили мусором
        buf[0] = 0xAA;                       // байт-страж ПЕРЕД данными
        std::memcpy(buf + 1, data, sizeof(data)); // данные лежат в buf[1..8]
        buf[9] = 0xBB;                         // байт-страж ПОСЛЕ (не входит в n)

        xor_buf(buf + 1, 5, 0x5A);  // зашифровать только первые 5 байтов
        CHECK_EQ(buf[0], (uint8_t)0xAA);          // страж перед цел
        CHECK_EQ(buf[9], (uint8_t)0xBB);          // страж после цел
        CHECK_EQ(buf[6], (uint8_t)0xFE);          // 6-й байт данных не тронут
        CHECK_EQ(buf[7], (uint8_t)0x12);          // 7-й байт данных не тронут
        CHECK_EQ(buf[8], (uint8_t)0x34);          // 8-й байт данных не тронут
        CHECK_EQ(buf[1] ^ 0x5A, (uint8_t)0x00);   // расшифровка обратно
        CHECK_EQ(buf[2] ^ 0x5A, (uint8_t)0xFF);
        CHECK_EQ(buf[3] ^ 0x5A, (uint8_t)0x41);
        CHECK_EQ(buf[4] ^ 0x5A, (uint8_t)0x7F);
        CHECK_EQ(buf[5] ^ 0x5A, (uint8_t)0x80);

        xor_buf(buf + 1, 0, 0xFF); // n = 0 - ничего не должно измениться
        CHECK_EQ(buf[1], (uint8_t)(0x00 ^ 0x5A));

        uint8_t all[4] = {1, 2, 3, 4};
        xor_buf(all, 4, 0xFF);     // key = 0xFF - инверсия всех битов
        CHECK_EQ((int)all[0], 0xFE);
        CHECK_EQ((int)all[3], (uint8_t)0xFB);
    }

    // --- to_hex: по две строчные цифры на байт + завершающий ноль ---
    {
        char dst[64];
        std::memset(dst, 0x7F, sizeof(dst)); // заполнили мусором

        uint8_t src1[] = {0x00, 0x0F, 0xA5, 0xFF};
        to_hex(src1, 4, dst);
        CHECK_EQ(std::strcmp(dst, "000fa5ff"), 0);
        CHECK_EQ((uint8_t)(dst[8]), (uint8_t)0); // завершающий ноль

        uint8_t src2[] = {0x12, 0x34};
        to_hex(src2, 2, dst);
        CHECK_EQ(std::strcmp(dst, "1234"), 0);

        to_hex(src2, 0, dst); // n = 0 -> пустая строка (только ноль)
        CHECK_EQ(std::strcmp(dst, ""), 0);

        uint8_t src3[16];
        for (int i = 0; i < 16; ++i) src3[i] = (uint8_t)(i * 17);
        to_hex(src3, 16, dst);
        CHECK_EQ(std::strcmp(dst, "00112233445566778899aabbccddeeff"), 0);
    }

    // --- count_byte (вариант 1) ---
    {
        uint8_t data[] = {1, 2, 1, 3, 1, 4, 1, 0};
        CHECK_EQ(count_byte(data, 8, 1), (size_t)4);
        CHECK_EQ(count_byte(data, 8, 2), (size_t)1);
        CHECK_EQ(count_byte(data, 8, 9), (size_t)0);   // такого байта нет
        CHECK_EQ(count_byte(data, 0, 1), (size_t)0);   // n = 0
        CHECK_EQ(count_byte(data, 3, 1), (size_t)2);   // ровно первые 3
        CHECK_EQ(count_byte(data, 8, 0), (size_t)1);
        uint8_t same[5] = {7, 7, 7, 7, 7};
        CHECK_EQ(count_byte(same, 5, 7), (size_t)5);   // все равны
    }

    CHECK_SUMMARY();
}