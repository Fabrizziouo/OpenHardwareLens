// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <catch2/catch_test_macros.hpp>

#include <set>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

#include "ohl/model/sensor_id.hpp"

using ohl::SensorId;

namespace {

SensorId id(std::string_view text) {
    auto parsed = SensorId::parse(text);
    REQUIRE(parsed.has_value());
    return *parsed;
}

std::string join_segments(std::size_t count, std::string_view segment) {
    std::string result;
    for (std::size_t i = 0; i < count; ++i) {
        if (i != 0) {
            result += '/';
        }
        result += segment;
    }
    return result;
}

} // namespace

TEST_CASE("SensorId parses well-formed ids", "[model][sensor_id]") {
    const auto sensor = id("cpu/0/package/temperature");
    CHECK(sensor.str() == "cpu/0/package/temperature");
    CHECK(sensor.depth() == 4);
    CHECK(sensor.segments() == std::vector<std::string_view>{"cpu", "0", "package", "temperature"});

    CHECK(id("gpu").depth() == 1);
    CHECK(SensorId::parse("nvme_0/composite-temp.1").has_value());
}

TEST_CASE("SensorId rejects malformed ids", "[model][sensor_id]") {
    const char* const bad[] = {
        "",       "/",          "cpu/",       "/cpu",   "cpu//0", "CPU/0",
        "cpu/ 0", "cpu/./temp", "cpu/../gpu", "cpu\\0", "cpu/0#", "cpu/\xC3\xA9",
    };
    for (const char* text : bad) {
        INFO("input: \"" << text << '"');
        CHECK_FALSE(SensorId::parse(text).has_value());
    }
}

TEST_CASE("SensorId enforces length and depth limits", "[model][sensor_id]") {
    CHECK(SensorId::parse(std::string(SensorId::max_length, 'a')).has_value());
    CHECK_FALSE(SensorId::parse(std::string(SensorId::max_length + 1, 'a')).has_value());

    CHECK(SensorId::parse(join_segments(SensorId::max_depth, "x")).has_value());
    CHECK_FALSE(SensorId::parse(join_segments(SensorId::max_depth + 1, "x")).has_value());
}

TEST_CASE("SensorId prefix matching is segment-wise", "[model][sensor_id]") {
    const auto package = id("cpu/0/package/temperature");
    CHECK(package.starts_with(id("cpu")));
    CHECK(package.starts_with(id("cpu/0")));
    CHECK(package.starts_with(package));
    CHECK_FALSE(package.starts_with(id("cpu/0/pack")));
    CHECK_FALSE(id("cpu/10/load").starts_with(id("cpu/1")));
    CHECK_FALSE(id("cpu").starts_with(id("cpu/0")));
}

TEST_CASE("SensorId supports ordered and hashed containers", "[model][sensor_id]") {
    const auto a = id("cpu/0");
    const auto b = id("cpu/1");
    CHECK(a == id("cpu/0"));
    CHECK(a != b);
    CHECK(a < b);

    const std::set<SensorId> ordered{b, a, a};
    CHECK(ordered.size() == 2);
    CHECK(ordered.begin()->str() == "cpu/0");

    const std::unordered_set<SensorId> hashed{a, b, id("cpu/0")};
    CHECK(hashed.size() == 2);
}
