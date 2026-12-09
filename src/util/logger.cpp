#include "logger.hpp"
#include <chrono>
#include <iomanip>
#include <mutex>
#include <ostream>

namespace singularity {

Log::Stream::Stream(int level, std::string_view level_name, std::ostream& out) : level(level), level_name(level_name), out(out) {}
Log::Stream::~Stream() {
    if (!active) return;

    std::lock_guard<std::mutex> lock(mutex());
    out << "[" << formatTimestamp() << "] [" << level_name << "] " << buffer.str() << std::endl;
}

Log::Stream& Log::Stream::operator<<(std::ostream& (*manip)(std::ostream&)) {
    buffer << manip;
    return *this;
}

std::mutex& Log::Stream::mutex() {
    static std::mutex m;
    return m;
}

std::string Log::Stream::formatTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%H:%M:%S");
    return oss.str();
}

}