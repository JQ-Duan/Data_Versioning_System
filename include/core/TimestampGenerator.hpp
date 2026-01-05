#pragma once

#include <string>

namespace core {

class TimestampGenerator {
public:
    static std::string NowCompact();       // e.g., 20250105_091122
    static std::string TodayDateFolder();  // e.g., 20250105
};

}  // namespace core
