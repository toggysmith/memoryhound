#ifndef READABLEBACKTRACEFILTER_H
#define READABLEBACKTRACEFILTER_H

#include "Filter.h"

#include "nlohmann/json.hpp"

#include <string>

class ReadableBacktraceFilter final : public Filter {
  public:
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Make the backtraces for operations more readable by converting memory addresses to file names and line numbers
     * along with a demangled function name.
     *
     * @param data The data containing the operations.
     */
    void apply(nlohmann::json& data) const override;

  private:
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Convert a memory address from a backtrace into a readable string consisting of a file name, line number, and
     * demangled function name.
     *
     * @param executable A path to the executable the backtrace was generated from.
     * @param address A memory address from a backtrace.
     * @return A readable string representing the function at that address.
     */
    [[nodiscard]] static std::string convertAddressToString(const std::string& executable, const std::string& address);
};


#endif // READABLEBACKTRACEFILTER_H