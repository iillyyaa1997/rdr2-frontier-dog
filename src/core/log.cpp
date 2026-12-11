#include "core/log.h"

#include <cstdarg>
#include <cstdio>
#include <ctime>

#include "core/fs.h"

namespace fd::log {

static std::string g_path;
static Level g_min = Level::Info;

// FrontierDog.log is this game run; FrontierDog.1.log .. FrontierDog.4.log the four before it, newest first (his pick
// 11.12, D4: one old log was all there was, so a bite from the day before was already gone). The old single
// FrontierDog.log.old (up to 0.1.8) becomes run 2 once.
static const int kRuns = 5;

static std::string runPath(const std::string& path, int n) {
    if (n == 0) return path;
    std::string stem = path, ext;
    size_t dot = path.find_last_of('.');
    size_t slash = path.find_last_of("/\\");
    if (dot != std::string::npos && (slash == std::string::npos || dot > slash)) {
        stem = path.substr(0, dot);
        ext = path.substr(dot);
    }
    return stem + "." + std::to_string(n) + ext;
}

static void move(const std::string& from, const std::string& to) {
    fs::remove(to);
    if (fs::exists(from) && fs::copy(from, to)) fs::remove(from);
}

void init(const std::string& path, Level minLevel) {
    g_path = path;
    g_min = minLevel;
    const std::string legacy = path + ".old";
    if (fs::exists(legacy) && !fs::exists(runPath(path, 1))) move(legacy, runPath(path, 1));  // shifted to 2 below
    fs::remove(legacy);
    fs::remove(runPath(path, kRuns - 1));
    for (int n = kRuns - 2; n >= 0; --n)
        if (fs::exists(runPath(path, n))) move(runPath(path, n), runPath(path, n + 1));
}

void setLevel(Level minLevel) { g_min = minLevel; }

void write(Level level, const char* fmt, ...) {
    if (level < g_min || g_path.empty()) return;
    char msg[2048];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
    FILE* f = _wfopen(fs::widen(g_path).c_str(), L"ab");
#else
    localtime_r(&t, &tm);
    FILE* f = std::fopen(g_path.c_str(), "ab");
#endif
    if (!f) return;
    static const char* names[] = {"debug", "info", "warn", "ERROR"};
    std::fprintf(f, "%02d:%02d:%02d [%s] %s\r\n", tm.tm_hour, tm.tm_min, tm.tm_sec, names[int(level)], msg);
    std::fclose(f);
}

}  // namespace fd::log
