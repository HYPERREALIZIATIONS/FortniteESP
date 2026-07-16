#include "Logger.h"
#include <cstdarg>
#include <windows.h>

namespace esp {

FILE* Logger::file_ = nullptr;

void Logger::Init(const char* path) {
    if (path) {
        fopen_s(&file_, path, "w");
    }
}

void Logger::Shutdown() {
    if (file_) {
        fclose(file_);
        file_ = nullptr;
    }
}

namespace {
void VLog(const char* tag, const char* fmt, va_list args) {
    char buf[1024];
    int n = _vsnprintf_s(buf, sizeof(buf), _TRUNCATE, fmt, args);
    if (n < 0) return;
    OutputDebugStringA(tag);
    OutputDebugStringA(buf);
    OutputDebugStringA("\n");
    if (Logger::file_) {
        fputs(tag, Logger::file_);
        fputs(buf, Logger::file_);
        fputc('\n', Logger::file_);
        fflush(Logger::file_);
    }
}
} // namespace

void Logger::Info(const char* fmt, ...) {
    va_list args; va_start(args, fmt); VLog("[INFO] ", fmt, args); va_end(args);
}
void Logger::Warn(const char* fmt, ...) {
    va_list args; va_start(args, fmt); VLog("[WARN] ", fmt, args); va_end(args);
}
void Logger::Error(const char* fmt, ...) {
    va_list args; va_start(args, fmt); VLog("[ERROR] ", fmt, args); va_end(args);
}

} // namespace esp
