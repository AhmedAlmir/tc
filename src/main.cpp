// Usage: ./graphstats <graph file>   (a sanity tool, not the benchmark harness)
#include <cstdio>
#include <exception>
#include "baselines.hpp"

int main(int argc, char** argv) {
    if (argc != 2) { std::fprintf(stderr, "usage: %s <graph>\n", argv[0]); return 2; }
    try {
        const Graph g = load_graph(argv[1]);
        const auto cores = kcore_heap(g);
        std::printf("n=%u m=%zu max_degree=%u degeneracy=%u triangles=%llu\n",
                    g.n(), g.m(), g.max_degree(), cores.degeneracy,
                    static_cast<unsigned long long>(triangles_edge_iterator(g)));
    } catch (const std::exception& e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
}
