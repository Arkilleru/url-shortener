#pragma once

#include <optional>
#include <string>
#include <string_view>

#include <userver/storages/postgres/cluster.hpp>

namespace url_shortener::storage {

inline constexpr std::string_view kDatabaseComponent = "shortener-database";

class LinkRepository {
public:
    explicit LinkRepository(userver::storages::postgres::ClusterPtr cluster);

    bool TryReserve(std::string_view id, std::string_view url) const;
    std::optional<std::string> Find(std::string_view id) const;

private:
    userver::storages::postgres::ClusterPtr cluster_;
};

} // namespace url_shortener::storage
