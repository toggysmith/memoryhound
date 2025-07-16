#ifndef SOURCESFILTER_H
#define SOURCESFILTER_H

#include "Filter.h"

#include "nlohmann/json.hpp"

class SourcesFilter final : public Filter {
  public:
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Add information regarding data sources (processes and threads).
     *
     * @param data The data containing the operations.
     */
    void apply(nlohmann::json& data) const override;
};

#endif // SOURCESFILTER_H