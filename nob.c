#define NOB_IMPLEMENTATION
#include "nob.h"

#define BUILD_FOLDER "build/"

int main(int argc, char *argv[])
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    char *file = argc >= 2 ? argv[1] : "examples/toml.c";

    const char *base = nob_path_name(file);

    Nob_String_View name = nob_sv_from_cstr(base);
    bool is_cpp = false;

    if (nob_sv_ends_with_cstr(name, ".cpp")) {
        name.count -= 4;
        is_cpp = true;
    } else if (nob_sv_ends_with_cstr(name, ".c")) {
        name.count -= 2;
    }

    const char *out = nob_temp_sprintf(BUILD_FOLDER "%.*s", (int)name.count, name.data);

    if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) return 1;

    Nob_Cmd cmd = {0};

    if (is_cpp)
        nob_cmd_append(&cmd, "clang++", "-Wall", "-Wextra", "-o", out, file);
    else
        nob_cmd_append(&cmd, "clang", "-Wall", "-Wextra", "-o", out, file);

    if (!nob_cmd_run(&cmd)) return 1;

    return 0;
}
