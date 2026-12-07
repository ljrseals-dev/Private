# Mining provenance and import policy

**Date:** 2026-12-07  
**Destination:** `ljrseals-dev/Five-Nines`  
**Implementation language:** C++20

## Reviewed upstream references

- `andrehacker/fu-pattern-rec` (default branch `master`): 12 pattern-recognition exercise areas. Relevant reference paths include `u07-neural/neural.m`, `u08-rprop/bprop.m`, `u09-adaboost/adaboost.m`, `u10-nmf/nmf.m`, and `u12-randforests/rf.m`.
- `andrehacker/mapred` (default branch `master`): Hadoop/MapReduce and PACT examples. Its `README.md` describes the project as MapReduce jobs for Hadoop and PACT jobs for Stratosphere.
- The mapred repository contains `testdata/books/encyclopaedia-britannica.txt` and `test-hadoop/input-big/encyclopaedia-britannica.txt`; both resolve to the same Git blob (`eeaedce9f1b3d784f23d383786714daf68974931`), 1,945,886 bytes. The source identifies this as Project Gutenberg work #19699; verify the upstream public-domain notice before redistributing a copy.

## License findings

Neither upstream repository exposed a root `LICENSE` file in the inspected tree. `fu-pattern-rec/u10-nmf/license.txt` contains a 2011 three-clause BSD-style notice for that exercise; that notice does not establish a license for the repository as a whole. `mapred` likewise has no root license in the inspected tree. Therefore no upstream source code or binary/data payload is copied into this implementation. The algorithm headers below are independently authored clean-room implementations and carry this repository's MIT SPDX header.

## Implemented components

| Component | Reference area | Current status |
|---|---|---|
| KNN | `fu-pattern-rec/u01-knn/` | Clean-room C++20 implementation; smoke tested |
| Neural / RPROP update primitive | `fu-pattern-rec/u07-neural/`, `u08-rprop/` | RPROP optimizer primitive implemented; full neural network trainer not yet included |
| AdaBoost | `fu-pattern-rec/u09-adaboost/` | Decision-stump AdaBoost implementation; smoke tested |
| NMF | `fu-pattern-rec/u10-nmf/` | Multiplicative-update factorization; smoke tested |
| Random forest | `fu-pattern-rec/u12-randforests/` | CART-style random forest; smoke tested |
| MapReduce | `andrehacker/mapred` | Reference inspected; no Hadoop/PACT code imported because project-wide license is not established |

## Next evidence gates

1. Obtain explicit license evidence for any upstream source selected for direct import.
2. Add dataset acquisition as a separately reviewable, checksum-pinned step; do not silently download corpora during build.
3. Add deterministic train/test splits and algorithm-specific reference fixtures.
4. Compare outputs against documented source results before describing any algorithm as a reproduction.
5. Run broader tests, sanitizers, and compiler matrix before claiming production readiness.
