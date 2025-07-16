#include "doctest/doctest.h"
#include "nlohmann/json.hpp"

#include "MemoryAllocatedFilter.h"
#include "../Pipeline.h"

TEST_CASE("MemoryAllocatedFilter") {
    SUBCASE("Confirm that the filter calculates the right amount of memory allocated for each possible operation") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array({
                {{"type", "malloc"}, {"parametersAndReturnValue", nlohmann::json::array({"20", "0x1"})}},
                {{"type", "free"}, {"parametersAndReturnValue", nlohmann::json::array({"0x1"})}},
                {{"type", "calloc"}, {"parametersAndReturnValue", nlohmann::json::array({"5", "6", "0x2"})}},
                {{"type", "free"}, {"parametersAndReturnValue", nlohmann::json::array({"0x2"})}},
                {{"type", "malloc"}, {"parametersAndReturnValue", nlohmann::json::array({"40", "0x3"})}},
                {{"type", "realloc"}, {"parametersAndReturnValue", nlohmann::json::array({"0x3", "20", "0x4"})}},
                {{"type", "realloc"}, {"parametersAndReturnValue", nlohmann::json::array({"0x4", "80", "0x5"})}},
                {{"type", "realloc"}, {"parametersAndReturnValue", nlohmann::json::array({"0x5", "0", "(nil)"})}},
                {{"type", "realloc"}, {"parametersAndReturnValue", nlohmann::json::array({"(nil)", "30", "0x6"})}},
                {{"type", "free_sized"}, {"parametersAndReturnValue", nlohmann::json::array({"0x6", "30"})}},
                {{"type", "malloc"}, {"parametersAndReturnValue", nlohmann::json::array({"200", "0x7"})}},
                {{"type", "free_aligned_sized"}, {"parametersAndReturnValue", nlohmann::json::array({"0x7", "2", "200"})}},
                {{"type", "mmap"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "munmap"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "brk"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "sbrk"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "dlopen"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "dlmopen"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "execl"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "execlp"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "execle"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "execv"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "execvp"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "execvpe"}, {"parametersAndReturnValue", nlohmann::json::array()}},
                {{"type", "execve"}, {"parametersAndReturnValue", nlohmann::json::array()}},
            })}
        };

        nlohmann::json desiredJson = {
            {"operations", nlohmann::json::array({
                {{"type", "malloc"}, {"parametersAndReturnValue", nlohmann::json::array({"20", "0x1"})}, {"memoryAllocated", 20}},
                {{"type", "free"}, {"parametersAndReturnValue", nlohmann::json::array({"0x1"})}, {"memoryAllocated", -20}},
                {{"type", "calloc"}, {"parametersAndReturnValue", nlohmann::json::array({"5", "6", "0x2"})}, {"memoryAllocated", 30}},
                {{"type", "free"}, {"parametersAndReturnValue", nlohmann::json::array({"0x2"})}, {"memoryAllocated", -30}},
                {{"type", "malloc"}, {"parametersAndReturnValue", nlohmann::json::array({"40", "0x3"})}, {"memoryAllocated", 40}},
                {{"type", "realloc"}, {"parametersAndReturnValue", nlohmann::json::array({"0x3", "20", "0x4"})}, {"memoryAllocated", -20}},
                {{"type", "realloc"}, {"parametersAndReturnValue", nlohmann::json::array({"0x4", "80", "0x5"})}, {"memoryAllocated", 60}},
                {{"type", "realloc"}, {"parametersAndReturnValue", nlohmann::json::array({"0x5", "0", "(nil)"})}, {"memoryAllocated", -80}},
                {{"type", "realloc"}, {"parametersAndReturnValue", nlohmann::json::array({"(nil)", "30", "0x6"})}, {"memoryAllocated", 30}},
                {{"type", "free_sized"}, {"parametersAndReturnValue", nlohmann::json::array({"0x6", "30"})}, {"memoryAllocated", -30}},
                {{"type", "malloc"}, {"parametersAndReturnValue", nlohmann::json::array({"200", "0x7"})}, {"memoryAllocated", 200}},
                {{"type", "free_aligned_sized"}, {"parametersAndReturnValue", nlohmann::json::array({"0x7", "2", "200"})}, {"memoryAllocated", -200}},
                {{"type", "mmap"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "munmap"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "brk"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "sbrk"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "dlopen"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "dlmopen"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "execl"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "execlp"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "execle"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "execv"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "execvp"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "execvpe"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
                {{"type", "execve"}, {"parametersAndReturnValue", nlohmann::json::array()}, {"memoryAllocated", 0}},
            })}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(MemoryAllocatedFilter());

        CHECK(pipeline.getData() == desiredJson);
    }

    SUBCASE("Confirm that the filter works when there are no operations") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array()}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(MemoryAllocatedFilter());

        CHECK(pipeline.getData() == traceJson);
    }
}