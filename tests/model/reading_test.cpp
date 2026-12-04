// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <limits>

#include "ohl/model/reading.hpp"

using ohl::Reading;
using ohl::ReadingStatus;
using ohl::SensorId;
using ohl::Unit;

namespace {

SensorId sensor() {
    auto parsed = SensorId::parse("cpu/0/package/temperature");
    REQUIRE(parsed.has_value());
    return *parsed;
}

const Reading::Clock::time_point t0{std::chrono::seconds{42}};

} // namespace

TEST_CASE("Reading::measured stores a finite value", "[model][reading]") {
    const auto r = Reading::measured(sensor(), Unit::celsius, 47.5, t0);
    CHECK(r.status() == ReadingStatus::ok);
    REQUIRE(r.value().has_value());
    CHECK(*r.value() == 47.5);
    CHECK(r.unit() == Unit::celsius);
    CHECK(r.sensor().str() == "cpu/0/package/temperature");
    CHECK(r.timestamp() == t0);
}

TEST_CASE("Reading::measured rejects non-finite values", "[model][reading]") {
    const auto nan =
        Reading::measured(sensor(), Unit::celsius, std::numeric_limits<double>::quiet_NaN(), t0);
    CHECK(nan.status() == ReadingStatus::error);
    CHECK_FALSE(nan.value().has_value());

    const auto inf =
        Reading::measured(sensor(), Unit::watt, std::numeric_limits<double>::infinity(), t0);
    CHECK(inf.status() == ReadingStatus::error);
    CHECK_FALSE(inf.value().has_value());
}

TEST_CASE("Reading::failed never carries a value", "[model][reading]") {
    const auto denied =
        Reading::failed(sensor(), Unit::celsius, ReadingStatus::permission_denied, t0);
    CHECK(denied.status() == ReadingStatus::permission_denied);
    CHECK_FALSE(denied.value().has_value());

    const auto bogus_ok = Reading::failed(sensor(), Unit::celsius, ReadingStatus::ok, t0);
    CHECK(bogus_ok.status() == ReadingStatus::error);
    CHECK_FALSE(bogus_ok.value().has_value());
}
