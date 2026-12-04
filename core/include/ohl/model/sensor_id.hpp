// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include <compare>
#include <cstddef>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace ohl {

/// Stable, hierarchical sensor identifier such as "cpu/0/package/temperature".
///
/// Grammar: one or more segments separated by '/'. Each segment is non-empty,
/// is not "." or "..", and contains only [a-z0-9_.-]. The whole id is at most
/// max_length characters and at most max_depth segments.
class SensorId {
public:
    static constexpr std::size_t max_length = 255;
    static constexpr std::size_t max_depth = 8;

    [[nodiscard]] static std::optional<SensorId> parse(std::string_view text);

    [[nodiscard]] std::string_view str() const noexcept { return text_; }
    [[nodiscard]] std::size_t depth() const noexcept;
    [[nodiscard]] std::vector<std::string_view> segments() const;

    /// True if `prefix` equals this id or is an ancestor of it (segment-wise).
    [[nodiscard]] bool starts_with(const SensorId& prefix) const noexcept;

    friend bool operator==(const SensorId&, const SensorId&) = default;
    friend std::strong_ordering operator<=>(const SensorId&, const SensorId&) = default;

private:
    explicit SensorId(std::string text) : text_(std::move(text)) {}

    std::string text_;
};

} // namespace ohl

template <>
struct std::hash<ohl::SensorId> {
    std::size_t operator()(const ohl::SensorId& id) const noexcept {
        return std::hash<std::string_view>{}(id.str());
    }
};
