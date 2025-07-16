#ifndef LAUNCHER_H
#define LAUNCHER_H

#include <optional>
#include <filesystem>

#include "nlohmann/json.hpp"

namespace Launcher {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the path to the target program from the arguments given to the launcher.
     *
     * @param argc The number of arguments.
     * @param argv The values of the arguments.
     * @return The path to the target program if it exists and there were no errors.
     */
    std::optional<std::filesystem::path> getTargetProgramPathFromArguments(int argc, char** argv);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the path to the tracer attachment library.
     *
     * @param executableDirectory The directory of the executable file this process was executed from.
     * @return The path to the tracer attachment library if it exists and there were no errors.
     */
    std::optional<std::filesystem::path> getTracerAttachmentLibraryPath(const std::filesystem::path& executableDirectory);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Create the trace directory where the tracer attachment library will store memory usage information.
     *
     * Note that this will delete any existing trace directory and when creating the trace directory, it creates the
     * full necessary directory structure including inner directories such as trace/raw.
     *
     * @return Whether the directory was successfully created.
     */
    bool createTraceDirectory();

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Run the target program with the tracer attachment library preloaded into it.
     *
     * @param targetProgramPath The path to the target program.
     * @param tracerAttachmentLibraryPath The path to the tracer attachment library.
     * @return True if the target program was successfully run, false otherwise.
     */
    bool runTargetProgram(const std::filesystem::path& targetProgramPath,
                          const std::filesystem::path& tracerAttachmentLibraryPath);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Save the provided JSON to the trace directory.
     *
     * @param traceJson The JSON to save.
     * @return Whether the trace JSON could be saved.
     */
    bool saveTraceJson(const nlohmann::json& traceJson);
}

#endif // LAUNCHER_H