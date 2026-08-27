#pragma once

#include <optional>
#include <string>

namespace utils {
std::optional<long> parse_duration(const std::string &duration);
} // namespace utils
