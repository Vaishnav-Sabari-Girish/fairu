#define NOB_IMPLEMENTATION

#include "nob.h"

#define FAIRU_VERSION "0.1.0"

#define BUILD_FOLDER "build/"
#define SRC_FOLDER "src/"

int main(int argc, char **argv)
{
    // Hot-reloading for auto-build when nob.c is changed
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) return 1;

    Nob_Cmd cmd = {0};

    nob_cmd_append(&cmd, "clang++", "-std=c++23", "-Wall", "-Wextra");
    nob_cmd_append(&cmd, "-DFAIRU_VERSION=\"" FAIRU_VERSION "\"");
    nob_cmd_append(&cmd, "-o", BUILD_FOLDER"fairu", SRC_FOLDER"main.cpp", "-lstdc++exp");

    if (!nob_cmd_run(&cmd)) return 1;

    return 0;
}
