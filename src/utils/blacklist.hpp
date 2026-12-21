#pragma once

#include <string_view>

namespace url_shortener::utils {

inline bool IsBannedHostname(std::string_view hostname) {
    constexpr std::string_view kBannedDomains[] = {
        "bit.ly", "tinyurl.com", "t.co", "malware.ru"
    };

    for (const auto domain : kBannedDomains) {
        if (hostname == domain ||
            (hostname.size() > domain.size() && hostname.ends_with(domain) &&
             hostname[hostname.size() - domain.size() - 1] == '.')) {
            return true;
        }
    }
    return false;
}

} // namespace url_shortener::utils
