# Copyright (c) 2026 Lewis James Seals Jr. and Laila Star Seals.
# Lewis Seals Publishing L3C | ljrseals-dev
# SPDX-License-Identifier: MIT
BUILD_DIR ?= build
CXX ?= c++

.PHONY: all configure build test headers clean
all: test headers

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release

build: configure
	cmake --build $(BUILD_DIR) --parallel

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

headers:
	@set -eu; for header in include/five_nines/mining/*.hpp; do \
	  printf '#include "%s"\nint main() { return 0; }\n' "$${header#include/}" | \
	  $(CXX) -std=c++20 -Wall -Wextra -Wpedantic -Werror -Iinclude -x c++ -fsyntax-only -; \
	  printf 'PASS standalone: %s\n' "$$header"; \
	done

clean:
	rm -rf $(BUILD_DIR)
