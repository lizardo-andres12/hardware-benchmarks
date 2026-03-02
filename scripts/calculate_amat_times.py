#!/bin/python3

import json
import os
import sys


def parse_times(benchmarks: list) -> dict[str, float]:
    """Parses decoded json body to figure out the benchmarked average overall memory access 
    times (ns) and returns the times as a dictionary.

    This function assumes result ordering starts with L1 cache and sequentially moves down the
    memory hierarchy.

    Args:
        benchmarks(list): the decoded json string as a list of dicts.

    Returns:
        dict[str, float]: the mapping from memory level to average overall memory access time.
    """
    
    times = {'l1': float(0), 'l2': float(0), 'l3': float(0), 'mem': float(0)}
    l1_data = benchmarks[0]
    times['l1'] = float(l1_data.get('real_time', 0))
    l2_data = benchmarks[1]
    times['l2'] = float(l2_data.get('real_time', 0))
    l3_data = benchmarks[2]
    times['l3'] = float(l3_data.get('real_time', 0))
    mem_data = benchmarks[3]
    times['mem'] = float(mem_data.get('real_time', 0))

    return times


def parse_buffer_sizes(benchmarks: list) -> dict[str, int]:
    """Parses decoded json body to figure out the test buffer size (bytes) from the benchmark name.

    This function assumes result ordering starts with L1 cache and sequentially moves down the
    memory hierarchy.

    Args:
        benchmarks(list): the decoded json string as a list of dicts.

    Returns:
        dict[str, int]: the mapping from memory level to buffer size in bytes.
    """
    
    sizes = {'l1': 0, 'l2': 0, 'l3': 0, 'mem': 0}

    l1_data = benchmarks[0]
    l1_name = l1_data.get('name', '/').split('/')
    sizes['l1'] = int(l1_name[1])

    l2_data = benchmarks[1]
    l2_name = l2_data.get('name', '/').split('/')
    sizes['l2'] = int(l2_name[1])

    l3_data = benchmarks[2]
    l3_name = l3_data.get('name', '/').split('/')
    sizes['l3'] = int(l3_name[1])

    mem_data = benchmarks[3]
    mem_name = mem_data.get('name', '/').split('/')
    sizes['mem'] = int(mem_name[1])

    return sizes


def parse_benchmark_output() -> tuple[dict[str, float], dict[str, int]]:
    """Parses googlebench output json file and gets every benchmark's average overall execution time
    as reported by googlebench.

    Returns:
        dict[str, float]: the benchmark total times (ns).
        dict[str, int]: the benchmark total buffer sizes (bytes).
    """
    filepath = './build/out.json'
    if not os.path.exists(filepath):
        print(f'Failed to read file {filepath}. Does the file exist?')
        sys.exit(1)

    with open(filepath, 'r') as f:
        data = json.loads(''.join(f.readlines()))
        benchmarks = data.get('benchmarks', None)
        if not benchmarks:
            print(f'Failed to get benchmark entries from \'out.json\'. Output may be corrupted or test execution failed.')
            sys.exit(1)

        return parse_times(benchmarks), parse_buffer_sizes(benchmarks)


if __name__ == '__main__':
    times, sizes = parse_benchmark_output()
    
    l1_time = times['l1']
    l1_size = sizes['l1']

    l2_time = times['l2']
    l2_size = sizes['l2']

    l3_time = times['l3']
    l3_size = sizes['l3']

    mem_time = times['mem']
    mem_size = sizes['mem']

    if l1_time <= 0 or l2_time <= 0 or l3_time <= 0 or mem_time <= 0:
        print(f'Failed to parse time outputs from benchmark. Was the out.json file generated correctly?')
        sys.exit(1)

    l2_amat = (l1_size / l2_size * l1_time) + (l2_size - l1_size) / l2_size * l2_time
    l3_amat = (l1_size / l3_size * l1_time) + (l2_size - l1_size) / l3_size * l2_time + (l3_size - l2_size - l1_size) / l3_size * l3_time
    mem_amat = (l1_size / mem_size * l1_time) + (l2_size - l1_size) / mem_size * l2_time + (l3_size - l2_size - l1_size) / mem_size * l3_time + (mem_size - l3_size - l2_size - l1_size) / mem_size * mem_time

    print(f'l1 AMAT: {l1_time}, l2 AMAT: {l2_amat}, l3 AMAT: {l3_amat}, RAM AMAR: {mem_amat}')

