#include <filesystem>
#include <print>

namespace fs = std::filesystem;

int main () {
    for (const auto &entry: fs::recursive_directory_iterator(".")) {
        std::println("{}", entry.path().string());
    }
    return 0;
}
