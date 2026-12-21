#include "shortener.hpp"
#include "../utils/blacklist.hpp"
#include "../utils/url.hpp"

#include <cstddef>
#include <mutex>
#include <shared_mutex>

#include <userver/crypto/hash.hpp>
#include <userver/server/http/http_status.hpp>

namespace url_shortener::handlers {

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
    auto id_length = kInitialIdLength;

    {
      std::unique_lock lock(mutex_);
      for (; id_length <= hash.size(); id_length += kIdLengthIncrement) {
        const auto [it, inserted] =
            storage_.try_emplace(hash.substr(0, id_length), long_url);
        if (inserted || it->second == long_url) {
          break;
        }
      }
    }

    if (id_length > hash.size()) {
      request.SetResponseStatus(
          userver::server::http::HttpStatus::kInternalServerError);
      return "Error: could not allocate a short ID\n";
    }

    return "Shortened: http://localhost:8080/v1/shorten?id=" +
           hash.substr(0, id_length) + "\n";
  }

  const auto& id = request.GetArg("id");
  if (!id.empty()) {
    std::shared_lock lock(mutex_); 
    auto it = storage_.find(id);
    
    if (it != storage_.end()) {
      auto& response = request.GetHttpResponse();
      response.SetStatus(userver::server::http::HttpStatus::kFound);
      response.SetHeader(std::string{"Location"}, it->second);
      return "";
    }
    
    request.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
    return "Error: ID not found\n";
  }

  return "Usage: POST with ?url=... to shorten, GET with ?id=... to redirect\n";
}

} // namespace url_shortener::handlers
