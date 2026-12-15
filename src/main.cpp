#include <filesystem>
#include <print>

namespace fs = std::filesystem;

int main () {
    for (const auto &entry : fs::directory_iterator(".")) {
        std::println("{}", entry.path().filename().string());
    }
    return 0;
}
