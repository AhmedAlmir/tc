// Textbook baselines: node-iterator, edge-iterator and heap-based core peeling.
#pragma once
#include <functional>
#include <queue>
#include "graph.hpp"

// For every v, test each pair u < w of larger neighbours for adjacency.
// Cost O(sum_v d(v)^2 log Delta).
inline std::uint64_t triangles_node_iterator(const Graph& g) {
    std::uint64_t count = 0;
    for (vid v = 0; v < g.n(); ++v) {
        const vid* first = std::upper_bound(g.begin(v), g.end(v), v);
        for (const vid* u = first; u != g.end(v); ++u)
            for (const vid* w = u + 1; w < g.end(v); ++w)
                count += std::binary_search(g.begin(*u), g.end(*u), *w);
    }
    return count;
}

// Intersect N(u) and N(v) for every edge; each triangle is seen three times.
// Cost O(sum_{uv} (d(u) + d(v))).
inline std::uint64_t triangles_edge_iterator(const Graph& g) {
    std::uint64_t count = 0;
    for (vid u = 0; u < g.n(); ++u) {
        for (const vid* e = std::upper_bound(g.begin(u), g.end(u), u); e != g.end(u); ++e) {
            const vid v = *e;
            const vid *a = g.begin(u), *b = g.begin(v);
            while (a != g.end(u) && b != g.end(v)) {
                if (*a < *b) ++a;
                else if (*b < *a) ++b;
                else { ++count; ++a; ++b; }
            }
        }
    }
    return count / 3;
}

struct CoreResult {
    std::vector<vid> core;   // core number of each vertex
    std::vector<vid> order;  // removal (degeneracy) order
    vid degeneracy = 0;
};

// Repeatedly remove a minimum-degree vertex, using a lazy-deletion binary heap.
// Cost O((n + m) log n).
inline CoreResult kcore_heap(const Graph& g) {
    const vid n = g.n();
    CoreResult r;
    r.core.assign(n, 0);
    r.order.reserve(n);
    std::vector<vid> d(n);
    std::vector<char> removed(n, 0);
    using Item = std::pair<vid, vid>;  // (degree, vertex)
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> heap;
    for (vid v = 0; v < n; ++v) { d[v] = g.deg(v); heap.push({d[v], v}); }
    while (!heap.empty()) {
        const auto [du, u] = heap.top();
        heap.pop();
        if (removed[u] || du != d[u]) continue;  // stale entry
        removed[u] = 1;
        r.degeneracy = std::max(r.degeneracy, du);
        r.core[u] = r.degeneracy;
        r.order.push_back(u);
        for (const vid* e = g.begin(u); e != g.end(u); ++e)
            if (!removed[*e]) heap.push({--d[*e], *e});
    }
    return r;
}
