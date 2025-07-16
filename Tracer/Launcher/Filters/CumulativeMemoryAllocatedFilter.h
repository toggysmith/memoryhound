#ifndef CUMULATIVEMEMORYALLOCATEDFILTER_H
#define CUMULATIVEMEMORYALLOCATEDFILTER_H

#include "Filter.h"

#include "nlohmann/json.hpp"

class CumulativeMemoryAllocatedFilter final : public Filter {
  public:
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Work out the cumulative amount of memory allocated/deallocated by each operation over time.
     *
     * @param data The data containing the operations.
     */
    void apply(nlohmann::json& data) const override;
};

#endif // CUMULATIVEMEMORYALLOCATEDFILTER_H