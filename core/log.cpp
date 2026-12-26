#include "core/log.hpp"
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>

namespace nl {

namespace {
std::mutex g_mutex;
std::string g_directory = ".";
bool g_console = false;
constexpr size_t kMaxLogBytes = 2u * 1024u * 1024u;
} // namespace

void Log::Init(const char* directory) {
    std::lock_guard lock(g_mutex);
    g_directory = directory ? directory : ".";
}

void Log::Shutdown() {}

void Log::SetConsole(bool enabled) {
    g_console = enabled;
}

const char* Log::Directory() {
    return g_directory.c_str();
}

void Log::Write(const char* level, const char* channel, const char* fmt, va_list args) {
    char message[2048]{};
    vsnprintf(message, sizeof(message), fmt, args);
    std::lock_guard lock(g_mutex);
    if (g_console) {
        printf("[%s] %s\n", channel, message);
    }
    const std::string path = g_directory + "\\" + channel + ".log";
    FILE* file = fopen(path.c_str(), "ab");
    if (!file) return;
    fseek(file, 0, SEEK_END);
    const long size = ftell(file);
    if (size >= static_cast<long>(kMaxLogBytes)) {
        fclose(file);
        return;
    }
    fprintf(file, "[%s] %s\n", level, message);
    fclose(file);
}

void Log::Info(const char* channel, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    Write("info", channel, fmt, args);
    va_end(args);
}

void Log::Warn(const char* channel, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    Write("warn", channel, fmt, args);
    va_end(args);
}

void Log::Error(const char* channel, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    Write("error", channel, fmt, args);
    va_end(args);
}

void Log::File(const char* file_name, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    Write("file", file_name, fmt, args);
    va_end(args);
}

} // namespace nl
