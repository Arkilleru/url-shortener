#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace url_shortener::utils {

std::optional<std::string> ParseHttpHostname(std::string_view url);

} // namespace url_shortener::utils
