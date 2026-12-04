// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace ohl {

enum class Unit : std::uint8_t {
    none,
    celsius,
    percent,
    megahertz,
    watt,
    volt,
    ampere,
    joule,
    byte,
    bytes_per_second,
    rpm,
};

inline constexpr int max_format_precision = 6;

/// Display symbol, e.g. "MHz". Empty for Unit::none.
[[nodiscard]] std::string_view symbol(Unit unit) noexcept;

/// Stable machine-readable name, e.g. "megahertz".
[[nodiscard]] std::string_view to_string(Unit unit) noexcept;

/// Formats a value for display, e.g. "45.0 °C" or "1.5 GiB".
/// Non-finite values format as "n/a". Precision is clamped to [0, max_format_precision].
/// Byte units use IEC prefixes (KiB, MiB, ...) and show whole bytes below 1 KiB.
[[nodiscard]] std::string format_value(double value, Unit unit, int precision = 1);

} // namespace ohl
