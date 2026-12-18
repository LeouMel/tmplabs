#include <cstdio>
#include <cstdint>

extern "C" void dbg_level(uint64_t n, uint64_t rsp_val, uint64_t rbp_val);
extern "C" uint64_t fact_rec_dbg(uint64_t n);

extern "C" void dbg_level(uint64_t n, uint64_t rsp_val, uint64_t rbp_val) {
    std::printf("[dbg] уровень: n=%llu  rsp(после пролога)=%#llx  rbp=%#llx\n",
                (unsigned long long)n,
                (unsigned long long)rsp_val,
                (unsigned long long)rbp_val);

    if (n == 3) {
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

    std::printf("=== Исследование стека: fact_rec(3) ===\n");
    r = fact_rec_dbg(3);
    std::printf("итог: fact_rec(3) = %llu\n", (unsigned long long)r);
    return 0;
}