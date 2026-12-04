// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include <cstdint>
#include <string_view>

namespace ohl {

/// Outcome of a single sensor read. Only `ok` carries a value.
enum class ReadingStatus : std::uint8_t {
    ok,
    unavailable,
    permission_denied,
    timeout,
    error,
};

[[nodiscard]] std::string_view to_string(ReadingStatus status) noexcept;

} // namespace ohl
