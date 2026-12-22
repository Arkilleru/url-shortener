#pragma once

#include <userver/server/handlers/http_handler_base.hpp>

#include "storage/link_repository.hpp"

namespace url_shortener::handlers {

class Shortener final : public userver::server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "handler-url-shortener";

    Shortener(const userver::components::ComponentConfig& config,
              const userver::components::ComponentContext& context);

    std::string HandleRequestThrow(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext&) const override;

private:
    storage::LinkRepository links_;
};

} // namespace url_shortener::handlers
