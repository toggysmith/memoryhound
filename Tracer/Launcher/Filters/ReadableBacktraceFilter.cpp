#include "ReadableBacktraceFilter.h"

#include <array>
#include <memory>
#include <cstdio>
#include <cstdlib>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ReadableBacktraceFilter::apply(nlohmann::json& data) const {
    for (auto& operation : data["operations"]) {
        operation["readableBacktrace"] = nlohmann::json::array();

        for (auto& address : operation["backtrace"]) {
            operation["readableBacktrace"].push_back(convertAddressToString(operation["executable"], address.get<std::string>()));
        }
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
std::string ReadableBacktraceFilter::convertAddressToString(const std::string& executable, const std::string& address) {
    // Subtract one from the address (because addr2line gets the return address, which is often the next line.)
    char* addressAsCharPtr{ reinterpret_cast<char*>(std::strtoul(address.c_str() + 2, nullptr, 16)) };
    addressAsCharPtr -= 1;
    std::stringstream ss1;
    ss1 << "0x" << std::hex << std::setw(sizeof(addressAsCharPtr) * 2) << std::setfill('0') << reinterpret_cast<uintptr_t>(addressAsCharPtr);
    const std::string transformedAddress{ ss1.str() };

    // Run addr2line on the address.
    const std::string command{ "addr2line -f -C -s -e " + executable + " " + transformedAddress };
    std::string output;
    std::array<char, 1024> buffer{};

    std::shared_ptr<FILE> pipe(popen(command.c_str(), "r"), pclose);

    if (!pipe) {
        return "?";
    }

    while (nullptr != fgets(buffer.data(), buffer.size(), pipe.get())) {
        output += buffer.data();
    }

    // Parse through the output of addr2line to find the constituent parts.
    std::stringstream ss2(output);
    std::string function;
    std::string fileAndLineNumber;
    std::getline(ss2, function);
    std::getline(ss2, fileAndLineNumber);

    // Guard against addresses that addr2line couldn't figure out.
    if ("??" == function) {
        return "?";
    }

    // Combine the parts and return.
    std::string readableString{ function + " (" + fileAndLineNumber + ")" };

    return readableString;
}
