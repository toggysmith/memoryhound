#ifndef MEMORYALLOCATEDFILTER_H
#define MEMORYALLOCATEDFILTER_H

#include "Filter.h"

#include "nlohmann/json.hpp"

class MemoryAllocatedFilter final : public Filter {
  public:
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Work out the amount of memory allocated/deallocated by each operation.
     *
     * @param data The data containing the operations.
     */
    void apply(nlohmann::json& data) const override;
};

#endif // MEMORYALLOCATEDFILTER_H