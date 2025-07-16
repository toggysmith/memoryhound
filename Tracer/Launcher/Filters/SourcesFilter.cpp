#include "SourcesFilter.h"

#include <algorithm>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SourcesFilter::apply(nlohmann::json& data) const {
    data["sources"] = nlohmann::json::array();
    auto& operations{ data["operations"] };

    for (auto& operation : operations) {
        // Add the process and executable if not already in the sources.
        bool isProcessInSources{ false };

        for (auto& source : data["sources"]) {
            if (source["process"] == operation["process"]) {
                isProcessInSources = true;
            }
        }

        if (!isProcessInSources) {
            data["sources"].push_back(nlohmann::json::object({
                {"process", operation["process"]},
                {"executable", operation["executable"]},
                {"threads", nlohmann::json::array()},
                {"parentProcess", operation["parentProcess"]},
            }));
        }

        // Add the thread if not already in the info about the source.
        for (auto& source : data["sources"]) {
            if (source["process"] == operation["process"]) {
                bool isThreadInThreads{ false };

                for (auto& thread : source["threads"]) {
                    if (thread == operation["thread"]) {
                        isThreadInThreads = true;
                    }
                }

                if (!isThreadInThreads) {
                    source["threads"].push_back(operation["thread"]);
                }
            }
        }
    }
}