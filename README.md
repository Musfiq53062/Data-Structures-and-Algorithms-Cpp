# Data Structures and Algorithms in C++

[![C++ checks](https://github.com/Musfiq53062/Data-Structures-and-Algorithms-Cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/Musfiq53062/Data-Structures-and-Algorithms-Cpp/actions/workflows/ci.yml)

A curated, independently refactored educational collection based on data structures and algorithm coursework. Portable C++17, clear interfaces, edge-case handling and automated regression checks. The original course files remain private and unchanged.

## Foundations

- Linear and binary search
- Bubble, insertion, selection, merge, quick and counting sort
- Bounded stack, circular queue, singly linked list and binary search tree

## Run the checks

Requires a C++17 compiler and GNU Make (Linux/macOS or a compatible Windows terminal).

```sh
make test
make sanitize
```

Use `make CXX=clang++ test` to select Clang. The sanitizer target runs AddressSanitizer and UndefinedBehaviorSanitizer on a compatible Linux compiler.

**Maintained by Md. Musfiqur Rahman** · [Portfolio](https://musfiq53062.github.io/Portfolio/)
