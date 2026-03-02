#include "benchmark/benchmark.h"
#include "cache_config.hpp"

namespace config {
    /**
     * Sets the cache sizes to test against for hardware specific results.
     *
     * Must run scripts/generate_cache_config.py to generate cache_config.hpp
     * to prevent static_assert failures.
     */
    static void HardwareSpecificArguments(benchmark::Benchmark* b) {
	static_assert(config::L1D_SIZE > 0, "L1D size cannot be 0");
	static_assert(config::L2_SIZE > 0, "L2 size cannot be 0");
	static_assert(config::L3_SIZE > 0, "L3 size cannot be 0");
	static_assert(config::MEM_SIZE > 0, "MEM size cannot be 0");

	b->Arg(config::L1D_SIZE);
	b->Arg(config::L2_SIZE);
	b->Arg(config::L3_SIZE);
	b->Arg(config::MEM_SIZE);
    }
}

