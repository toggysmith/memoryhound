#include "IdentifyLauncherProcessFilter.h"

#include <set>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void IdentifyLauncherProcessFilter::apply(nlohmann::json& data) const {
    // Get a list of the processes that were directly tracked.
    std::set<std::string> trackedProcesses;

    for (auto& operation : data["operations"]) {
        trackedProcesses.insert(operation["process"].get<std::string>());
    }

    // Replace any parent process with the word "Memory Hound" if it was not a process being tracked.
    for (auto& operation : data["operations"]) {
        if (!trackedProcesses.count(operation["parentProcess"].get<std::string>())) {
            operation["parentProcess"] = "Memory Hound";
        }
    }
}