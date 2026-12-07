// Copyright (c) 2026 Lewis James Seals Jr. and Laila Star Seals.
// Lewis Seals Publishing L3C | ljrseals-dev
// SPDX-License-Identifier: MIT
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace five_nines::mining {

class KNearestNeighbors {
public:
    using Sample = std::vector<double>;

    void fit(std::vector<Sample> samples, std::vector<int> labels) {
        if (samples.empty() || samples.size() != labels.size()) {
            throw std::invalid_argument("KNN requires equally sized, non-empty samples and labels");
        }
        const auto dimensions = samples.front().size();
        if (dimensions == 0) throw std::invalid_argument("KNN samples must have at least one feature");
        for (const auto& sample : samples) validate_sample(sample, dimensions);
        samples_ = std::move(samples);
        labels_ = std::move(labels);
        dimensions_ = dimensions;
    }

    [[nodiscard]] int predict(const Sample& sample, std::size_t k) const {
        if (samples_.empty()) throw std::logic_error("KNN has not been fitted");
        validate_sample(sample, dimensions_);
        if (k == 0 || k > samples_.size()) throw std::invalid_argument("KNN k is outside the fitted sample range");

        std::vector<std::pair<double, int>> distances;
        distances.reserve(samples_.size());
        for (std::size_t i = 0; i < samples_.size(); ++i) {
            double distance = 0.0;
            for (std::size_t j = 0; j < dimensions_; ++j) {
                const double delta = sample[j] - samples_[i][j];
                distance += delta * delta;
            }
            distances.emplace_back(distance, labels_[i]);
        }
        std::partial_sort(distances.begin(), distances.begin() + static_cast<std::ptrdiff_t>(k), distances.end());
        std::map<int, std::pair<std::size_t, double>> votes;
        for (std::size_t i = 0; i < k; ++i) {
            auto& vote = votes[distances[i].second];
            ++vote.first;
            vote.second += distances[i].first;
        }
        int winner = votes.begin()->first;
        for (const auto& [label, vote] : votes) {
            const auto& best = votes.at(winner);
            if (vote.first > best.first || (vote.first == best.first && vote.second < best.second)) winner = label;
        }
        return winner;
    }

private:
    static void validate_sample(const Sample& sample, std::size_t dimensions) {
        if (sample.size() != dimensions) throw std::invalid_argument("KNN feature dimension mismatch");
        for (double value : sample) if (!std::isfinite(value)) throw std::invalid_argument("KNN features must be finite");
    }

    std::vector<Sample> samples_;
    std::vector<int> labels_;
    std::size_t dimensions_ = 0;
};

} // namespace five_nines::mining
