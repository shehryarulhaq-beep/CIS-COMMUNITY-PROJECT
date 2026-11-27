#include "SearchManager.h"
#include "Utils.h"

std::vector<const Resource*> SearchManager::filterResourcesByCategory(
        const std::vector<Resource>& resources, const std::string& category) {
    std::vector<const Resource*> results;
    bool all = Utils::toLower(Utils::trim(category)) == "all";
    for (const Resource& r : resources)
        if (all || Utils::toLower(r.getCategory()) == Utils::toLower(Utils::trim(category)))
            results.push_back(&r);
    return results;
}
