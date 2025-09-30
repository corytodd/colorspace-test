#include "benchmark/benchmark.h"
#include "common.h"

#define SAMPLE_SIZE 60
#define LIGHTNESS   0.5
#define L           0.75
#define RADIUS      0.15

static void print_nop(int, int, int) {
}

static void BM_rgb(benchmark::State &state) {

    for (auto _ : state) {
        do_print_rgb_range(SAMPLE_SIZE, LIGHTNESS, print_nop);
    }
}
BENCHMARK(BM_rgb);

static void BM_hsl(benchmark::State &state) {
    for (auto _ : state) {
        do_print_hsl_range(SAMPLE_SIZE, LIGHTNESS, print_nop);
    }
}
BENCHMARK(BM_hsl);

static void BM_cielab(benchmark::State &state) {
    for (auto _ : state) {
        do_print_cielab_range(SAMPLE_SIZE, LIGHTNESS, print_nop);
    }
}
BENCHMARK(BM_cielab);

static void BM_oklab(benchmark::State &state) {
    for (auto _ : state) {
        do_print_oklab_range(SAMPLE_SIZE, LIGHTNESS, L, RADIUS, print_nop);
    }
}
BENCHMARK(BM_oklab);

BENCHMARK_MAIN();
