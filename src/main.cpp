#include <cstddef>
#include <filesystem>
#include <algorithm>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>
#include <print>
#include "version.hpp"


namespace fs = std::filesystem;

void display_tree(const fs::path &path) {
    std::error_code ec;
    auto it = fs::recursive_directory_iterator(path, fs::directory_options::skip_permission_denied, ec);
    if (ec) {
        std::println("Error: {}", ec.message());
        return;
    }

    for(; it != fs::recursive_directory_iterator(); it.increment(ec)) {
        std::string indent(static_cast<std::size_t>(it.depth()) * 4, ' ');
        std::println("{}{}", indent, it -> path().filename().string());
    }

    if (ec) {
        std::println("Error: {}", ec.message());
        return;
    }

    return;
}

void print_normal(const fs::path &path) {
    std::error_code ec;
    std::vector<fs::path> paths;
    fs::directory_iterator it(path, ec);


    if (ec) {
        std::println("Error: {}", ec.message());
        return;
    }

    for (const auto &entry: it) {
        paths.push_back(entry.path());
    }
    std::ranges::sort(paths);

    for (const auto &p: paths) {
        std::println("{}", p.filename().string());
    }

}

int main (int argc, char *argv[]) {

    fs::path dir = ".";
    bool tree = false;
    for (int i = 1; i < argc; ++i) {
        std::string_view arg = argv[i];
        if (arg == "--version" || arg == "-v") {
            std::println("fairu version: {}", FAIRU_VERSION);
            return 0;
        }
        if (arg == "--tree") {
            tree = true;
        } else {
            dir = argv[i];
        }
    }

    if (tree) {
        display_tree(dir);
    } else {
        print_normal(dir);
    }


    return 0;
}
