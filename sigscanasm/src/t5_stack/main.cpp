// Тесты к заданию 5 (итоговое, вариант 1). Проверяют:
//   fact_rec       - готовая рекурсивная функция из методички (стек);
//   apply_sum      - вызов функции C++ по указателю из ассемблера;
//   hash_v         - хеш-функция варианта 1 (djb2: h=5381, h=h*33+c);
//   check_integrity- контроль целостности + callback on_tamper.
#include <cstdio>
#include <cstdint>
#include <cstring>
#include "../common/check.hpp"

extern "C" {
    uint64_t fact_rec(uint64_t n); // готовая функция из методички (раздел 7.3)
    int64_t apply_sum(const int32_t* a, size_t n, int64_t (*f)(int32_t));
    uint32_t hash_v(const uint8_t* p, size_t n);   // вариант 1: djb2
    int check_integrity(const uint8_t* p, size_t n, uint32_t expected);
}

// Callback, который вызывается из ассемблера при обнаружении подмены данных.
// extern "C" - чтобы имя осталось простым (без _Z-кодирования) и компоновщик
// нашёл его по ссылке extern on_tamper из t5.asm.
static uint32_t g_tamper_actual = 0;    // какой хеш получил on_tamper
static uint32_t g_tamper_expected = 0;  // какое эталонное значение получил
static int g_tamper_calls = 0;           // сколько раз вызывали

extern "C" void on_tamper(uint32_t actual, uint32_t expected) {
    g_tamper_actual = actual;
    g_tamper_expected = expected;
    ++g_tamper_calls;
}

// Функции, которые передаём в apply_sum по указателю:
static int64_t sq(int32_t x) { return (int64_t)x * x; }        // квадрат
static int64_t twice(int32_t x) { return (int64_t)x * 2; }      // удвоение

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0); // без буферизации: видно, на какой проверке упадём
    // --- fact_rec: рекурсия и кадры стека ---
    CHECK_EQ(fact_rec(0), (uint64_t)1);   // 0! = 1
    CHECK_EQ(fact_rec(1), (uint64_t)1);   // 1! = 1
    CHECK_EQ(fact_rec(5), (uint64_t)120);
    CHECK_EQ(fact_rec(20), (uint64_t)2432902008176640000ULL); // 20! - ещё влезает
    // 21! уже не помещается в uint64_t: умножение imul переполняется по
    // модулю 2^64, результат заворачивается на 14197454024290336768.
    CHECK_EQ(fact_rec(21), (uint64_t)14197454024290336768ULL);

    // --- apply_sum: вызов C++ функции из ассемблера по указателю ---
    {
        int32_t a[5] = {1, -2, 3, -4, 5};
        CHECK_EQ(apply_sum(a, 5, &sq), (int64_t)55);      // 1+4+9+16+25
        CHECK_EQ(apply_sum(a, 5, &twice), (int64_t)6);    // 2*(1-2+3-4+5)
        CHECK_EQ(apply_sum(a, 0, &sq), (int64_t)0);       // n = 0 - пустая сумма
        CHECK_EQ(apply_sum(a, 1, &sq), (int64_t)1);       // ровно один элемент

        // Массив из 100 элементов a[i] = i*1000: сумма квадратов = 328350000000.
        // Она не помещается в int32_t, но легко помещается в int64_t -
        // именно поэтому apply_sum возвращает int64_t и накапливает в RAX/R14.
        int32_t big[100];
        for (int i = 0; i < 100; ++i) big[i] = i * 1000;
        CHECK_EQ(apply_sum(big, 100, &sq), (int64_t)328350000000LL);
    }

    // --- hash_v: djb2 варианта 1. Эталонные значения посчитаны
    // независимой реализацией на Python: h=5381; h=(h*33+c) mod 2^32 ---
    {
        CHECK_EQ(hash_v((const uint8_t*)"", 0), (uint32_t)5381);          // пустой буфер
        CHECK_EQ(hash_v((const uint8_t*)"a", 1), (uint32_t)177670);       // один байт
        CHECK_EQ(hash_v((const uint8_t*)"\x00", 1), (uint32_t)177573);    // нулевой байт!
        CHECK_EQ(hash_v((const uint8_t*)"Hello, world!", 13), (uint32_t)3783759534u);

        uint8_t all[256];
        for (int i = 0; i < 256; ++i) all[i] = (uint8_t)i;
        CHECK_EQ(hash_v(all, 256), (uint32_t)2589693061u);                // все байты 0..255

        // Изменение ОДНОГО байта должно менять хеш:
        uint8_t buf[16];
        std::memcpy(buf, "payment 100 RUB", 16); // 15 символов + NUL-терминатор
        // Хешируем ровно строку (15 байт) - как если бы считали strlen:
        uint32_t h1 = hash_v(buf, 15);
        CHECK_EQ(h1, (uint32_t)2975188989u);
        buf[8] = '9';                       // подмена '1' -> '9': "payment 900 RUB"
        uint32_t h2 = hash_v(buf, 15);
        CHECK_EQ(h2, (uint32_t)422030853u);
        CHECK_EQ(h1 == h2, 0);               // хеши различаются - контроль работает
    }

    // --- check_integrity: контроль целостности платёжного поручения ---
    {
        uint8_t pay[16];
        std::memcpy(pay, "payment 100 RUB", 16); // 15 символов + NUL
        uint32_t expected = hash_v(pay, 15); // эталон: 2975188989 (проверено Python)

        g_tamper_calls = 0;
        CHECK_EQ(check_integrity(pay, 15, expected), 1);   // данные целы -> 1
        CHECK_EQ(g_tamper_calls, 0);                       // on_tamper не вызывался

        pay[8] = '9';                                       // подмена: "900 RUB"
        g_tamper_calls = 0;
        CHECK_EQ(check_integrity(pay, 15, expected), 0);      // подмена найдена -> 0
        CHECK_EQ(g_tamper_calls, 1);                          // callback вызван ровно раз
        CHECK_EQ(g_tamper_actual, (uint32_t)422030853u);       // полученный хеш
        CHECK_EQ(g_tamper_expected, (uint32_t)2975188989u);    // эталон

        // Пустой буфер: хеш = начальное значение 5381.
        CHECK_EQ(check_integrity(pay, 0, expected), 0);         // n=0 -> хеш 5381 != expected
        g_tamper_calls = 0;
        CHECK_EQ(check_integrity((const uint8_t*)"", 0, 5381), 1); // эталон верный -> 1
        CHECK_EQ(g_tamper_calls, 0);

        // Неправильный эталон для целых данных тоже должен ловиться:
        g_tamper_calls = 0;
        CHECK_EQ(check_integrity((const uint8_t*)"abc", 3, 5382), 0);
        CHECK_EQ(g_tamper_calls, 1);
    }

    CHECK_SUMMARY();
}