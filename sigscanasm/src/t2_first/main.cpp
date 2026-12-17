// Тесты к заданию 2 (вариант 1). Не изменяйте этот файл - он проверяет,
// что функции из t2.asm работают правильно на граничных значениях.
#include <cstdio>
#include <cstdint>
#include <climits>
#include "../common/check.hpp"

extern "C" {
    int64_t sum3(int64_t a, int64_t b, int64_t c); // готовая функция из методички (раздел 4.1)
    int64_t mul10(int64_t x);   // 10*x без команд умножения
    uint64_t low32(uint64_t x); // младшие 32 бита, старшие - нули
    int64_t sext32(int32_t x);  // знаковое расширение 32 -> 64 бита
    int64_t poly(int64_t x);    // A*x^2 + B*x + C; вариант 1: A=3, B=-5, C=7
}

int main() {
    // --- sum3: готовая пример из методички - проверки уже проходят ---
    CHECK_EQ(sum3(1, 2, 3), (int64_t)6);
    CHECK_EQ(sum3(-5, 5, 0), (int64_t)0);
    CHECK_EQ(sum3(LLONG_MAX, 0, 0), LLONG_MAX);
    // переполнение складывается по модулю 2^64: LLONG_MAX+1 = 2^63 как uint64:
    CHECK_EQ((uint64_t)sum3(LLONG_MAX, 1, 0), (uint64_t)9223372036854775808ULL);

    // --- mul10 ---
    CHECK_EQ(mul10(0), (int64_t)0);
    CHECK_EQ(mul10(1), (int64_t)10);
    CHECK_EQ(mul10(-1), (int64_t)-10);
    CHECK_EQ(mul10(7), (int64_t)70);
    CHECK_EQ(mul10(-123456), (int64_t)-1234560);
    CHECK_EQ(mul10(LLONG_MAX / 10), LLONG_MAX - (LLONG_MAX % 10)); // без переполнения
    CHECK_EQ(mul10(922337203685477580), (int64_t)(922337203685477580LL * 10)); // переполнение по модулю 2^64

    // --- low32 ---
    CHECK_EQ(low32(0), (uint64_t)0);
    CHECK_EQ(low32(0x123456789ABCDEF0ULL), 0x9ABCDEF0ULL);
    CHECK_EQ(low32(0xFFFFFFFFFFFFFFFFULL), 0xFFFFFFFFULL);
    CHECK_EQ(low32(0x100000000ULL), (uint64_t)0);
    CHECK_EQ(low32(42), (uint64_t)42);

    // --- sext32 ---
    CHECK_EQ(sext32(0), (int64_t)0);
    CHECK_EQ(sext32(-1), (int64_t)-1);
    CHECK_EQ(sext32(INT32_MIN), (int64_t)INT32_MIN);
    CHECK_EQ(sext32(INT32_MAX), (int64_t)INT32_MAX);
    CHECK_EQ(sext32(12345), (int64_t)12345);

    // --- poly, вариант 1: A=3, B=-5, C=7 => 3x^2 - 5x + 7 ---
    CHECK_EQ(poly(0), (int64_t)7);
    CHECK_EQ(poly(1), (int64_t)5);
    CHECK_EQ(poly(-1), (int64_t)15);
    CHECK_EQ(poly(2), (int64_t)9);
    CHECK_EQ(poly(-2), (int64_t)29);
    CHECK_EQ(poly(10), (int64_t)257);
    CHECK_EQ(poly(1000), (int64_t)(3 * 1000 * 1000 - 5 * 1000 + 7));
    CHECK_EQ(poly(-100000), (int64_t)(3LL * 100000 * 100000 + 500000 + 7));

    CHECK_SUMMARY();
}