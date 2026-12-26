#pragma once
#include <cstdarg>
#include <string>

namespace nl {

class Log {
public:
    static void Init(const char* directory);
    static void Shutdown();
    static void Info(const char* channel, const char* fmt, ...);
    static void Warn(const char* channel, const char* fmt, ...);
    static void Error(const char* channel, const char* fmt, ...);
    static void File(const char* file_name, const char* fmt, ...);
    static void SetConsole(bool enabled);
    static const char* Directory();

private:
    static void Write(const char* level, const char* channel, const char* fmt, va_list args);
};

} // namespace nl
