// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <cstddef>
#include <cstdio>
#include <exception>
#include <iostream>
#include <span>
#include <string>
#include <string_view>

#include "ohl/version.hpp"

namespace {

constexpr int exit_ok = 0;
constexpr int exit_failure = 1;
constexpr int exit_usage = 2;

constexpr std::string_view usage = R"(Usage: ohl [--help] [--version]

OpenHardwareLens command-line interface.

Options:
  -h, --help     Show this help and exit.
  -V, --version  Show version information and exit.

Sensor commands (list, watch, record, report) arrive in milestone M1.
See ROADMAP.md for the plan.
)";

void print_version() {
    std::cout << "ohl (OpenHardwareLens) " << ohl::version_string << '\n';
}

int usage_error(std::string_view message) {
    std::cerr << "ohl: " << message << "\nTry 'ohl --help'.\n";
    return exit_usage;
}

int run(std::span<char*> args) {
    if (args.size() < 2) {
        std::cerr << usage;
        return exit_usage;
    }
    if (args.size() > 2) {
        return usage_error("too many arguments");
    }

    const std::string_view arg = args[1];
    if (arg == "-h" || arg == "--help") {
        std::cout << usage;
        return exit_ok;
    }
    if (arg == "-V" || arg == "--version") {
        print_version();
        return exit_ok;
    }
    return usage_error("unknown argument '" + std::string{arg} + "'");
}

} // namespace

int main(int argc, char** argv) {
    try {
        return run(std::span<char*>{argv, static_cast<std::size_t>(argc)});
    } catch (const std::exception& e) {
        // C stdio here: stream insertion could itself throw while handling a fatal error.
        std::fputs("ohl: fatal error: ", stderr);
        std::fputs(e.what(), stderr);
        std::fputs("\n", stderr);
    } catch (...) {
        std::fputs("ohl: fatal error: unknown exception\n", stderr);
    }
    return exit_failure;
}
