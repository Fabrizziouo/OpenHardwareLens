// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <catch2/catch_test_macros.hpp>

#include "ohl/model/status.hpp"

using ohl::ReadingStatus;

TEST_CASE("ReadingStatus has stable names", "[model][status]") {
    CHECK(ohl::to_string(ReadingStatus::ok) == "ok");
    CHECK(ohl::to_string(ReadingStatus::unavailable) == "unavailable");
    CHECK(ohl::to_string(ReadingStatus::permission_denied) == "permission_denied");
    CHECK(ohl::to_string(ReadingStatus::timeout) == "timeout");
    CHECK(ohl::to_string(ReadingStatus::error) == "error");
}
