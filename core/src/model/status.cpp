// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "ohl/model/status.hpp"

namespace ohl {

std::string_view to_string(ReadingStatus status) noexcept {
    switch (status) {
    case ReadingStatus::ok:
        return "ok";
    case ReadingStatus::unavailable:
        return "unavailable";
    case ReadingStatus::permission_denied:
        return "permission_denied";
    case ReadingStatus::timeout:
        return "timeout";
    case ReadingStatus::error:
        return "error";
    }
    return "error";
}

} // namespace ohl
