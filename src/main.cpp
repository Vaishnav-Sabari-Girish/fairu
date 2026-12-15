#include <filesystem>
#include <algorithm>
#include <vector>
#include <print>

namespace fs = std::filesystem;

int main () {
    std::vector<fs::path> paths;

    for (const auto &entry: fs::directory_iterator(".")) {
        paths.push_back(entry.path());
    }
    std::ranges::sort(paths);

    for (const auto &p: paths) {
        std::println("{}", p.filename().string());
    }

    return 0;
}
