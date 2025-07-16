#include "doctest/doctest.h"
#include "nlohmann/json.hpp"

#include "IdentifyLauncherProcessFilter.h"
#include "../Pipeline.h"

TEST_CASE("IdentifyLauncherProcessFilter") {
    SUBCASE("Confirm the filter correctly identifies the launcher process") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array({
                {{"process", "A"}, {"parentProcess", "X"}},
                {{"process", "B"}, {"parentProcess", "A"}},
                {{"process", "C"}, {"parentProcess", "B"}},
            })}
        };

        nlohmann::json desiredJson = {
            {"operations", nlohmann::json::array({
                {{"process", "A"}, {"parentProcess", "Memory Hound"}},
                {{"process", "B"}, {"parentProcess", "A"}},
                {{"process", "C"}, {"parentProcess", "B"}},
            })}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(IdentifyLauncherProcessFilter());

        CHECK(pipeline.getData() == desiredJson);
    }

    SUBCASE("Confirm that the filter works when there are no operations") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array()}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(IdentifyLauncherProcessFilter());

        CHECK(pipeline.getData() == traceJson);
    }
}