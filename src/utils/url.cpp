#include "url.hpp"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <system_error>

#include <userver/http/parser/http_request_parse_args.hpp>
#include <userver/http/url.hpp>
#include <userver/utils/ip.hpp>
#include <userver/utils/str_icase.hpp>

namespace url_shortener::utils {
namespace {

constexpr std::size_t kMaxUrlLength = 4096;
constexpr std::string_view kSchemeSeparator = "://";

bool IsValidPortSuffix(std::string_view suffix) {
    if (suffix.empty() || suffix == ":") {
        return true;
    }
    if (suffix.front() != ':') {
        return false;
    }
    suffix.remove_prefix(1);
    std::uint16_t port{};
    const auto* end = suffix.data() + suffix.size();
    const auto result = std::from_chars(suffix.data(), end, port);
    return result.ec == std::errc{} && result.ptr == end;
}

std::optional<std::string> NormalizeDnsHostname(std::string_view host) {
    std::string hostname;
    try {
        hostname = userver::http::parser::UrlDecode(host);
    } catch (const std::runtime_error&) {
        return std::nullopt;
    }

    for (auto& ch : hostname) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch + ('a' - 'A'));
        }
    }
    if (hostname.ends_with('.')) {
        hostname.pop_back();
    }

    constexpr std::string_view kHostnameChars =
        "abcdefghijklmnopqrstuvwxyz0123456789-._";
    if (hostname.empty() || hostname.ends_with('.') ||
        hostname.find_first_not_of(kHostnameChars) != std::string::npos) {
        return std::nullopt;
    }

    return hostname;
}

} // namespace

std::optional<std::string> ParseHttpHostname(std::string_view url) {
    if (url.size() > kMaxUrlLength ||
        std::any_of(url.begin(), url.end(), [](unsigned char ch) {
            return ch <= ' ' || ch == 0x7f || ch == '\\';
        })) {
        return std::nullopt;
    }

    const auto parts = userver::http::DecomposeUrlIntoViews(url);
    const userver::utils::StrIcaseEqual scheme_equal;
    if ((!scheme_equal(parts.scheme, "http") &&
         !scheme_equal(parts.scheme, "https")) || parts.host.empty()) {
        return std::nullopt;
    }

    auto authority = url.substr(parts.scheme.size());
    if (!authority.starts_with(kSchemeSeparator)) {
        return std::nullopt;
    }
    authority.remove_prefix(kSchemeSeparator.size());
    authority = authority.substr(0, authority.find_first_of("/?#"));

    if (authority.find('@') != std::string_view::npos ||
        !authority.starts_with(parts.host) ||
        !IsValidPortSuffix(authority.substr(parts.host.size()))) {
        return std::nullopt;
    }

    if (parts.host.starts_with('[') && parts.host.ends_with(']')) {
        const std::string literal{parts.host.substr(1, parts.host.size() - 2)};
        try {
            const auto address = userver::utils::ip::AddressV6FromString(literal);
            return "[" + userver::utils::ip::AddressV6ToString(address) + "]";
        } catch (const userver::utils::ip::AddressSystemError&) {
            return std::nullopt;
        }
    }

    return NormalizeDnsHostname(parts.host);
}

} // namespace url_shortener::utils
