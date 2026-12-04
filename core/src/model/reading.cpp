// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "ohl/model/reading.hpp"

#include <cmath>
#include <utility>

namespace ohl {

Reading::Reading(SensorId sensor, Unit unit, ReadingStatus status, std::optional<double> value,
                 Clock::time_point at)
    : sensor_(std::move(sensor)), unit_(unit), status_(status), value_(value), timestamp_(at) {}

Reading Reading::measured(SensorId sensor, Unit unit, double value, Clock::time_point at) {
    if (!std::isfinite(value)) {
        return Reading{std::move(sensor), unit, ReadingStatus::error, std::nullopt, at};
    }
    return Reading{std::move(sensor), unit, ReadingStatus::ok, value, at};
}

Reading Reading::failed(SensorId sensor, Unit unit, ReadingStatus status, Clock::time_point at) {
    const ReadingStatus effective = status == ReadingStatus::ok ? ReadingStatus::error : status;
    return Reading{std::move(sensor), unit, effective, std::nullopt, at};
}

} // namespace ohl
