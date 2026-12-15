#include <filesystem>
#include <algorithm>
#include <system_error>
#include <vector>
#include <print>

namespace fs = std::filesystem;

int main () {
    std::vector<fs::path> paths;
    std::error_code ec;

    fs::directory_iterator it(".", ec);

    if (ec) {
        std::println("Error: {}", ec.message());
        return 1;
    }

    for (const auto &entry: it) {
        paths.push_back(entry.path());
    }
    std::ranges::sort(paths);

    for (const auto &p: paths) {
        std::println("{}", p.filename().string());
    }

    return 0;
}
