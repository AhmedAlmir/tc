// Simple undirected graph in CSR form (32-bit ids, sorted adjacency lists).
#pragma once
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using vid = std::uint32_t;
using Edge = std::pair<vid, vid>;

struct Graph {
    std::vector<vid> off;  // size n+1
    std::vector<vid> adj;  // size 2m

    vid n() const { return off.empty() ? 0 : static_cast<vid>(off.size() - 1); }
    std::size_t m() const { return adj.size() / 2; }
    vid deg(vid v) const { return off[v + 1] - off[v]; }
    const vid* begin(vid v) const { return adj.data() + off[v]; }
    const vid* end(vid v) const { return adj.data() + off[v + 1]; }
    vid max_degree() const {
        vid d = 0;
        for (vid v = 0; v < n(); ++v) d = std::max(d, deg(v));
        return d;
    }
};

// Symmetrises, removes self-loops and duplicate edges. Keeps the vertex order.
inline Graph build_graph(vid n, std::vector<Edge> edges) {
    std::size_t k = 0;
    for (auto [a, b] : edges) {
        if (a >= n || b >= n) throw std::runtime_error("vertex id out of range");
        if (a == b) continue;
        edges[k++] = {std::min(a, b), std::max(a, b)};
    }
    edges.resize(k);
    std::sort(edges.begin(), edges.end());
    edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
    if (edges.size() > std::numeric_limits<vid>::max() / 2)
        throw std::runtime_error("graph too large for 32-bit offsets");

    Graph g;
    g.off.assign(static_cast<std::size_t>(n) + 1, 0);
    for (auto [a, b] : edges) { ++g.off[a + 1]; ++g.off[b + 1]; }
    for (vid v = 0; v < n; ++v) g.off[v + 1] += g.off[v];
    g.adj.resize(2 * edges.size());
    std::vector<vid> pos(g.off.begin(), g.off.end() - 1);
    // Edges are sorted, so every adjacency list is filled in increasing order.
    for (auto [a, b] : edges) { g.adj[pos[a]++] = b; g.adj[pos[b]++] = a; }
    return g;
}

inline bool ends_with(const std::string& s, const std::string& suffix) {
    return s.size() >= suffix.size() &&
           s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

inline bool is_comment(const std::string& line) {
    return !line.empty() && (line[0] == '#' || line[0] == '%');
}

// Formats: METIS (.graph), SMAT (.smat), otherwise a whitespace edge list.
inline Graph load_graph(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open " + path);
    std::string line;
    std::vector<Edge> edges;

    auto next_data_line = [&]() {
        while (std::getline(in, line))
            if (!is_comment(line)) return true;
        return false;
    };

    if (ends_with(path, ".graph")) {
        if (!next_data_line()) throw std::runtime_error("empty METIS file");
        std::istringstream head(line);
        std::uint64_t n = 0, m = 0;
        std::string fmt = "0";
        int ncon = 1;
        head >> n >> m >> fmt >> ncon;
        if (fmt.size() < 3) fmt.insert(0, 3 - fmt.size(), '0');
        const bool vsize = fmt[0] == '1', vweight = fmt[1] == '1', eweight = fmt[2] == '1';
        for (std::uint64_t u = 0; u < n; ++u) {
            if (!next_data_line()) throw std::runtime_error("truncated METIS file");
            std::istringstream ss(line);
            std::string skip;
            if (vsize) ss >> skip;
            if (vweight) for (int i = 0; i < ncon; ++i) ss >> skip;
            std::uint64_t v;
            while (ss >> v) {
                if (v == 0 || v > n) throw std::runtime_error("bad METIS neighbour");
                edges.push_back({static_cast<vid>(u), static_cast<vid>(v - 1)});
                if (eweight) ss >> skip;
            }
        }
        return build_graph(static_cast<vid>(n), std::move(edges));
    }

    if (ends_with(path, ".smat")) {
        if (!next_data_line()) throw std::runtime_error("empty SMAT file");
        std::istringstream head(line);
        std::uint64_t rows = 0, cols = 0, nnz = 0;
        head >> rows >> cols >> nnz;
        if (rows != cols) throw std::runtime_error("SMAT matrix is not square");
        for (std::uint64_t i = 0; i < nnz; ++i) {
            if (!next_data_line()) throw std::runtime_error("truncated SMAT file");
            std::istringstream ss(line);
            std::uint64_t a, b;
            if (!(ss >> a >> b)) throw std::runtime_error("bad SMAT line");
            edges.push_back({static_cast<vid>(a), static_cast<vid>(b)});
        }
        return build_graph(static_cast<vid>(rows), std::move(edges));
    }

    // Edge list: ids may be sparse, so compress them while preserving their order.
    std::vector<std::pair<std::uint64_t, std::uint64_t>> raw;
    std::vector<std::uint64_t> ids;
    while (next_data_line()) {
        std::istringstream ss(line);
        std::uint64_t a, b;
        if (!(ss >> a >> b)) continue;
        raw.push_back({a, b});
        ids.push_back(a);
        ids.push_back(b);
    }
    std::sort(ids.begin(), ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
    auto rank = [&](std::uint64_t x) {
        return static_cast<vid>(std::lower_bound(ids.begin(), ids.end(), x) - ids.begin());
    };
    edges.reserve(raw.size());
    for (auto [a, b] : raw) edges.push_back({rank(a), rank(b)});
    return build_graph(static_cast<vid>(ids.size()), std::move(edges));
}
