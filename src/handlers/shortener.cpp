#include "shortener.hpp"
#include "../utils/blacklist.hpp"
#include "../utils/url.hpp"

#include <cstddef>

#include <userver/components/component.hpp>
#include <userver/crypto/hash.hpp>
#include <userver/server/http/http_status.hpp>
#include <userver/storages/postgres/component.hpp>

namespace url_shortener::handlers {

Shortener::Shortener(const userver::components::ComponentConfig& config,
                     const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      links_(context.FindComponent<userver::components::Postgres>(
                        storage::kDatabaseComponent).GetCluster()) {}

std::string Shortener::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {

  if (request.GetMethod() == userver::server::http::HttpMethod::kPost) {
    const auto& long_url = request.GetArg("url");

    if (long_url.empty()) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
        return "Error: argument 'url' is required\n";
    }

    const auto hostname = url_shortener::utils::ParseHttpHostname(long_url);
    if (!hostname) {
      request.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
      return "Error: invalid HTTP or HTTPS URL\n";
    }

    if (url_shortener::utils::IsBannedHostname(*hostname)) {
      request.SetResponseStatus(userver::server::http::HttpStatus::kForbidden);
      return "Error: this domain is blacklisted!\n";
    }

    constexpr std::size_t kInitialIdLength = 6;
    constexpr std::size_t kIdLengthIncrement = 2;
    const auto hash = userver::crypto::hash::Sha256(long_url);
    for (auto id_length = kInitialIdLength; id_length <= hash.size();
         id_length += kIdLengthIncrement) {
      const auto id = hash.substr(0, id_length);
      if (links_.TryReserve(id, long_url)) {
        return "Shortened: http://localhost:8080/v1/shorten?id=" + id + "\n";
      }
    }

    request.SetResponseStatus(
        userver::server::http::HttpStatus::kInternalServerError);
    return "Error: could not allocate a short ID\n";
  }

  const auto& id = request.GetArg("id");
  if (!id.empty()) {
    if (const auto url = links_.Find(id)) {
      auto& response = request.GetHttpResponse();
      response.SetStatus(userver::server::http::HttpStatus::kFound);
      response.SetHeader(std::string{"Location"}, *url);
      return "";
    }

    request.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
    return "Error: ID not found\n";
  }

  return "Usage: POST with ?url=... to shorten, GET with ?id=... to redirect\n";
}

} // namespace url_shortener::handlers
