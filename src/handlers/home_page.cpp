#include "home_page.hpp"

#include <generated/app.js.hpp>
#include <generated/index.html.hpp>
#include <generated/styles.css.hpp>
#include <userver/http/content_type.hpp>
#include <userver/server/http/http_status.hpp>

namespace url_shortener::handlers {
namespace {

std::string ServeResource(const userver::server::http::HttpRequest& request,
                          std::string_view resource, std::string_view content_type) {
    request.GetHttpResponse().SetContentType(userver::http::ContentType{content_type});
    return userver::utils::FindResource(resource);
}

} // namespace

std::string HomePage::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {
    return ServeResource(request, "shortener_index", "text/html; charset=utf-8");
}

std::string WebAssets::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {
    const auto& filename = request.GetPathArg("filename");
    if (filename == "styles.css") {
        return ServeResource(request, "shortener_styles", "text/css; charset=utf-8");
    }
    if (filename == "app.js") {
        return ServeResource(request, "shortener_script", "text/javascript; charset=utf-8");
    }
    request.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
    return {};
}

} // namespace url_shortener::handlers
