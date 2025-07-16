#include "ChronologicalOrderFilter.h"

#include <algorithm>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ChronologicalOrderFilter::apply(nlohmann::json& data) const {
    auto& operations{ data["operations"] };

    std::sort(operations.begin(), operations.end(), [](const auto& first, const auto& second) {
        return first["timestamp"] < second["timestamp"];
    });
}