#include "benchmark/benchmark.h"
#include <cstdlib>
#include <memory>
#include <numeric>
#include <pthread.h>
#include <random>
#include <sched.h>
#include <sys/mman.h>
#include <vector>

// Set the node to fill a cache line to prevent spatial locality gains
struct alignas(64) Node {
    Node* next;
};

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

BENCHMARK(BM_MemoryLatency)->RangeMultiplier(4)->Range(4096, 64 * 1024 * 1024);

BENCHMARK_MAIN();

