#include "CumulativeMemoryAllocatedFilter.h"

#include <unordered_map>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CumulativeMemoryAllocatedFilter::apply(nlohmann::json& data) const {
    std::unordered_map<std::string, long long> processToCumulativeMemoryMap;

    for (auto& operation : data["operations"]) {
        // WHAT: Create a new entry for this process if it hasn't been tracked up to now.
        if (processToCumulativeMemoryMap.find(operation["process"]) == processToCumulativeMemoryMap.end()) {
            processToCumulativeMemoryMap[operation["process"]] = 0;
        }

        processToCumulativeMemoryMap[operation["process"]] += operation["memoryAllocated"].get<long long>();

        operation["cumulativeMemoryAllocated"] = processToCumulativeMemoryMap[operation["process"]];
    }
}