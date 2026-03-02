#include "benchmark/benchmark.h"
#include "hardware_specs.hpp"
#include <numeric>

static void BM_MemoryThroughput(benchmark::State& state) {
    const size_t size = state.range(0);
    const size_t num_values = size / sizeof(int);

    int* memory = static_cast<int*>(malloc(size));
    std::iota(memory, memory + num_values, 0);

    benchmark::DoNotOptimize(memory);
    benchmark::ClobberMemory();
    for (auto _ : state) {
	int sum = 0;
	for (size_t i{}; i < num_values; i += 4) {
	    sum += memory[i];
	}

	benchmark::DoNotOptimize(sum);
    }
    
    state.SetBytesProcessed(state.iterations() * size);
    free(memory);
}

BENCHMARK(BM_MemoryThroughput)->Apply(config::HardwareSpecificArguments);

BENCHMARK_MAIN();

