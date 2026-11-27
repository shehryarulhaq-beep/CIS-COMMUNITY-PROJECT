#pragma once
#include <string>
#include <vector>
#include "Record.h"
#include "Resource.h"

// Application logic: searching and filtering.
class SearchManager {
public:
    // Search across ANY list of records (partial, case-insensitive match).
    // Empty keyword -> returns an empty result (caller shows a message).
    template <typename T>
    static std::vector<const Record*> searchIn(const std::vector<T>& items,
                                               const std::string& keyword);

    // Filter resources by category ("all" returns everything).
    static std::vector<const Resource*> filterResourcesByCategory(
            const std::vector<Resource>& resources, const std::string& category);
};

// ---- template definition (must live in the header) ----
#include "Utils.h"
template <typename T>
std::vector<const Record*> SearchManager::searchIn(const std::vector<T>& items,
                                                   const std::string& keyword) {
    std::vector<const Record*> results;
    if (!Utils::isNotEmpty(keyword)) return results;
    for (const T& item : items)
        if (Utils::containsIgnoreCase(item.searchText(), keyword))
            results.push_back(&item);
    return results;
}
