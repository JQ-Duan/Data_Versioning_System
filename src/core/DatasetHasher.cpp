#include "core/DatasetHasher.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

namespace {

void HashCombine(std::size_t& seed, std::size_t value) {
    seed ^= value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
}

std::size_t HashFile(const std::filesystem::path& filePath) {
    std::ifstream input(filePath, std::ios::binary);
    if (!input) {
        return 0;
    }

    std::size_t seed = 0;
    std::array<char, 4096> buffer{};
    while (input.read(buffer.data(), buffer.size()) || input.gcount() > 0) {
        const auto bytesRead = static_cast<std::size_t>(input.gcount());
        HashCombine(seed, std::hash<std::string_view>{}(
                             std::string_view(buffer.data(), bytesRead)));
    }
    HashCombine(seed, std::filesystem::file_size(filePath));
    return seed;
}

}  // namespace

namespace core {

std::string DatasetHasher::ComputeHash(const std::filesystem::path& datasetPath) const {
    if (!std::filesystem::exists(datasetPath)) {
        return "";
    }

    std::vector<std::filesystem::path> files;
    if (std::filesystem::is_regular_file(datasetPath)) {
        files.push_back(datasetPath);
    } else {
        for (auto& entry : std::filesystem::recursive_directory_iterator(datasetPath)) {
            if (entry.is_regular_file()) {
                files.push_back(entry.path());
            }
        }
    }

    std::sort(files.begin(), files.end());

    std::size_t seed = 0;
    for (const auto& file : files) {
        HashCombine(seed, std::hash<std::string>{}(file.generic_string()));
        HashCombine(seed, HashFile(file));
    }

    std::stringstream ss;
    ss << std::hex << std::setw(16) << std::setfill('0') << seed;
    return ss.str();
}

}  // namespace core
