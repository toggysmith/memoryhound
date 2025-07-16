#ifndef IO__CONSOLELOGGING_H
#define IO__CONSOLELOGGING_H

#include <cstdarg>

namespace IO::ConsoleLogging {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Print a message, with a prefix message, in a certain colour to the console.
     *
     * @param prefix A message to write before the main message, e.g. "[ERROR]".
     * @param colour An ANSI colour code to represent the colour to write the message in, e.g. "\033[0m".
     * @param format The message with format specifiers.
     * @param args Any arguments used in format.
     */
    void log(char const* prefix, const char* colour, char const* format, va_list args);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Print an INFO message to the console in the format, "[INFO] A message."
     *
     * @param format The message with format specifiers.
     * @param ... Any arguments used in format.
     */
    void info(char const* format, ...);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Print an ERROR message to the console in the format, "[ERROR] A message."
     *
     * @param format The message with format specifiers.
     * @param ... Any arguments used in format.
     */
    void error(char const* format, ...);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Print a WARN message to the console in the format, "[WARN] A message."
     *
     * @param format The message with format specifiers.
     * @param ... Any arguments used in format.
     */
    void warn(char const* format, ...);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Print a DEBUG message to the console in the format, "[DEBUG] A message."
     *
     * @param format The message with format specifiers.
     * @param ... Any arguments used in format.
     */
    void debug(char const* format, ...);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * A separator to break up large sections of text in the console.
     */
    extern const char* separator;
}

#endif // IO__CONSOLELOGGING_H