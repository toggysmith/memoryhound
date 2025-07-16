#include "MemoryAllocatedFilter.h"

#include <unordered_map>
#include <iostream>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MemoryAllocatedFilter::apply(nlohmann::json& data) const {
    std::unordered_map<std::string, long long> allocationMap;

    for (auto& operation : data["operations"]) {
        const auto& parametersAndReturnValue{ operation["parametersAndReturnValue"] };

        if (operation["type"] == "malloc") {
            const long long size{ std::stoll(parametersAndReturnValue[0].get<std::string>()) };
            const std::string ptr{ parametersAndReturnValue[1] };

            allocationMap[ptr] = size;
            operation["memoryAllocated"] = size;
        } else if (operation["type"] == "free") {
            const std::string ptr{ parametersAndReturnValue[0] };

            if (allocationMap.find(ptr) == allocationMap.end()) {
                std::cerr << "Trying to free a non-existent pointer" << std::endl;
            }

            operation["memoryAllocated"] = -allocationMap[ptr];
            allocationMap.erase(ptr);
        } else if (operation["type"] == "free_sized") {
            const std::string ptr{ parametersAndReturnValue[0] };

            if (allocationMap.find(ptr) == allocationMap.end()) {
                std::cerr << "Trying to free a non-existent pointer" << std::endl;
            }

            operation["memoryAllocated"] = -1 * std::stoll(parametersAndReturnValue[1].get<std::string>());
            allocationMap.erase(ptr);
        } else if (operation["type"] == "free_aligned_sized") {
            const std::string ptr{ parametersAndReturnValue[0] };

            if (allocationMap.find(ptr) == allocationMap.end()) {
                std::cerr << "Trying to free a non-existent pointer" << std::endl;
            }

            operation["memoryAllocated"] = -1 * std::stoll(parametersAndReturnValue[2].get<std::string>());
            allocationMap.erase(ptr);
        } else if (operation["type"] == "calloc") {
            const long long num{ std::stoll(parametersAndReturnValue[0].get<std::string>()) };
            const long long size{ std::stoll(parametersAndReturnValue[1].get<std::string>()) };
            const std::string ptr{ parametersAndReturnValue[2] };

            allocationMap[ptr] = num * size;
            operation["memoryAllocated"] = num * size;
        } else if (operation["type"] == "realloc") {
            const std::string ptr{ parametersAndReturnValue[0] };
            const long long size{ std::stoll(parametersAndReturnValue[1].get<std::string>()) };
            const std::string newPtr{ parametersAndReturnValue[2] };

            // If ptr is null, realloc behaves like malloc.
            if (ptr == "(nil)") {
                allocationMap[newPtr] = size;
                operation["memoryAllocated"] = size;
            }
            // If size is zero and ptr is not null, realloc behaves like free.
            else if (size == 0) {
                if (allocationMap.find(ptr) == allocationMap.end()) {
                    std::cerr << "Trying to free a non-existent pointer through realloc call." << std::endl;
                }

                operation["memoryAllocated"] = -allocationMap[ptr];
                allocationMap.erase(ptr);
            }
            // Otherwise just compute size difference.
            else {
                const long long oldSize{ allocationMap[ptr] };
                const long long sizeDifference{ size - oldSize };

                allocationMap.erase(ptr);
                allocationMap[newPtr] = size;
                operation["memoryAllocated"] = sizeDifference;
            }
        } else if (operation["type"] == "aligned_alloc") {
            // NOTE: aligned_alloc() will allocate at least `size` bytes, but it is impossible to know how many are
            //       actually allocated so this is more of a best-case guess.
            const long long size{ std::stoll(parametersAndReturnValue[1].get<std::string>()) };
            const std::string ptr{ parametersAndReturnValue[2] };

            allocationMap[ptr] = size;
            operation["memoryAllocated"] = size;
        }
        else {
            operation["memoryAllocated"] = 0;
        }
    }
}