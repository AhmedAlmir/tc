// Deterministic synthetic graphs: a fixed seed always gives the same graph.
#pragma once
#include <random>
#include "graph.hpp"

inline Graph gen_complete(vid n) {
    std::vector<Edge> e;
    for (vid i = 0; i < n; ++i)
        for (vid j = i + 1; j < n; ++j) e.push_back({i, j});
    return build_graph(n, e);
}

inline Graph gen_star(vid n) {
    std::vector<Edge> e;
    for (vid i = 1; i < n; ++i) e.push_back({0, i});
    return build_graph(n, e);
}

// Erdos-Renyi style: m random pairs (loops and duplicates are removed).
inline Graph gen_er(vid n, std::size_t m, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::vector<Edge> e(m);
    for (auto& [a, b] : e) { a = rng() % n; b = rng() % n; }
    return build_graph(n, e);
}

// Barabasi-Albert: each new vertex draws k endpoints proportionally to degree.
inline Graph gen_ba(vid n, vid k, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::vector<Edge> e;
    std::vector<vid> ends;
    for (vid i = 0; i <= k; ++i)
        for (vid j = i + 1; j <= k; ++j) {
            e.push_back({i, j});
            ends.push_back(i);
            ends.push_back(j);
        }
    for (vid v = k + 1; v < n; ++v) {
        std::vector<vid> targets;
        for (vid i = 0; i < k; ++i) targets.push_back(ends[rng() % ends.size()]);
        for (vid t : targets) {
            e.push_back({v, t});
            ends.push_back(v);
            ends.push_back(t);
        }
    }
    return build_graph(n, e);
}

// side x side grid with one random diagonal per cell.
inline Graph gen_grid(vid side, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::vector<Edge> e;
    auto id = [side](vid r, vid c) { return r * side + c; };
    for (vid r = 0; r < side; ++r)
        for (vid c = 0; c < side; ++c) {
            if (c + 1 < side) e.push_back({id(r, c), id(r, c + 1)});
            if (r + 1 < side) e.push_back({id(r, c), id(r + 1, c)});
            if (r + 1 < side && c + 1 < side) {
                if (rng() & 1) e.push_back({id(r, c), id(r + 1, c + 1)});
                else e.push_back({id(r, c + 1), id(r + 1, c)});
            }
        }
    return build_graph(side * side, e);
}

// R-MAT with the Graph500 probabilities (0.57, 0.19, 0.19, 0.05).
inline Graph gen_rmat(int scale, int edge_factor, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    const vid n = vid{1} << scale;
    std::vector<Edge> e(static_cast<std::size_t>(n) * edge_factor);
    for (auto& [a, b] : e) {
        a = b = 0;
        for (int bit = 0; bit < scale; ++bit) {
            const double p = static_cast<double>(rng() >> 11) * 0x1.0p-53;
            a = (a << 1) | (p >= 0.76);
            b = (b << 1) | ((p >= 0.57 && p < 0.76) || p >= 0.95);
        }
    }
    return build_graph(n, e);
}
