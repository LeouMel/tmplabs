// Тесты к заданию 3 (вариант 1). Проверяют max3, gcd, checked_add
// и индивидуальную функцию t3_var (n! с переполнением в 0).
#include <cstdio>
#include <cstdint>
#include <climits>
#include "../common/check.hpp"

extern "C" {
    int64_t my_abs(int64_t x); // готовая функция из методички (раздел 5.6)
    int64_t max3(int64_t a, int64_t b, int64_t c);
    uint64_t gcd(uint64_t a, uint64_t b);
    int checked_add(int64_t a, int64_t b, int64_t* out);
    uint64_t t3_var(uint64_t n); // вариант 1: n!, при переполнении - 0
}

int main() {
    // --- my_abs: готовая пример из методички ---
    CHECK_EQ(my_abs(0), (int64_t)0);
    CHECK_EQ(my_abs(-7), (int64_t)7);
    CHECK_EQ(my_abs(7), (int64_t)7);
    // ВНИМАНИЕ: my_abs(LLONG_MIN) возвращает LLONG_MIN (отрицательное число)!
    // |-2^63| не помещается в int64_t: максимум 2^63-1, а модуль 2^63 -
    // это само число. neg над LLONG_MIN даёт тот же LLONG_MIN (переполнение
    // по модулю 2^64). Это не ошибка кода, а свойство арифметики int64_t.
    CHECK_EQ(my_abs(LLONG_MIN), LLONG_MIN);

    // --- max3: наибольшее из трёх со знаком ---
    CHECK_EQ(max3(1, 2, 3), (int64_t)3);
    CHECK_EQ(max3(3, 2, 1), (int64_t)3);
    CHECK_EQ(max3(-5, -2, -9), (int64_t)-2);
    CHECK_EQ(max3(LLONG_MIN, LLONG_MAX, 0), LLONG_MAX);
    CHECK_EQ(max3(7, 7, 7), (int64_t)7);
    CHECK_EQ(max3(-1, -2, -3), (int64_t)-1);

    // --- gcd: алгоритм Евклида ---
    CHECK_EQ(gcd(12, 18), (uint64_t)6);
    CHECK_EQ(gcd(18, 12), (uint64_t)6);
    CHECK_EQ(gcd(17, 5), (uint64_t)1);
    CHECK_EQ(gcd(0, 5), (uint64_t)5);
    CHECK_EQ(gcd(5, 0), (uint64_t)5);
    CHECK_EQ(gcd(0, 0), (uint64_t)0);
    // gcd(2^31, 3*2^30) = 2^30 * gcd(2,3) = 2^30 = 1073741824:
    CHECK_EQ(gcd(2ULL * 1024 * 1024 * 1024, 3ULL * 1024 * 1024 * 1024), (uint64_t)(1ULL * 1024 * 1024 * 1024));
    CHECK_EQ(gcd(28851538798701151ULL, 2147483647ULL), (uint64_t)1);

    // --- checked_add: переполнение через флаг OF ---
    {
        int64_t out = -12345; //sentinel: не должен измениться при переполнении
        CHECK_EQ(checked_add(2, 3, &out), 1);
        CHECK_EQ(out, (int64_t)5);

        out = -12345;
        CHECK_EQ(checked_add(LLONG_MAX, 1, &out), 0); // переполнение!
        CHECK_EQ(out, (int64_t)-12345);               // *out не тронут

        out = -12345;
        CHECK_EQ(checked_add(LLONG_MIN, -1, &out), 0); // нижнее переполнение
        CHECK_EQ(out, (int64_t)-12345);

        out = -12345;
        CHECK_EQ(checked_add(LLONG_MAX, LLONG_MAX, &out), 0);
        CHECK_EQ(out, (int64_t)-12345);

        out = -12345;
        CHECK_EQ(checked_add(LLONG_MIN, LLONG_MIN, &out), 0);
        CHECK_EQ(out, (int64_t)-12345);

        out = -12345;
        CHECK_EQ(checked_add(LLONG_MAX, -1, &out), 1); // граница: влезает
        CHECK_EQ(out, LLONG_MAX - 1);
    }

    // --- t3_var (вариант 1): n! с контролем переполнения ---
    CHECK_EQ(t3_var(0), (uint64_t)1);   // 0! = 1
    CHECK_EQ(t3_var(1), (uint64_t)1);   // 1! = 1
    CHECK_EQ(t3_var(2), (uint64_t)2);
    CHECK_EQ(t3_var(5), (uint64_t)120);
    CHECK_EQ(t3_var(10), (uint64_t)3628800);
    CHECK_EQ(t3_var(20), 2432902008176640000ULL); // 20! - ещё влезает в uint64
    CHECK_EQ(t3_var(21), (uint64_t)0);             // 21! уже не влезает -> 0
    CHECK_EQ(t3_var(25), (uint64_t)0);
    CHECK_EQ(t3_var(100), (uint64_t)0);

    CHECK_SUMMARY();
}