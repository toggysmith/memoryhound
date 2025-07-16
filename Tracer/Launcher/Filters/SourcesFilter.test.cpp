#include "doctest/doctest.h"
#include "nlohmann/json.hpp"

#include "SourcesFilter.h"
#include "../Pipeline.h"

TEST_CASE("SourcesFilter") {
    SUBCASE("Confirm all of the sources are found by the filter") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array({
                {{"process", "A"}, {"parentProcess", "X"}, {"executable", "EXE_A"}, {"thread", "123"}},
                {{"process", "A"}, {"parentProcess", "X"}, {"executable", "EXE_A"}, {"thread", "123"}},
                {{"process", "B"}, {"parentProcess", "A"}, {"executable", "EXE_B"}, {"thread", "123"}},
                {{"process", "B"}, {"parentProcess", "A"}, {"executable", "EXE_B"}, {"thread", "23"}},
                {{"process", "C"}, {"parentProcess", "B"}, {"executable", "EXE_C"}, {"thread", "74"}},
            })}
        };

        nlohmann::json desiredJson = {
            {"operations", nlohmann::json::array({
                {{"process", "A"}, {"parentProcess", "X"}, {"executable", "EXE_A"}, {"thread", "123"}},
                {{"process", "A"}, {"parentProcess", "X"}, {"executable", "EXE_A"}, {"thread", "123"}},
                {{"process", "B"}, {"parentProcess", "A"}, {"executable", "EXE_B"}, {"thread", "123"}},
                {{"process", "B"}, {"parentProcess", "A"}, {"executable", "EXE_B"}, {"thread", "23"}},
                {{"process", "C"}, {"parentProcess", "B"}, {"executable", "EXE_C"}, {"thread", "74"}},
            })},
            {"sources", nlohmann::json::array({
                {{"executable", "EXE_A"}, {"parentProcess", "X"}, {"process", "A"}, {"threads", nlohmann::json::array({"123"})}},
                {{"executable", "EXE_B"}, {"parentProcess", "A"}, {"process", "B"}, {"threads", nlohmann::json::array({"123", "23"})}},
                {{"executable", "EXE_C"}, {"parentProcess", "B"}, {"process", "C"}, {"threads", nlohmann::json::array({"74"})}},
            })}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(SourcesFilter());

        CHECK(pipeline.getData() == desiredJson);
    }

    SUBCASE("Confirm that the filter works when there are no operations") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array()}
        };

        nlohmann::json desiredJson = {
            {"operations", nlohmann::json::array()},
            {"sources", nlohmann::json::array()}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(SourcesFilter());

        CHECK(pipeline.getData() == desiredJson);
    }
}