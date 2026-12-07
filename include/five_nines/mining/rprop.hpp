// Copyright (c) 2026 Lewis James Seals Jr. and Laila Star Seals.
// Lewis Seals Publishing L3C | ljrseals-dev
// SPDX-License-Identifier: MIT
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace five_nines::mining {

struct RpropConfig {
    double increase = 1.2;
    double decrease = 0.5;
    double initial_step = 0.1;
    double minimum_step = 1.0e-6;
    double maximum_step = 50.0;
};

class RpropOptimizer {
public:
    explicit RpropOptimizer(std::size_t parameter_count, RpropConfig config = {})
        : config_(config), steps_(parameter_count, config.initial_step), previous_gradient_(parameter_count, 0.0) {
        if (parameter_count == 0 || !(config.increase > 1.0) || !(config.decrease > 0.0 && config.decrease < 1.0) ||
            !(config.minimum_step > 0.0) || config.maximum_step < config.minimum_step ||
            config.initial_step < config.minimum_step || config.initial_step > config.maximum_step) {
            throw std::invalid_argument("invalid RPROP dimensions or step configuration");
        }
    }

    void update(std::vector<double>& parameters, const std::vector<double>& gradient) {
        if (parameters.size() != steps_.size() || gradient.size() != steps_.size()) {
            throw std::invalid_argument("RPROP parameter and gradient dimensions must match");
        }
        for (std::size_t i = 0; i < steps_.size(); ++i) {
            if (!std::isfinite(parameters[i]) || !std::isfinite(gradient[i])) {
                throw std::invalid_argument("RPROP values must be finite");
            }
            const double product = gradient[i] * previous_gradient_[i];
            if (product > 0.0) {
                steps_[i] = std::min(steps_[i] * config_.increase, config_.maximum_step);
                parameters[i] -= std::copysign(steps_[i], gradient[i]);
                previous_gradient_[i] = gradient[i];
            } else if (product < 0.0) {
                steps_[i] = std::max(steps_[i] * config_.decrease, config_.minimum_step);
                previous_gradient_[i] = 0.0;
            } else {
                parameters[i] -= std::copysign(steps_[i], gradient[i]);
                previous_gradient_[i] = gradient[i];
            }
        }
    }

    [[nodiscard]] const std::vector<double>& step_sizes() const noexcept { return steps_; }

private:
    RpropConfig config_;
    std::vector<double> steps_;
    std::vector<double> previous_gradient_;
};

} // namespace five_nines::mining
