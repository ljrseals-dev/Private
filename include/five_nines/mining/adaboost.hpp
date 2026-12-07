// Copyright (c) 2026 Lewis James Seals Jr. and Laila Star Seals.
// Lewis Seals Publishing L3C | ljrseals-dev
// SPDX-License-Identifier: MIT
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace five_nines::mining {

class AdaBoostStumps {
public:
    using Sample = std::vector<double>;

    void fit(const std::vector<Sample>& samples, const std::vector<int>& labels, std::size_t rounds) {
        validate(samples, labels);
        if (rounds == 0) throw std::invalid_argument("AdaBoost rounds must be positive");
        stumps_.clear();
        const std::size_t n = samples.size();
        const std::size_t dimensions = samples.front().size();
        std::vector<double> weights(n, 1.0 / static_cast<double>(n));
        constexpr double epsilon = 1.0e-12;

        for (std::size_t round = 0; round < rounds; ++round) {
            double best_error = std::numeric_limits<double>::infinity();
            Stump best{};
            for (std::size_t feature = 0; feature < dimensions; ++feature) {
                std::vector<double> values;
                values.reserve(n);
                for (const auto& sample : samples) values.push_back(sample[feature]);
                std::sort(values.begin(), values.end());
                values.erase(std::unique(values.begin(), values.end()), values.end());
                std::vector<double> thresholds;
                if (values.size() == 1) thresholds.push_back(values.front());
                else for (std::size_t i = 1; i < values.size(); ++i) thresholds.push_back(values[i - 1] + (values[i] - values[i - 1]) / 2.0);
                for (double threshold : thresholds) {
                    for (int polarity : {-1, 1}) {
                        double error = 0.0;
                        for (std::size_t i = 0; i < n; ++i) {
                            const int prediction = (samples[i][feature] <= threshold ? 1 : -1) * polarity;
                            if (prediction != labels[i]) error += weights[i];
                        }
                        if (error < best_error) {
                            best_error = error;
                            best = {feature, threshold, polarity, 0.0};
                        }
                    }
                }
            }
            if (!std::isfinite(best_error) || best_error >= 0.5 - epsilon) break;
            const double bounded_error = std::clamp(best_error, epsilon, 1.0 - epsilon);
            best.alpha = 0.5 * std::log((1.0 - bounded_error) / bounded_error);
            stumps_.push_back(best);
            double total = 0.0;
            for (std::size_t i = 0; i < n; ++i) {
                const int prediction = predict_stump(best, samples[i]);
                weights[i] *= std::exp(-best.alpha * static_cast<double>(labels[i] * prediction));
                total += weights[i];
            }
            if (!(total > 0.0) || !std::isfinite(total)) throw std::runtime_error("AdaBoost weight normalization failed");
            for (double& weight : weights) weight /= total;
            if (best_error <= epsilon) break;
        }
        if (stumps_.empty()) throw std::runtime_error("AdaBoost could not find a weak learner better than chance");
    }

    [[nodiscard]] int predict(const Sample& sample) const {
        if (stumps_.empty()) throw std::logic_error("AdaBoost has not been fitted");
        double score = 0.0;
        for (const auto& stump : stumps_) {
            if (stump.feature >= sample.size() || !std::isfinite(sample[stump.feature])) throw std::invalid_argument("invalid AdaBoost prediction sample");
            score += stump.alpha * predict_stump(stump, sample);
        }
        return score >= 0.0 ? 1 : -1;
    }

    [[nodiscard]] std::size_t learner_count() const noexcept { return stumps_.size(); }

private:
    struct Stump { std::size_t feature; double threshold; int polarity; double alpha; };

    static int predict_stump(const Stump& stump, const Sample& sample) {
        return (sample[stump.feature] <= stump.threshold ? 1 : -1) * stump.polarity;
    }

    static void validate(const std::vector<Sample>& samples, const std::vector<int>& labels) {
        if (samples.empty() || samples.size() != labels.size() || samples.front().empty()) throw std::invalid_argument("AdaBoost requires non-empty, dimensionally valid samples and labels");
        const auto dimensions = samples.front().size();
        for (std::size_t i = 0; i < samples.size(); ++i) {
            if (samples[i].size() != dimensions) throw std::invalid_argument("AdaBoost feature dimension mismatch");
            if (labels[i] != -1 && labels[i] != 1) throw std::invalid_argument("AdaBoost labels must be -1 or +1");
            for (double value : samples[i]) if (!std::isfinite(value)) throw std::invalid_argument("AdaBoost features must be finite");
        }
    }

    std::vector<Stump> stumps_;
};

} // namespace five_nines::mining
