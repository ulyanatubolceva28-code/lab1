#pragma once

#include <string>
#include <vector>

class RegionValidator {
public:
    static bool isSupportedRegion(const std::string& region);
    static std::vector<std::string> getSupportedRegions();
};