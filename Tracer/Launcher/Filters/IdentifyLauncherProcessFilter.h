#ifndef IDENTIFYLAUNCHERPROCESSFILTER_H
#define IDENTIFYLAUNCHERPROCESSFILTER_H

#include "Filter.h"

#include "nlohmann/json.hpp"

class IdentifyLauncherProcessFilter final : public Filter {
  public:
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Identify the parent process ID of the launcher and replace it with "Memory Hound".
     *
     * @param data The data containing the operations.
     */
    void apply(nlohmann::json& data) const override;
};

#endif // IDENTIFYLAUNCHERPROCESSFILTER_H