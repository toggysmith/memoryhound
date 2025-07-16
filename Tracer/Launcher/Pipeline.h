#ifndef PIPELINE_H
#define PIPELINE_H

#include "Filters/Filter.h"

#include "nlohmann/json.hpp"

class Pipeline {
  public:
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Create a new pipeline with some data to begin with.
     *
     * @param data The data the pipeline should start with.
     */
    explicit Pipeline(nlohmann::json data);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Apply a new filter to the data in the pipeline.
     *
     * @param filter The new filter to apply.
     * @return The pipeline after the filter has been applied on the data in it.
     */
    Pipeline pipe(const Filter& filter);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the data in the pipeline.
     *
     * @return The data in the pipeline.
     */
    [[nodiscard]] nlohmann::json getData() const;

  private:
    nlohmann::json data;
};

#endif // PIPELINE_H