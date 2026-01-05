#include "core/LabelManager.hpp"

#include <algorithm>
#include <cctype>
#include <locale>
#include <unordered_set>

namespace core {
namespace {

std::string Trim(const std::string& input) {
    auto begin = input.find_first_not_of(" \t\n\r");
    if (begin == std::string::npos) {
        return {};
    }
    auto end = input.find_last_not_of(" \t\n\r");
    return input.substr(begin, end - begin + 1);
}

}  // namespace

std::vector<std::string> LabelManager::Normalize(std::vector<std::string> labels) const {
    std::vector<std::string> cleaned;
    cleaned.reserve(labels.size());

    std::unordered_set<std::string> seen;
    for (auto& label : labels) {
        auto normalized = Trim(label);
        std::transform(normalized.begin(), normalized.end(), normalized.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        if (!normalized.empty() && seen.insert(normalized).second) {
            cleaned.push_back(normalized);
        }
    }

    return cleaned;
}

}  // namespace core
