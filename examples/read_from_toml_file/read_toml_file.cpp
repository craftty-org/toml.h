#include <iostream>
#include <stdbool.h>
#include <string>

#define TOML_IMPLEMENTATION
#include "../toml.h"

int main (int argc, char *argv[]) {

    if (argc < 2) {
        std::cerr << "No file\n";
        return 1;
    }
    std::string path = argv[1];
    struct toml_table *t = toml_parse_file(path.c_str());

    std::string var1 = ""; 
    int var2 = 0; 
    double var3 = 0.0; 
    bool var4 = false; 

    var1 = toml_get_string(t, "header 1", "var1", var1.c_str());
    var2 = toml_get_int(t, "header 1", "var2", var2);
    var3 = toml_get_double(t, "header 2", "var3", var3);
    var4 = toml_get_bool(t, "header 2", "var4", var4 ? "true" : "false");

    std::cout << "Values from toml file\n";
    std::cout << "var1: " << var1 << "\n";
    std::cout << "var2: " << var2 << "\n";
    std::cout << "var3: " << var3 << "\n";
    std::cout << "var4: " << var4 << "\n";

    // DO NOT forget this
    toml_free(t);
    return 0;
}
