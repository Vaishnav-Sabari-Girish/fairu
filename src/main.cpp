#include <filesystem>
#include <print>

namespace fs = std::filesystem;

int main () {
    for (const auto &entry : fs::directory_iterator(".")) {
        if (entry.is_directory())
            std::println("[dir] {}", entry.path().filename().string());
        else if (entry.is_regular_file())
            std::println("[file] {} ({} bytes)", entry.path().filename().string(), entry.file_size());
    }
    return 0;
}
