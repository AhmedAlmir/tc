# Triangle Counting and k-Core Decomposition — Topic 9

C++17 reference implementation and reproducible *local pilot* benchmark harness for the project. It extends the supplied starter ZIP with forward triangle counting, four intersection kernels, five vertex orders, and linear-time bucket peeling.

## Build and test

Requirements: Linux/WSL, `g++` (C++17), `make`, Python 3.

```bash
make clean all
make test
```

Correctness tests compare node/edge iterators, four forward kernels under five orderings, heap and bucket core numbers against brute-force references on small graphs and deterministic random instances.

## Run experiments

```bash
./scripts/run_all.sh
```

This builds the code, runs correctness tests, creates sixteen deterministic synthetic edge-list instances across four sizes for ER, BA, grid-with-diagonals, and R-MAT, and runs one warm-up plus five timed repetitions per configuration. The benchmark prints CSV rows with separate median and IQR for orientation, counting, and end-to-end milliseconds, graph size, exact triangle count, and degeneracy. Parsing is outside the timed region. Every timed operation gets one warm-up and five measured repetitions. The k-core timings include the full peel call.

To benchmark a real graph, pass a METIS `.graph`, square `.smat`, or whitespace edge-list file:

```bash
./benchmark path/to/graph.edges > results/graph.csv
```

## Implemented methods

- Triangle baselines: node iterator and edge iterator.
- Forward orientation: input ID, seeded random, degree ascending, degree descending, degeneracy removal order.
- Forward kernels: sorted merge, binary-search/galloping-style membership, byte bitmap marking, hybrid threshold.
- k-core: lazy binary heap and Batagelj–Zaveršnik bucket peeling.
- Graph representation: cleaned, undirected CSR with sorted adjacency lists.

## Important scope and academic-integrity note

The supplied paper PDF contains a much larger experimental study and numerical claims (26 real graphs, GAP, NetworKit, 50-graph correctness checks, Wilcoxon/Holm tests, etc.). Those raw data, scripts, pinned repository commits, and full benchmark harness were **not** present in the starter ZIP. This code package does not claim to reproduce those paper numbers. The included synthetic runs are local pilot measurements only; do not present them as the paper's held-out real-graph results. Before submission, the team must run the real-instance suite, install and benchmark GAP/NetworKit fairly, record hardware/compiler/OS, compute IQR and paired Wilcoxon/Holm statistics, generate scaling/ablation plots, and update the paper to match the experiments actually run.

## Paper and course checklist

Use the supplied paper as a draft/reference, but verify every reported claim against raw logs. The course requires an 8–12 page LIPIcs paper, at least 8 related-work papers, fair textbook and established-library baselines, real benchmark graphs, 5+ repetitions with median and spread, two measures, correctness tests, training/held-out tuning, paired significance tests, log-log scaling, ablation, three concrete instance analyses, a one-command reproducibility path, author contributions, AI-use statement, and a 10-minute presentation. The PDF already has the paper structure and related-work section; the reproducibility assets and presentation should be checked against the actual final code/results.

## Output

`results/*.csv` are generated locally by `scripts/run_all.sh`. `data/` and binaries are ignored by git.

See [`PROJECT_AUDIT.md`](PROJECT_AUDIT.md) for an explicit checklist of what this delivery implements and what still needs real-world validation before submission.
