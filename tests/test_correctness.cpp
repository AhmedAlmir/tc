#include <cstdio>
#include <cstdlib>
#include <string>
#include "../src/baselines.hpp"
#include "../src/generators.hpp"
#include "../src/optimized.hpp"
#include "../src/reference.hpp"

static long checks = 0, failures = 0;

static void check(bool ok, const std::string& what) {
    ++checks;
    if (!ok) { ++failures; std::fprintf(stderr, "FAIL: %s\n", what.c_str()); }
}

static void verify(const Graph& g, const std::string& name) {
    const auto t = brute_triangles(g);
    check(triangles_node_iterator(g) == t, name + " node-iterator");
    check(triangles_edge_iterator(g) == t, name + " edge-iterator");
    const auto ref = brute_cores(g);
    const auto got = kcore_heap(g);
    const auto bucket = kcore_bucket(g);
    check(got.core == ref, name + " heap cores");
    check(bucket.core == ref, name + " bucket cores");
    check(got.order.size() == g.n(), name + " heap removal order size");
    check(bucket.order.size() == g.n(), name + " bucket removal order size");
    for (const char* ord : {"id", "random", "degasc", "degdesc", "degeneracy"}) {
        auto f = orient_forward(g, ord);
        check(forward_merge(f) == t, name + std::string(" forward merge ") + ord);
        check(forward_gallop(f) == t, name + std::string(" forward gallop ") + ord);
        check(forward_bitmap(f) == t, name + std::string(" forward bitmap ") + ord);
        check(forward_hybrid(f, 4) == t, name + std::string(" forward hybrid ") + ord);
    }
}

static std::string write_file(const std::string& name, const std::string& text) {
    std::FILE* f = std::fopen(name.c_str(), "w");
    if (!f) std::exit(2);
    std::fputs(text.c_str(), f);
    std::fclose(f);
    return name;
}

int main() {
    // Known answers.
    check(triangles_edge_iterator(gen_complete(10)) == 120, "K10 has C(10,3) triangles");
    check(kcore_heap(gen_complete(10)).degeneracy == 9, "K10 degeneracy");
    check(kcore_bucket(gen_complete(10)).degeneracy == 9, "K10 bucket degeneracy");
    check(triangles_edge_iterator(gen_star(50)) == 0, "star has no triangle");
    check(kcore_heap(gen_star(50)).degeneracy == 1, "star degeneracy");
    check(kcore_bucket(gen_star(50)).degeneracy == 1, "star bucket degeneracy");

    verify(build_graph(0, {}), "empty");
    verify(build_graph(5, {}), "isolated");
    verify(build_graph(4, {{0, 0}, {0, 1}, {1, 0}, {1, 2}, {2, 0}, {2, 0}, {3, 3}}), "dirty");
    verify(gen_complete(10), "K10");
    verify(gen_star(50), "star");
    for (std::uint64_t s = 0; s < 60; ++s) {
        const std::string tag = " seed " + std::to_string(s);
        verify(gen_er(60, 100 + 10 * s, s), "ER" + tag);
        verify(gen_ba(80, 1 + s % 6, s), "BA" + tag);
        verify(gen_grid(3 + s % 7, s), "grid" + tag);
        verify(gen_rmat(6, 2 + s % 8, s), "RMAT" + tag);
    }

    // The three loaders must read the same triangle with a pendant vertex.
    const std::string files[] = {
        write_file("t_tmp.txt", "# c\n10 20\n20 30\n30 10\n30 40\n"),
        write_file("t_tmp.graph", "% c\n4 4\n2 3\n1 3\n1 2 4\n3\n"),
        write_file("t_tmp.smat", "4 4 4\n0 1 1\n1 2 1\n2 0 1\n2 3 1\n")};
    for (const auto& f : files) {
        const Graph g = load_graph(f);
        check(g.n() == 4 && g.m() == 4, f + " size");
        check(triangles_edge_iterator(g) == 1, f + " triangles");
        std::remove(f.c_str());
    }

    std::printf("%ld checks, %ld failures\n", checks, failures);
    return failures ? 1 : 0;
}
