#include "region_validator.h"

#include <unordered_set>
#include <vector>

bool RegionValidator::isSupportedRegion(const std::string& region) {
    static const std::unordered_set<std::string> regions = {
        "Москва",
        "Санкт-Петербург",
        "Казань",
        "Новосибирск",
        "Екатеринбург",
        "Владивосток"
    };

    return regions.find(region) != regions.end();
}

std::vector<std::string> RegionValidator::getSupportedRegions() {
    return {
        "Москва",
        "Санкт-Петербург",
        "Казань",
        "Новосибирск",
        "Екатеринбург",
        "Владивосток"
    };
}