// Slow but obviously correct references, used only by the tests.
#pragma once
#include "graph.hpp"

// Adjacency-matrix triple loop, O(n^3).
inline std::uint64_t brute_triangles(const Graph& g) {
    const vid n = g.n();
    std::vector<std::vector<char>> a(n, std::vector<char>(n, 0));
    for (vid u = 0; u < n; ++u)
        for (const vid* e = g.begin(u); e != g.end(u); ++e) a[u][*e] = 1;
    std::uint64_t count = 0;
    for (vid i = 0; i < n; ++i)
        for (vid j = i + 1; j < n; ++j) {
            if (!a[i][j]) continue;
            for (vid k = j + 1; k < n; ++k) count += a[i][k] && a[j][k];
        }
    return count;
}

// Definition: v has core >= k if it survives deleting all vertices of degree < k.
inline std::vector<vid> brute_cores(const Graph& g) {
    const vid n = g.n();
    std::vector<vid> core(n, 0);
    std::vector<char> alive(n, 1);
    for (vid k = 1; k <= n; ++k) {
        bool changed = true;
        while (changed) {
            changed = false;
            for (vid v = 0; v < n; ++v) {
                if (!alive[v]) continue;
                vid d = 0;
                for (const vid* e = g.begin(v); e != g.end(v); ++e) d += alive[*e];
                if (d < k) { alive[v] = 0; changed = true; }
            }
        }
        for (vid v = 0; v < n; ++v)
            if (alive[v]) core[v] = k;
    }
    return core;
}
