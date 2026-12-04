// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include <chrono>
#include <optional>

#include "ohl/model/sensor_id.hpp"
#include "ohl/model/status.hpp"
#include "ohl/model/unit.hpp"

namespace ohl {

/// One sample of one sensor.
///
/// Invariant: status() == ReadingStatus::ok exactly when value() holds a finite number.
/// A failed or missing read never masquerades as 0.
class Reading {
public:
    using Clock = std::chrono::steady_clock;

    /// A successful measurement. A non-finite value yields status `error` and no value.
    [[nodiscard]] static Reading measured(SensorId sensor, Unit unit, double value,
                                          Clock::time_point at);

    /// A read that produced no value. Passing `ok` is coerced to `error`.
    [[nodiscard]] static Reading failed(SensorId sensor, Unit unit, ReadingStatus status,
                                        Clock::time_point at);

    [[nodiscard]] const SensorId& sensor() const noexcept { return sensor_; }
    [[nodiscard]] Unit unit() const noexcept { return unit_; }
    [[nodiscard]] ReadingStatus status() const noexcept { return status_; }
    [[nodiscard]] std::optional<double> value() const noexcept { return value_; }
    [[nodiscard]] Clock::time_point timestamp() const noexcept { return timestamp_; }

private:
    Reading(SensorId sensor, Unit unit, ReadingStatus status, std::optional<double> value,
            Clock::time_point at);

    SensorId sensor_;
    Unit unit_;
    ReadingStatus status_;
    std::optional<double> value_;
    Clock::time_point timestamp_;
};

} // namespace ohl
