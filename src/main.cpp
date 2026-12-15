#include <filesystem>
#include <algorithm>
#include <string_view>
#include <system_error>
#include <vector>
#include <print>

#ifndef FAIRU_VERSION
#define FAIRU_VERSION "dev"
#endif // !FAIRU_VERSION

namespace fs = std::filesystem;

int main (int argc, char *argv[]) {

    if (argc > 1) {
        std::string_view arg = argv[1];
        if (arg == "--version" || arg == "-v") {
            std::println("fairu version: {}", FAIRU_VERSION);
            return 0;
        }
    }

    fs::path dir = argc > 1 ? argv[1] : ".";

    std::vector<fs::path> paths;
    std::error_code ec;
    fs::directory_iterator it(dir, ec);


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
