#include "link_repository.hpp"

#include <utility>

namespace url_shortener::storage {
namespace {

constexpr auto kPrimary = userver::storages::postgres::ClusterHostType::kMaster;

} // namespace

LinkRepository::LinkRepository(userver::storages::postgres::ClusterPtr cluster)
    : cluster_(std::move(cluster)) {}

bool LinkRepository::TryReserve(std::string_view id, std::string_view url) const {
    const auto result = cluster_->Execute(
        kPrimary,
        "INSERT INTO public.short_links (short_id, target_url) VALUES ($1, $2) "
        "ON CONFLICT (short_id) DO NOTHING",
        id, url);
    if (result.RowsAffected() != 0) {
        return true;
    }

    return Find(id) == url;
}

std::optional<std::string> LinkRepository::Find(std::string_view id) const {
    const auto result = cluster_->Execute(
        kPrimary, "SELECT target_url FROM public.short_links WHERE short_id = $1", id);
    if (result.IsEmpty()) {
        return std::nullopt;
    }
    return result.AsSingleRow<std::string>();
}

} // namespace url_shortener::storage
