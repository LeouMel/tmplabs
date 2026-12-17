// Задание 1. Читаем машинный код, который построил компилятор.
#include <cstdio>
#include <cstdint>

int add(int a, int b) {
    return a + b;
}

int64_t mul_add(int64_t a, int64_t b, int64_t c) {
    return a * b + c;
}

int max_of(int a, int b) {
    if (a > b)
        return a;
    return b;
}

int sum_to(int n) {
    int s = 0;
    for (int i = 1; i <= n; ++i)
        s += i;
    return s;
}

int main() {
    int32_t x = 0x11223344; // посмотрим порядок байтов в памяти
    int32_t m = -1;          // и дополнительный код
    uint8_t u = 200;
    int8_t v = (int8_t)u;    // те же биты - другое значение

    int r1 = add(2, 3);
    int64_t r2 = mul_add(6, 7, 100);
    int r3 = max_of(-5, 4);
    int r4 = sum_to(10);

    std::printf("x=%d m=%d u=%u v=%d\n", x, m, u, v);
    std::printf("add=%d mul_add=%lld max_of=%d sum_to=%d\n",
                r1, (long long)r2, r3, r4);
    return 0;
}