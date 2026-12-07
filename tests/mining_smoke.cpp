// Copyright (c) 2026 Lewis James Seals Jr. and Laila Star Seals.
// Lewis Seals Publishing L3C | ljrseals-dev
// SPDX-License-Identifier: MIT
#include <stdexcept>
#include <cmath>
#include <iostream>
#include <vector>

#include "five_nines/mining/adaboost.hpp"
#include "five_nines/mining/knn.hpp"
#include "five_nines/mining/nmf.hpp"
#include "five_nines/mining/random_forest.hpp"
#include "five_nines/mining/rprop.hpp"

static void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

int main() {
    using five_nines::mining::KNearestNeighbors;
    KNearestNeighbors knn;
    knn.fit({{0.0, 0.0}, {0.1, 0.0}, {1.0, 1.0}, {0.9, 1.0}}, {0, 0, 1, 1});
    require(knn.predict({0.05, 0.0}, 3) == 0, "KNN classification");

    std::vector<double> parameters{1.0};
    five_nines::mining::RpropOptimizer rprop(1);
    rprop.update(parameters, {1.0});
    require(parameters[0] < 1.0, "RPROP first update");
    const double after_first = parameters[0];
    rprop.update(parameters, {1.0});
    require(parameters[0] < after_first, "RPROP second update");

    five_nines::mining::AdaBoostStumps boost;
    boost.fit({{-2.0}, {-1.0}, {1.0}, {2.0}}, {-1, -1, 1, 1}, 10);
    require(boost.predict({-1.5}) == -1, "AdaBoost negative class");
    require(boost.predict({1.5}) == 1, "AdaBoost positive class");

    five_nines::mining::DenseMatrix input(2, 2);
    input(0, 0) = 1.0; input(0, 1) = 0.0;
    input(1, 0) = 0.0; input(1, 1) = 1.0;
    const auto factors = five_nines::mining::factorize_nmf(input, 2, 30, 7);
    require(factors.w.rows() == 2 && factors.w.columns() == 2, "NMF W dimensions");
    require(factors.h.rows() == 2 && factors.h.columns() == 2, "NMF H dimensions");
    for (std::size_t i = 0; i < factors.w.rows(); ++i) for (std::size_t j = 0; j < factors.w.columns(); ++j) require(std::isfinite(factors.w(i, j)) && factors.w(i, j) >= 0.0, "NMF W values");

    five_nines::mining::RandomForestClassifier forest({31, 6, 1, 0, 11});
    const std::vector<std::vector<double>> x{{-2,-2},{-2,-1},{-1,-2},{-1,-1},{1,1},{1,2},{2,1},{2,2}};
    const std::vector<int> y{-1,-1,-1,-1,1,1,1,1};
    forest.fit(x, y);
    std::size_t correct = 0;
    for (std::size_t i = 0; i < x.size(); ++i) if (forest.predict(x[i]) == y[i]) ++correct;
    require(correct >= 6, "random forest training classification");

    std::cout << "Five-Nines mining smoke tests passed\n";
    return 0;
}
