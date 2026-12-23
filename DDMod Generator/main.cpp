#include "ModGenerator.hpp"

int main(int argc, char *argv[]){
    ModGenerator mod_generator(argv[1]);
    mod_generator.Generate(argv[2]);
    return 0;
}