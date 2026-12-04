// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "ohl/model/unit.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <format>

namespace ohl {

namespace {

constexpr std::string_view not_available = "n/a";

std::string format_bytes(double value, bool per_second, int precision) {
    constexpr std::array<std::string_view, 6> prefixes{"B", "KiB", "MiB", "GiB", "TiB", "PiB"};
    constexpr double step = 1024.0;

    std::size_t index = 0;
    while (std::abs(value) >= step && index + 1 < prefixes.size()) {
        value /= step;
        ++index;
    }

    const int digits = index == 0 ? 0 : precision;
    const std::string_view suffix = per_second ? "/s" : "";
    return std::format("{:.{}f} {}{}", value, digits, prefixes.at(index), suffix);
}

} // namespace

std::string_view symbol(Unit unit) noexcept {
    switch (unit) {
    case Unit::none:
        return "";
    case Unit::celsius:
        return "\xC2\xB0"
               "C";
    case Unit::percent:
        return "%";
    case Unit::megahertz:
        return "MHz";
    case Unit::watt:
        return "W";
    case Unit::volt:
        return "V";
    case Unit::ampere:
        return "A";
    case Unit::joule:
        return "J";
    case Unit::byte:
        return "B";
    case Unit::bytes_per_second:
        return "B/s";
    case Unit::rpm:
        return "RPM";
    }
    return "";
}

std::string_view to_string(Unit unit) noexcept {
    switch (unit) {
    case Unit::none:
        return "none";
    case Unit::celsius:
        return "celsius";
    case Unit::percent:
        return "percent";
    case Unit::megahertz:
        return "megahertz";
    case Unit::watt:
        return "watt";
    case Unit::volt:
        return "volt";
    case Unit::ampere:
        return "ampere";
    case Unit::joule:
        return "joule";
    case Unit::byte:
        return "byte";
    case Unit::bytes_per_second:
        return "bytes_per_second";
    case Unit::rpm:
        return "rpm";
    }
    return "none";
}

std::string format_value(double value, Unit unit, int precision) {
    if (!std::isfinite(value)) {
        return std::string{not_available};
    }
    precision = std::clamp(precision, 0, max_format_precision);

    if (unit == Unit::byte || unit == Unit::bytes_per_second) {
        return format_bytes(value, unit == Unit::bytes_per_second, precision);
    }

    const std::string_view sym = symbol(unit);
    if (sym.empty()) {
        return std::format("{:.{}f}", value, precision);
    }
    return std::format("{:.{}f} {}", value, precision, sym);
}

} // namespace ohl
