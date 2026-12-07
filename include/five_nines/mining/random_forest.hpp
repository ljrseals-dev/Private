// Copyright (c) 2026 Lewis James Seals Jr. and Laila Star Seals.
// Lewis Seals Publishing L3C | ljrseals-dev
// SPDX-License-Identifier: MIT
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <map>
#include <memory>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace five_nines::mining {

class RandomForestClassifier {
public:
    using Sample = std::vector<double>;
    struct Config { std::size_t trees = 25; std::size_t max_depth = 8; std::size_t min_samples = 2; std::size_t features_per_split = 0; unsigned seed = 11; };

    RandomForestClassifier() : RandomForestClassifier(Config{}) {}

    explicit RandomForestClassifier(Config config) : config_(config) {
        if (config_.trees == 0 || config_.max_depth == 0 || config_.min_samples == 0) throw std::invalid_argument("invalid random forest configuration");
    }

    void fit(const std::vector<Sample>& samples, const std::vector<int>& labels) {
        validate(samples, labels);
        samples_ = samples;
        trees_.clear();
        std::mt19937 generator(config_.seed);
        std::uniform_int_distribution<std::size_t> pick(0, samples.size() - 1);
        const std::size_t dimensions = samples.front().size();
        mtry_ = config_.features_per_split == 0 ? std::max<std::size_t>(1, static_cast<std::size_t>(std::sqrt(static_cast<double>(dimensions)))) : config_.features_per_split;
        if (mtry_ > dimensions) throw std::invalid_argument("features_per_split exceeds feature count");
        for (std::size_t tree = 0; tree < config_.trees; ++tree) {
            std::vector<std::size_t> indices(samples.size());
            for (auto& index : indices) index = pick(generator);
            trees_.push_back(build(samples, labels, indices, 0, generator));
        }
    }

    [[nodiscard]] int predict(const Sample& sample) const {
        if (trees_.empty()) throw std::logic_error("random forest has not been fitted");
        if (sample.size() != samples_.front().size()) throw std::invalid_argument("random forest feature dimension mismatch");
        for (double value : sample) if (!std::isfinite(value)) throw std::invalid_argument("random forest features must be finite");
        std::map<int, std::size_t> votes;
        for (const auto& tree : trees_) ++votes[predict_tree(*tree, sample)];
        int winner = votes.begin()->first;
        for (const auto& [label, count] : votes) if (count > votes.at(winner)) winner = label;
        return winner;
    }

private:
    struct Node { bool leaf = true; int label = 0; std::size_t feature = 0; double threshold = 0.0; std::unique_ptr<Node> left; std::unique_ptr<Node> right; };
    using NodePtr = std::unique_ptr<Node>;

    static void validate(const std::vector<Sample>& samples, const std::vector<int>& labels) {
        if (samples.empty() || samples.size() != labels.size() || samples.front().empty()) throw std::invalid_argument("random forest requires non-empty samples and labels");
        const auto dimensions = samples.front().size();
        for (const auto& sample : samples) {
            if (sample.size() != dimensions) throw std::invalid_argument("random forest feature dimension mismatch");
            for (double value : sample) if (!std::isfinite(value)) throw std::invalid_argument("random forest features must be finite");
        }
    }

    static int majority(const std::vector<int>& labels, const std::vector<std::size_t>& indices) {
        std::map<int, std::size_t> counts;
        for (auto index : indices) ++counts[labels[index]];
        int winner = counts.begin()->first;
        for (const auto& [label, count] : counts) if (count > counts.at(winner)) winner = label;
        return winner;
    }

    static double impurity(const std::map<int, std::size_t>& counts, std::size_t total) {
        if (total == 0) return 0.0;
        double sum = 0.0;
        for (const auto& [label, count] : counts) { (void)label; const double p = static_cast<double>(count) / static_cast<double>(total); sum += p * p; }
        return 1.0 - sum;
    }

    NodePtr build(const std::vector<Sample>& samples, const std::vector<int>& labels, const std::vector<std::size_t>& indices, std::size_t depth, std::mt19937& generator) const {
        auto node = std::make_unique<Node>();
        node->label = majority(labels, indices);
        bool pure = true;
        for (auto index : indices) if (labels[index] != node->label) { pure = false; break; }
        if (pure || depth >= config_.max_depth || indices.size() < config_.min_samples * 2) return node;

        std::vector<std::size_t> features(samples.front().size());
        std::iota(features.begin(), features.end(), 0);
        std::shuffle(features.begin(), features.end(), generator);
        features.resize(mtry_);
        std::map<int, std::size_t> parent_counts;
        for (auto index : indices) ++parent_counts[labels[index]];
        const double parent_impurity = impurity(parent_counts, indices.size());
        double best_gain = 0.0, best_threshold = 0.0;
        std::size_t best_feature = 0;
        bool found = false;

        for (auto feature : features) {
            std::vector<std::pair<double, int>> ordered;
            ordered.reserve(indices.size());
            for (auto index : indices) ordered.emplace_back(samples[index][feature], labels[index]);
            std::sort(ordered.begin(), ordered.end());
            std::map<int, std::size_t> left_counts, right_counts = parent_counts;
            for (std::size_t split = 0; split + 1 < ordered.size(); ++split) {
                ++left_counts[ordered[split].second];
                auto it = right_counts.find(ordered[split].second);
                if (--it->second == 0) right_counts.erase(it);
                const std::size_t left_size = split + 1, right_size = ordered.size() - left_size;
                if (left_size < config_.min_samples || right_size < config_.min_samples || ordered[split].first == ordered[split + 1].first) continue;
                const double weighted = (static_cast<double>(left_size) * impurity(left_counts, left_size) + static_cast<double>(right_size) * impurity(right_counts, right_size)) / static_cast<double>(indices.size());
                const double gain = parent_impurity - weighted;
                if (gain > best_gain) { best_gain = gain; best_feature = feature; best_threshold = ordered[split].first + (ordered[split + 1].first - ordered[split].first) / 2.0; found = true; }
            }
        }
        if (!found) return node;
        std::vector<std::size_t> left, right;
        for (auto index : indices) (samples[index][best_feature] <= best_threshold ? left : right).push_back(index);
        if (left.empty() || right.empty()) return node;
        node->leaf = false;
        node->feature = best_feature;
        node->threshold = best_threshold;
        node->left = build(samples, labels, left, depth + 1, generator);
        node->right = build(samples, labels, right, depth + 1, generator);
        return node;
    }

    static int predict_tree(const Node& root, const Sample& sample) {
        const Node* node = &root;
        while (!node->leaf) node = sample[node->feature] <= node->threshold ? node->left.get() : node->right.get();
        return node->label;
    }

    Config config_;
    std::size_t mtry_ = 0;
    std::vector<Sample> samples_;
    std::vector<NodePtr> trees_;
};

} // namespace five_nines::mining
