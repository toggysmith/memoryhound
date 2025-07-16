#include "Launcher.h"

#include <iostream>
#include <cerrno>
#include <fstream>
#include <cstring>
#include <unistd.h>
#include <sys/wait.h>

namespace Launcher {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    std::optional<std::filesystem::path> getTargetProgramPathFromArguments(const int argc, char** argv) {
        // WHAT: Guard against an incorrect number of arguments.
        if (argc != 2) { // WHY: The first argument is the path to this launcher and the second argument is the target program path.
            std::cerr << "An incorrect number of arguments were provided.\n";
            return std::nullopt;
        }

        // WHAT: Extract the path to the target program from the arguments.
        try {
            // WHY: The constructor for path won't throw an exception if the path doesn't exist so that has to be
            //      checked separately.
            if (std::filesystem::path targetProgramPath{ argv[1] }; exists(targetProgramPath)) {
                return targetProgramPath;
            } else {
                std::cerr << "The provided target program path \"" << argv[1] << "\" does not exist.\n";
                return std::nullopt;
            }
        } catch (const std::exception& e) {
            // WHY: The constructor for path can throw implemented-defined exceptions.
            std::cerr << e.what() << "\n";
            return std::nullopt;
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    std::optional<std::filesystem::path> getTracerAttachmentLibraryPath(const std::filesystem::path& executableDirectory) {
        try {
            // WHAT: Search through the launcher director for .so files with "tracer" in the name.
            for (const auto& entry : std::filesystem::directory_iterator(executableDirectory)) {
                if (// WHY: Exclude non-files.
                    !entry.is_directory()
                    // WHY: Exclude non-shared-libraries.
                    && entry.path().extension() == ".so"
                    // WHY: Exclude those without "tracer" in the stem (name without extension).
                    && std::string(entry.path().stem()).find("tracer") != std::string::npos) {
                        return entry.path();
                    }
            }
        } catch (const std::exception& e) {
            std::cerr << e.what() << "\n";
            return std::nullopt;
        }

        std::cerr << "Could not find the tracer attachment library.\n";
        return std::nullopt;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool createTraceDirectory() {
        try {
            // WHY: It would be bad if the tracer attachment library stored multiple runs in the same trace directory so
            //      delete any previously existing trace directory.
            if (std::filesystem::exists("./trace")) {
                std::filesystem::remove_all("./trace");
            }

            // WHAT: Create the full directory layout of the trace directory.
            std::filesystem::create_directory("./trace");
            std::filesystem::create_directory("./trace/raw");

            return true;
        } catch (const std::exception& e) {
            std::cerr << e.what() << "\n";
            return false;
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool runTargetProgram(const std::filesystem::path& targetProgramPath,
                          const std::filesystem::path& tracerAttachmentLibraryPath) {
        const pid_t processId{ fork() };
        
        try {
            switch (processId) {
                // WHAT: Failed fork().
                case -1: {
                    std::cerr << "fork() failed with message: " << strerror(errno) << "\n";
                    return false;
                }
                // WHAT: Child process.
                case 0: {
                    const std::string ldPreload{ "LD_PRELOAD=" + tracerAttachmentLibraryPath.string() };

                    // WHAT: Prepare the arguments for execve() call.
                    std::vector<char*> arguments;
                    arguments.push_back(const_cast<char*>(targetProgramPath.string().c_str()));
                    arguments.push_back(nullptr); // WHY: The arguments need a null terminator.

                    // WHAT: Prepare the environment variables for execve() call.
                    std::vector<char*> environmentVariables;
                    environmentVariables.push_back(const_cast<char*>(ldPreload.c_str()));
                    environmentVariables.push_back(nullptr); // WHY: The arguments need a null terminator.

                    // WHAT: Execute the target program. Kill the forked process if execve() returns
                    //       as that only happens on failure.
                    execve(targetProgramPath.c_str(), arguments.data(), environmentVariables.data());
                    
                    _exit(245); // WHY: This terminates process without *immediately* as the at-exit handlers
                                 //      called on exit() might belong to the original process after a failed execve().
                                 //      We use a specific error code here so the parent can tell the child process
                                 //      failed because execve() failed.
                }
                // WHAT: Parent process (the launcher).
                default: {
                    int status;
                    waitpid(processId, &status, 0);

                    // WHAT: The process doesn't exist so it wasn't started.
                    if (WIFEXITED(status) && WEXITSTATUS(status) == 245) {
                        return false;
                    }
                    // WHAT: The process existed so it was started.
                    else {
                        return true;
                    }
                }
            }
        } catch (std::exception& e) {
            std::cerr << e.what() << '\n';
            return false;
        }   
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool saveTraceJson(const nlohmann::json& traceJson) {
        if (std::ofstream fileStream("./trace/trace.json"); fileStream.is_open()) {
            fileStream << traceJson.dump(4);
            return true;
        } else {
            std::cerr << "Could not open trace JSON file to save trace JSON.\n";
            return false;
        }
    }
}
