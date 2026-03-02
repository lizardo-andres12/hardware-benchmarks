#include "benchmark/benchmark.h"
#include "cache_config.hpp"

#include <cstdlib>
#include <memory>
#include <numeric>
#include <pthread.h>
#include <random>
#include <sched.h>
#include <sys/mman.h>
#include <vector>

/**
 * BEFORE RUNNING: Please run the following in your terminal to generate your hardware specific configuration
 * $ ./scripts/generate_cache_config.py
 *
 * This benchmark tests the latency of a memory access to different levels of the memory hierarchy on your
 * specific hardware. Tests are designed to show an approximated Average Memory Access Time (AMAT). This is
 * because, for example, we cannot purely access L2 CPU cache (there will always be data placed in L1). For this,
 * it is important to ensure the memory buffer allocated for each test is large enough to give significant results.
 *
 * The formula for AMAT-based results is:
 * AMAT = (L1_prob * L1_time) + (L2_prob * L2_time) + (L3_prob * L3_time)
 *
 * You will notice that for L1 cache, L2_prob and L3_prob equal 0, meaning the L1 time is the only measurable factor.
 * Assume L1 cache is 32 KiB and L2 cache is 2048 KiB. If we allocate a buffer of L2 cache size (2048 KiB), the equation
 * becomes the following:
 *
 * AMAT = (32 / 2048 * L1_time) + (2012 / 2048 * L2_time) + (0 / 2048 * L3_time)
 * 	= (0.016 * L1_time) + (0.984 * L2_time)
 *
 * As you can see, L1 cache access time becomes very insignificant, allowing a better approximated computation for L2
 * cache times. For these AMAT-based metrics, use the 'run_amat' target to view the new latency calculations.
 */


// Set the node to fill a cache line to prevent spatial locality gains
struct alignas(64) Node {
    Node* next;
};

/**
 * Sets the cache sizes to test against for hardware specific results.
 *
 * Must run scripts/generate_cache_config.py to generate cache_config.hpp
 * before attempting to run this file.
 */
static void HardwareSpecificArguments(benchmark::Benchmark* b) {
    static_assert(config::L1D_SIZE > 0, "L1D size cannot be 0");
    static_assert(config::L2_SIZE > 0, "L2 size cannot be 0");
    static_assert(config::L3_SIZE > 0, "L3 size cannot be 0");

    b->Arg(config::L1D_SIZE);
    b->Arg(config::L2_SIZE);
    b->Arg(config::L3_SIZE);
}

/**
 * Calculates round-trip memory latency through a pointer-chasing behavior. Hardware prefetching is
 * disabled in this benchmark to measure the true cost of a cache miss, thus guaranteeing that every
 * iteration takes as long as a cache miss takes for a certain memory hierarchy level fetch.
 * 
 * To interpret results, take a look at the default googlebench "Time" output.
 *
 * This benchmark is imperfect because, aside from L1 cache, the "Time" column will not be exclusive
 * to the specific memory level latency (The memory buffer for L2 will still store data in L1 cache).
 *
 *
 */
static void BM_MemoryLatency(benchmark::State& state) {
    size_t size = state.range(0);
    size_t num_nodes = size / sizeof(Node);

    Node* memory = static_cast<Node*>(std::aligned_alloc(64, size));
    std::vector<size_t> indices(num_nodes);
    std::iota(indices.begin(), indices.end(), 0);

    // Disable prefetch performance gains by scrambling next node fetched.
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(indices.begin(), indices.end(), gen);

    for (size_t i{}; i < num_nodes - 1; ++i) {
	memory[indices[i]].next = std::addressof(memory[indices[i + 1]]);
    }
    memory[indices.back()].next = std::addressof(memory[indices.front()]);
    Node* cur = std::addressof(memory[indices.front()]);


    benchmark::ClobberMemory();
    for (auto _ : state) {
	cur = cur->next;
	benchmark::DoNotOptimize(cur);
    }

    state.SetBytesProcessed(state.iterations() * sizeof(Node));

    std::free(memory);
}

BENCHMARK(BM_MemoryLatency)->Apply(HardwareSpecificArguments);

BENCHMARK_MAIN();

