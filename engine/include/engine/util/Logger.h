#ifndef ENGINE_UTIL_LOGGER_H_
#define ENGINE_UTIL_LOGGER_H_

#include <cstdarg>
#include <cstdio>

inline void logMessage(std::FILE *out, const char *level, const char *fmt,
                       ...) {
    std::fprintf(out, "[%s] ", level);

    va_list args;
    va_start(args, fmt);
    std::vfprintf(out, fmt, args);
    va_end(args);

    std::fputc('\n', out);
}

#define LOG_INFO(...) logMessage(stdout, "INFO", __VA_ARGS__)
#define LOG_ERROR(...) logMessage(stderr, "ERROR", __VA_ARGS__)

#endif // ENGINE_UTIL_LOGGER_H_