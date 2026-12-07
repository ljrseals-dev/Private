// Copyright (c) 2026 Lewis James Seals Jr. and Laila Star Seals.
// Lewis Seals Publishing L3C | ljrseals-dev
// SPDX-License-Identifier: MIT
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace five_nines::mining {
class DenseMatrix {
public:
    DenseMatrix(std::size_t rows, std::size_t columns, double value = 0.0)
        : rows_(rows), columns_(columns), values_(rows * columns, value) {
        if (rows == 0 || columns == 0) throw std::invalid_argument("matrix dimensions must be positive");
    }
    [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
    [[nodiscard]] std::size_t columns() const noexcept { return columns_; }
    double& operator()(std::size_t row, std::size_t column) { return values_.at(row * columns_ + column); }
    double operator()(std::size_t row, std::size_t column) const { return values_.at(row * columns_ + column); }
private:
    std::size_t rows_;
    std::size_t columns_;
    std::vector<double> values_;
};

struct NmfResult { DenseMatrix w; DenseMatrix h; };

inline NmfResult factorize_nmf(const DenseMatrix& input, std::size_t rank, std::size_t iterations, unsigned seed = 7) {
    if (rank == 0 || iterations == 0) throw std::invalid_argument("NMF rank and iterations must be positive");
    for (std::size_t i = 0; i < input.rows(); ++i) {
        for (std::size_t j = 0; j < input.columns(); ++j) {
            const double value = input(i, j);
            if (!std::isfinite(value) || value < 0.0) throw std::invalid_argument("NMF input must be finite and non-negative");
        }
    }
    DenseMatrix w(input.rows(), rank), h(rank, input.columns());
    std::mt19937 generator(seed);
    std::uniform_real_distribution<double> initial(0.5, 1.5);
    for (std::size_t i = 0; i < w.rows(); ++i) for (std::size_t a = 0; a < rank; ++a) w(i, a) = initial(generator);
    for (std::size_t a = 0; a < rank; ++a) for (std::size_t j = 0; j < h.columns(); ++j) h(a, j) = initial(generator);

    constexpr double epsilon = 1.0e-12;
    DenseMatrix numerator_h(rank, input.columns()), denominator_h(rank, input.columns());
    DenseMatrix numerator_w(input.rows(), rank), denominator_w(input.rows(), rank);
    for (std::size_t iteration = 0; iteration < iterations; ++iteration) {
        for (std::size_t a = 0; a < rank; ++a) for (std::size_t j = 0; j < input.columns(); ++j) {
            double numerator = 0.0, denominator = 0.0;
            for (std::size_t i = 0; i < input.rows(); ++i) {
                numerator += w(i, a) * input(i, j);
                double projection = 0.0;
                for (std::size_t b = 0; b < rank; ++b) projection += w(i, b) * h(b, j);
                denominator += w(i, a) * projection;
            }
            numerator_h(a, j) = numerator;
            denominator_h(a, j) = std::max(denominator, epsilon);
        }
        for (std::size_t a = 0; a < rank; ++a) for (std::size_t j = 0; j < input.columns(); ++j) h(a, j) *= numerator_h(a, j) / denominator_h(a, j);

        for (std::size_t i = 0; i < input.rows(); ++i) for (std::size_t a = 0; a < rank; ++a) {
            double numerator = 0.0, denominator = 0.0;
            for (std::size_t j = 0; j < input.columns(); ++j) {
                numerator += input(i, j) * h(a, j);
                double projection = 0.0;
                for (std::size_t b = 0; b < rank; ++b) projection += w(i, b) * h(b, j);
                denominator += projection * h(a, j);
            }
            numerator_w(i, a) = numerator;
            denominator_w(i, a) = std::max(denominator, epsilon);
        }
        for (std::size_t i = 0; i < input.rows(); ++i) for (std::size_t a = 0; a < rank; ++a) w(i, a) *= numerator_w(i, a) / denominator_w(i, a);
        for (std::size_t a = 0; a < rank; ++a) {
            double norm = 0.0;
            for (std::size_t i = 0; i < input.rows(); ++i) norm += w(i, a);
            norm = std::max(norm, epsilon);
            for (std::size_t i = 0; i < input.rows(); ++i) w(i, a) /= norm;
            for (std::size_t j = 0; j < input.columns(); ++j) h(a, j) *= norm;
        }
    }
    return {std::move(w), std::move(h)};
}
} // namespace five_nines::mining
