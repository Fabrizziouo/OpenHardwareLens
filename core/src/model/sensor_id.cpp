// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "ohl/model/sensor_id.hpp"

#include <algorithm>

namespace ohl {

namespace {

constexpr char separator = '/';

constexpr bool is_segment_char(char c) noexcept {
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.';
}

bool is_valid_segment(std::string_view segment) noexcept {
    if (segment.empty() || segment == "." || segment == "..") {
        return false;
    }
    return std::ranges::all_of(segment, is_segment_char);
}

} // namespace

std::optional<SensorId> SensorId::parse(std::string_view text) {
    if (text.empty() || text.size() > max_length) {
        return std::nullopt;
    }

    std::size_t depth = 0;
    std::size_t start = 0;
    while (true) {
        const std::size_t slash = text.find(separator, start);
        const std::size_t count =
            slash == std::string_view::npos ? std::string_view::npos : slash - start;
        if (!is_valid_segment(text.substr(start, count))) {
            return std::nullopt;
        }
        if (++depth > max_depth) {
            return std::nullopt;
        }
        if (slash == std::string_view::npos) {
            break;
        }
        start = slash + 1;
    }

    return SensorId{std::string{text}};
}

std::size_t SensorId::depth() const noexcept {
    return static_cast<std::size_t>(std::ranges::count(text_, separator)) + 1;
}

std::vector<std::string_view> SensorId::segments() const {
    std::vector<std::string_view> result;
    result.reserve(depth());

    const std::string_view text = text_;
    std::size_t start = 0;
    while (true) {
        const std::size_t slash = text.find(separator, start);
        if (slash == std::string_view::npos) {
            result.push_back(text.substr(start));
            break;
        }
        result.push_back(text.substr(start, slash - start));
        start = slash + 1;
    }
    return result;
}

bool SensorId::starts_with(const SensorId& prefix) const noexcept {
    const std::string_view text = text_;
    const std::string_view head = prefix.text_;
    if (!text.starts_with(head)) {
        return false;
    }
    return text.size() == head.size() || text[head.size()] == separator;
}

} // namespace ohl
