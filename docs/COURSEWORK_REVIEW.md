# Coursework review and modernization

This portfolio edition consolidates topics found across the original data structures, data structures lab and algorithm lab coursework. It is a new refactoring, not a bulk dump of all exercises, graded reports or team submissions. No original local files were modified.

| Coursework topic | Issue in initial exercises | Revised implementation |
|---|---|---|
| Linear/binary search | A missing value could return index zero | Optional first-match index |
| Array sorting | Fixed buffers, unchecked lengths | Vector-based algorithms; bounded counting sort |
| Stack and queue | Incorrect empty/full logic; queue unused prefix | Explicit capacity, optional removals, circular buffer |
| Linked list and BST | Manual node allocation, incomplete cleanup | RAII ownership, deletion, traversal |
| BFS/DFS | Fixed graph arrays; unchecked indices | Adjacency lists, checked vertices, iterative traversal |
| Dijkstra | Zero weights omitted; integer overflow | Weighted edges with zero weight, checked costs and unreachable state |
| Topological sort | Cycles could be labeled as valid order | Kahn algorithm rejects cycles |
| Floyd-Warshall | Duplicate edges and integer overflow | Minimum parallel edge, explicit unreachable and checked sums |
| DP | Nonstandard variable-length arrays, fixed DP bounds | Portable storage, size limits and overflow checks |
| Huffman | Empty alphabet crash, single-symbol issue, leaked nodes | Deterministic prefix codes with owned nodes |
| Fractional knapsack | Division by zero; order of items lost | Validate finite positive weight; original-index fractions |
| Job scheduling | Displayed load from heap top instead of each processor | Verified per-processor assignments and loads |

This repository uses newly written, generic algorithms and synthetic examples. Course handouts, assessment prompts, student identifiers, binaries and personal records are excluded.

## Verification and limitations

The test suite includes deterministic examples, randomized sorting vs the standard library, cross-checks between Dijkstra and Floyd-Warshall, brute-force knapsack comparison, and data-structure invariants. CI runs GCC and Clang with warnings as errors, AddressSanitizer and UndefinedBehaviorSanitizer.

This is an educational implementation, not a competitive-programming benchmark or industrial library. Binary search assumes sorted data; BST operations are unbalanced and recursive traversals use up to tree height stack space. Floyd-Warshall flags negative cycles; its distances must not be treated as valid shortest paths when the flag is set. Weighted calculations conservatively reject overflowing intermediate results. Input sizes are deliberately capped for memory-heavy algorithms. LPT scheduling is a heuristic, not an optimal scheduler.
