#include "core/TimestampGenerator.hpp"

#include <chrono>
#include <iomanip>
#include <sstream>

namespace core {

namespace {

std::tm GetLocalTime(std::time_t now) {
    std::tm tmStruct{};
#ifdef _WIN32
    localtime_s(&tmStruct, &now);
#else
    localtime_r(&now, &tmStruct);
#endif
    return tmStruct;
}

std::string Format(const std::tm& tmStruct, const char* pattern) {
    std::ostringstream oss;
    oss << std::put_time(&tmStruct, pattern);
    return oss.str();
}

}  // namespace

std::string TimestampGenerator::NowCompact() {
    const auto now = std::chrono::system_clock::now();
    const auto timeT = std::chrono::system_clock::to_time_t(now);
    const auto tmStruct = GetLocalTime(timeT);
    return Format(tmStruct, "%Y%m%d_%H%M%S");
}

std::string TimestampGenerator::TodayDateFolder() {
    const auto now = std::chrono::system_clock::now();
    const auto timeT = std::chrono::system_clock::to_time_t(now);
    const auto tmStruct = GetLocalTime(timeT);
    return Format(tmStruct, "%Y%m%d");
}

}  // namespace core
