#include <stdbool.h>
#include <stdio.h>


#define TOML_IMPLEMENTATION
#include "../toml.h"

int main(int argc, char *argv[])
{
    char *path = argc >= 2 ? argv[1] : ".";
    struct toml_table *t = toml_parse_file(path);

    const char *var1 = "";
    int var2 = 0;
    double var3 = 0.0;
    bool var4 = false;

    var1 = toml_get_string(t, "header 1", "var1", var1);
    var2 = toml_get_int(t, "header 1", "var2", var2);
    var3 = toml_get_double(t, "header 2", "var3", var3);
    var4 = toml_get_bool(t, "header 2", "var4", var4);

    fprintf(stderr, "Values from toml file\n");
    fprintf(stderr, "var1 = %s\nvar2 = %d\nvar3 = %lf\nvar4 = %s\n", var1, var2, var3, var4 ? "true" : "false");

    toml_free(t);
    return 0;
}
