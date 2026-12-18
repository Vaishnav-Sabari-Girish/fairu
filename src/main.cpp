#include <iostream>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <algorithm>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>
#include <print>
#include "version.hpp"
#include <fnmatch.h>

#define HELP_IMPLEMENTATION
#include "help.h"

namespace fs = std::filesystem;

std::string show_permissions(const fs::file_status &st)
{
    std::string result;
    if (fs::is_directory(st)) {
        result.push_back('d');
    } else if (fs::is_symlink(st)) {
        result.push_back('l');
    } else if (fs::is_regular_file(st)) {
        result.push_back('.');
    } else {
        result.push_back('-');
    }
    auto show = [&](char op, fs::perms perm) {
        result.push_back(fs::perms::none == (perm & st.permissions()) ? '-' : op);
    };

    show('r', fs::perms::owner_read);
    show('w', fs::perms::owner_write);
    show('x', fs::perms::owner_exec);
    show('r', fs::perms::group_read);
    show('w', fs::perms::group_write);
    show('x', fs::perms::group_exec);
    show('r', fs::perms::others_read);
    show('w', fs::perms::others_write);
    show('x', fs::perms::others_exec);
    return result;
}

void register_help()
{
    help_add_flag("--all", "-a", "Show all files (Including ignored ones)");
    help_add_flag("--tree", "-t", "Show the output as a tree");
    help_add_flag("--long", "-l", "Show the output in long form (With permissions)");
    help_add_flag("--human", "-H", "Show the output in human readable format");
    help_add_flag("--version", "-v", "Show Version");
    help_add_flag("--help", "-h", "Show this help");
}

bool is_ignored(const std::string &name, const std::vector<std::string> &patterns)
{
    return std::ranges::any_of(patterns, [&](const std::string &p) {
        return fnmatch(p.c_str(), name.c_str(), 0) == 0;
    });
}

std::vector<std::string> load_patterns(const fs::path &root)
{
    std::vector<std::string> patterns{".git"};
    std::ifstream file(root / ".gitignore");
    std::string line;
    while (std::getline(file, line)) {
        while (!line.empty() && std::isspace(static_cast<unsigned char>(line.back())))
            line.pop_back();

        if (line.empty() || line.front() == '#' || line.front() == '!')
            continue;
        if (line.back() == '/')
            line.pop_back();
        if (!line.empty() && line.front() == '/')
            line.erase(0, 1);
        if (!line.empty())
            patterns.push_back(line);
    }
    return patterns;
}

void display_tree(const fs::path &path, const std::vector<std::string> &patterns, bool long_format)
{
    std::error_code ec;
    auto it = fs::recursive_directory_iterator(path, fs::directory_options::skip_permission_denied, ec);
    while (it != fs::recursive_directory_iterator()) {
        if (is_ignored(it->path().filename().string(), patterns)) {
            if (it->is_directory())
                it.disable_recursion_pending(); // Do not enter ignored directories
            it.increment(ec);
            if (ec)
                break;
            continue;
        }

        std::string indent(static_cast<std::size_t>(it.depth()) * 4, ' ');
        std::string perms = long_format ? show_permissions(fs::symlink_status(it->path(), ec)) + " " : "";
        std::println("{}{}{}", perms, indent, it->path().filename().string());
        it.increment(ec);
        if (ec)
            break;
    }

    if (ec) {
        std::println("Error: {}", ec.message());
        return;
    }
}

void print_normal(const fs::path &path, const std::vector<std::string> &patterns, bool long_format)
{
    std::error_code ec;
    std::vector<fs::path> paths;
    fs::directory_iterator it(path, ec);

    if (ec) {
        std::println("Error: {}", ec.message());
        return;
    }

    for (const auto &entry : it) {
        if (is_ignored(entry.path().filename().string(), patterns))
            continue;
        paths.push_back(entry.path());
    }
    std::ranges::sort(paths);

    for (const auto &p : paths) {
        std::string perms = long_format ? show_permissions(fs::symlink_status(p, ec)) + " " : "";
        std::println("{}{}", perms, p.filename().string());
        if (ec)
            break;
    }
    if (ec) {
        std::println("Error: {}", ec.message());
        return;
    }
}

int main(int argc, char *argv[])
{
    try {
        fs::path dir = ".";

        register_help();

        if (help_parse(argc, argv) != 0)
            return 1;

        for (int i = 1; i < argc; i++) {
            if (*argv[i] == '-')
                continue;
            dir = argv[i];
        }

        if (help_was_called("--version") || help_was_called("-v")) {
            std::println("fairu version: {}", FAIRU_VERSION);
            return 0;
        }

        bool tree = help_was_called("--tree") || help_was_called("-t");
        bool ignore = !(help_was_called("--all") || help_was_called("-a"));
        bool long_format = help_was_called("--long") || help_was_called("-l");
        bool human = help_was_called("--human") || help_was_called("-H");

        std::vector<std::string> patterns;
        if (ignore)
            patterns = load_patterns(dir);

        if (tree) {
            display_tree(dir, patterns, long_format);

        } else {
            print_normal(dir, patterns, long_format);
        }

        return 0;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Unknown error\n";
        return 1;
    }
}
