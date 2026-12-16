#define NOB_IMPLEMENTATION
#include "nob.h"

// clang-tidy: these are C macros, constexpr is C++ only
// NOLINTBEGIN(cppcoreguidelines-macro-usage)
#define BUILD_FOLDER "build/"
#define SRC_FOLDER   "src/"
// NOLINTEND(cppcoreguidelines-macro-usage)

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) return 1;

    // Designated initializer (C99) – quiets one of the notes
    Nob_Cmd cmd = { .items = NULL, .count = 0, .capacity = 0 };

    // Try system compiler first
    nob_cmd_append(&cmd,
        "clang++",
        "-std=c++23",
        "-Wall", "-Wextra",
        "-o", BUILD_FOLDER "fairu",
        SRC_FOLDER "main.cpp",
        "-lstdc++exp");

    if (!nob_cmd_run(&cmd)) {
        nob_log(NOB_INFO, "System compiler failed, falling back to Zig");

        cmd = (Nob_Cmd){ .items = NULL, .count = 0, .capacity = 0 };

        nob_cmd_append(&cmd,
            "zig", "c++",
            "-std=c++23",
            "-Wall", "-Wextra",
            "-o", BUILD_FOLDER "fairu",
            SRC_FOLDER "main.cpp");

        if (!nob_cmd_run(&cmd)) {
            return 1;
        }
    }

    return 0;
}
