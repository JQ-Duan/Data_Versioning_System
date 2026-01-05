#pragma once

#include <string>
#include <vector>

namespace core {

class LabelManager {
public:
    std::vector<std::string> Normalize(std::vector<std::string> labels) const;
};

}  // namespace core
