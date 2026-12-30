# Data Structures and Algorithms in C++

[![C++ checks](https://github.com/Musfiq53062/Data-Structures-and-Algorithms-Cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/Musfiq53062/Data-Structures-and-Algorithms-Cpp/actions/workflows/ci.yml)

A curated, independently refactored educational collection based on data structures and algorithm coursework. Portable C++17, clear interfaces, edge-case handling and automated regression checks. The original course files remain private and unchanged.

## 25 topics across six modules

| Module | Implementations | Source |
|---|---|---|
| Search and sorting | Linear search, binary search, bubble, insertion, selection, merge, quick, counting sort | [sorting.hpp](include/dsa/sorting.hpp) |
| Data structures | Bounded stack, circular queue, linked list, binary search tree | [structures.hpp](include/dsa/structures.hpp) |
| Graphs | BFS, DFS, Dijkstra, topological sorting, Floyd-Warshall | [graphs.hpp](include/dsa/graphs.hpp) |
| Dynamic programming | Fibonacci, 0/1 knapsack, longest common subsequence, matrix-chain cost | [dynamic.hpp](include/dsa/dynamic.hpp) |
| Greedy methods | Fractional knapsack, longest-processing-time scheduling, Huffman prefix codes | [greedy.hpp](include/dsa/greedy.hpp) |
| Matrix | Rectangular transpose | [matrix.hpp](include/dsa/matrix.hpp) |

## Complexity guide

| Method | Time | Extra space |
|---|---:|---:|
| Linear / binary search | O(n) / O(log n) | O(1) |
| Bubble / insertion / selection sort | O(n²) worst case | O(1) |
| Merge sort | O(n log n) | O(n) |
| Quick sort (three-way partition) | O(n log n) average, O(n²) worst | O(log n) call stack |
| Counting sort | O(n + k) | O(k) |
| Stack / circular queue operations | O(1) | O(capacity) storage |
| Linked list / unbalanced BST operations | O(n) / O(h) | O(n) storage |
| BFS / DFS | O(V + E) | O(V) / O(V + E) |
| Dijkstra (lazy binary heap) | O((V + E) log(1 + E)) | O(V + E) |
| Topological sort | O(V + E) | O(V) |
| Floyd-Warshall | O(V³) | O(V²) |
| Fibonacci | O(n) | O(1) |
| 0/1 knapsack | O(n × capacity) | O(capacity) |
| LCS | O(m × n) | O(m × n) |
| Matrix chain | O(n³) | O(n²) |
| Fractional knapsack | O(n log n) | O(n) |
| LPT scheduling | O(n log n + n log p + p log p) | O(n + p) |
| Huffman code tree | O(k log k) | O(k) tree plus output codes |
| Transpose | O(rows × columns) | O(rows × columns) |

Here n is input size, k is key range or alphabet size as appropriate, h is tree height, and p is processor count.

## Run and explore

Requires a C++17 compiler and GNU Make (Linux/macOS or a compatible Windows terminal).

```sh
git clone https://github.com/Musfiq53062/Data-Structures-and-Algorithms-Cpp.git
cd Data-Structures-and-Algorithms-Cpp
make demo
make test
make sanitize
```

A small example using the reusable interfaces:

```cpp
#include "dsa/sorting.hpp"
#include "dsa/graphs.hpp"

dsa::Array values{5, 1, -2, 5};
dsa::merge_sort(values);
auto index = dsa::binary_search(values, 5); // first match

dsa::Graph graph(3);
graph.add_edge(0, 1, 0);
graph.add_edge(1, 2, 7);
auto paths = dsa::dijkstra(graph, 0); // distance[2] = 7
```

Use `make CXX=clang++ test` to select Clang. The sanitizer target runs AddressSanitizer and UndefinedBehaviorSanitizer with a compatible Linux compiler.

## Engineering decisions

- Standard containers and smart-pointer ownership; no compiler-specific variable-length arrays.
- Optional search results and queue/stack removals distinguish valid zero from missing values.
- Checked graph endpoints, zero-weight edges, cycle detection and overflow safeguards.
- Test comparisons against independent implementations and standard-library results.
- No course handouts, personal data, credentials or generated binaries are published.

See the [coursework review and limitations](docs/COURSEWORK_REVIEW.md) for the improvements and scope.

**Maintained by Md. Musfiqur Rahman** · [Portfolio](https://musfiq53062.github.io/Portfolio/)
