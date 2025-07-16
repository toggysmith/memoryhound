#ifndef CHRONOLOGICALORDERFILTER_H
#define CHRONOLOGICALORDERFILTER_H

#include "Filter.h"

#include "nlohmann/json.hpp"

class ChronologicalOrderFilter final : public Filter {
  public:
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Sort the operations by timestamp.
     *
     * @param data The data containing the operations.
     */
    void apply(nlohmann::json& data) const override;
};

#endif // CHRONOLOGICALORDERFILTER_H