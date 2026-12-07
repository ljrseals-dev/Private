# Five-Nines

Five-Nines is the repository for a reproducible, local-first mining and learning pipeline. This initial implementation provides a small C++20 algorithm library with deterministic, testable entry points; it does not bundle third-party training corpora or claim parity with upstream research code.

## Mining components

- K-nearest-neighbor classification (`knn.hpp`)
- Resilient backpropagation parameter updates (`rprop.hpp`)
- AdaBoost with decision stumps (`adaboost.hpp`)
- Non-negative matrix factorization (`nmf.hpp`)
- Random-forest classification (`random_forest.hpp`)

The implementations are clean-room C++20 code. They are not copied from the upstream MATLAB or Hadoop repositories listed in `docs/MINING_PROVENANCE.md`.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Only a C++20 compiler and CMake 3.20 or newer are required. No network access is needed to configure, build, or run the smoke tests.

## Status

This is an initial algorithm and build foundation. It is not a validated reproduction of the original research exercises. Dataset ingestion, corpus indexing, evaluation protocols, and comparison against reference results remain separate work items. Do not treat smoke-test success as research validation.
