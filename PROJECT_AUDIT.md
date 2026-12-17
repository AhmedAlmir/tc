# Delivery audit against Algorithms Course Project

## Implemented in this package
- C++17 CSR graph loading/cleaning and original node-/edge-iterator baselines.
- Forward triangle counting with merge, galloping-style binary search, bitmap, and hybrid kernels.
- Five vertex orderings: input ID, seeded random, degree ascending/descending, and degeneracy order.
- Heap-based and linear-time bucket-based k-core decomposition.
- Brute-force correctness reference and expanded tests: **6,382 checks, 0 failures** on the local build in this delivery environment.
- One-command local synthetic benchmark workflow with 16 deterministic graphs, one warm-up plus five measured repetitions, medians, orientation/count/total times, scaling plots, and paired Wilcoxon/Holm analysis where SciPy is available.

## Still required before honest final submission
The course handout explicitly prohibits fabricated results. The starter ZIP did not contain the raw real-graph data, experiment logs, GAP/NetworKit harness, pinned dependency commits, or plotting/statistics scripts that would substantiate the supplied paper's real-graph claims. Therefore this delivery does **not** claim to reproduce the paper's 26-real-graph results or its GAP/NetworKit speedups.

1. Run the same harness on the documented real graphs and preserve raw CSV/logs.
2. Install and benchmark GAP tc and NetworKit fairly on the same machine/compiler/thread count; record exact versions and commands.
3. The harness exports median and IQR from five measured samples; retain raw samples separately if the final paper needs auditable run-level logs.
4. Verify the training/held-out split and tune only on training instances.
5. Recompute all Wilcoxon/Holm tests on held-out real instances and add performance profiles.
6. Add/verify memory or operation-count measurements; current CSV has timing and graph size/count, but not a second hardware/memory metric.
7. Generate and discuss at least three real-instance case studies, then reconcile every number in the supplied PDF with raw experiment logs.
8. Verify the reference list and citations; add the final author-contributions and AI-use statements based on the team's actual work.
9. Publish the repository and test the one-command reproduction from a clean clone.

## Important discrepancy
The supplied paper claims a 217,923-assertion test suite and comparisons across 50 graphs. The starter ZIP contained a much smaller test suite. The expanded code here currently reports 6,382 checks on the delivered test set. Do not keep the larger claim in the paper unless the team restores and runs the corresponding test suite.
