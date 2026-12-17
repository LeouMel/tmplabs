// dbg_main.cpp - харнесс для исследования стека fact_rec (задание 5, п.7.7(1)).
// Печатает реальные адреса RSP/RBP каждого уровня рекурсии и дамп памяти
// на третьем уровне (n == 3) - аналог команд x/16gx $rsp и bt из GDB.
#include <cstdio>
#include <cstdint>

extern "C" void dbg_level(uint64_t n, uint64_t rsp_val, uint64_t rbp_val);
extern "C" uint64_t fact_rec_dbg(uint64_t n);

// Вызывается из fact_rec_dbg.asm на КАЖДОМ уровне рекурсии.
extern "C" void dbg_level(uint64_t n, uint64_t rsp_val, uint64_t rbp_val) {
    std::printf("[dbg] уровень: n=%llu  rsp(после пролога)=%#llx  rbp=%#llx\n",
                (unsigned long long)n,
                (unsigned long long)rsp_val,
                (unsigned long long)rbp_val);

    if (n == 3) {
        // Аналог "x/16gx $rsp": дамп 12 ячеек (по 8 байт) вокруг кадра уровня n==3.
        // rsp_val - низ кадра (после sub rsp). Выше по адресу:
        //   [rsp+40] = сохранённый RBX (= n этого уровня)
        //   [rsp+48] = сохранённый RBP
        //   [rsp+56] = адрес возврата (в код fact_rec или в main)
        const uint64_t* p = (const uint64_t*)rsp_val;
        std::printf("      дамп памяти вокруг rsp уровня n==3 (адрес -> значение):\n");
        for (int i = 0; i < 16; ++i) {
            const uint64_t* cell = p + i;
            std::printf("        [%#llx] = %#llx\n",
                        (unsigned long long)cell,
                        (unsigned long long)*cell);
        }
    }
}

int main() {
    std::printf("=== Исследование стека: fact_rec(5) ===\n");
    uint64_t r = fact_rec_dbg(5);
    std::printf("итог: fact_rec(5) = %llu\n", (unsigned long long)r);

    // Контроль: на уровнях рекурсии RBX хранит n текущего уровня,
    // а в кадре каждого уровня лежит сохранённое значение RBX предыдущего.
    std::printf("=== Исследование стека: fact_rec(3) ===\n");
    r = fact_rec_dbg(3);
    std::printf("итог: fact_rec(3) = %llu\n", (unsigned long long)r);
    return 0;
}