// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <catch2/catch_test_macros.hpp>

#include <limits>

#include "ohl/model/unit.hpp"

using ohl::format_value;
using ohl::Unit;

TEST_CASE("Unit symbols and names", "[model][unit]") {
    CHECK(ohl::symbol(Unit::celsius) == "\xC2\xB0"
                                        "C");
    CHECK(ohl::symbol(Unit::megahertz) == "MHz");
    CHECK(ohl::symbol(Unit::none).empty());
    CHECK(ohl::to_string(Unit::bytes_per_second) == "bytes_per_second");
    CHECK(ohl::to_string(Unit::rpm) == "rpm");
}

TEST_CASE("format_value formats scalar units", "[model][unit]") {
    CHECK(format_value(45.04, Unit::celsius) == "45.0 \xC2\xB0"
                                                "C");
    CHECK(format_value(45.04, Unit::celsius, 0) == "45 \xC2\xB0"
                                                   "C");
    CHECK(format_value(12.34, Unit::percent) == "12.3 %");
    CHECK(format_value(4200.0, Unit::megahertz, 0) == "4200 MHz");
    CHECK(format_value(3.0, Unit::none, 2) == "3.00");
    CHECK(format_value(-5.25, Unit::watt, 2) == "-5.25 W");
}

TEST_CASE("format_value clamps precision", "[model][unit]") {
    CHECK(format_value(1.5, Unit::volt, -3) == "2 V");
    CHECK(format_value(1.0, Unit::volt, 99) == "1.000000 V");
}

TEST_CASE("format_value never prints non-finite numbers", "[model][unit]") {
    CHECK(format_value(std::numeric_limits<double>::quiet_NaN(), Unit::celsius) == "n/a");
    CHECK(format_value(std::numeric_limits<double>::infinity(), Unit::watt) == "n/a");
    CHECK(format_value(-std::numeric_limits<double>::infinity(), Unit::byte) == "n/a");
}

TEST_CASE("format_value uses IEC prefixes for bytes", "[model][unit]") {
    CHECK(format_value(0.0, Unit::byte) == "0 B");
    CHECK(format_value(512.0, Unit::byte) == "512 B");
    CHECK(format_value(1023.0, Unit::byte) == "1023 B");
    CHECK(format_value(1024.0, Unit::byte) == "1.0 KiB");
    CHECK(format_value(1536.0, Unit::byte) == "1.5 KiB");
    CHECK(format_value(8.0 * 1024 * 1024 * 1024, Unit::byte) == "8.0 GiB");
    CHECK(format_value(-2048.0, Unit::byte) == "-2.0 KiB");
    CHECK(format_value(3.0 * 1024 * 1024, Unit::bytes_per_second, 2) == "3.00 MiB/s");
}
