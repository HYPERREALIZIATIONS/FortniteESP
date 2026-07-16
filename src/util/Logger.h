#pragma once

#include <cstdio>

namespace esp {

// Minimal logger. Writes to debugger output and optionally a file.
class Logger {
public:
    static void Init(const char* path = nullptr);
    static void Shutdown();

    static void Info(const char* fmt, ...);
    static void Warn(const char* fmt, ...);
    static void Error(const char* fmt, ...);

private:
    static FILE* file_;
};

} // namespace esp
