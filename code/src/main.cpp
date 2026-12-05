#include <config.hpp>
#include<prints.hpp>
#include<parse.hpp>
#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << parser::handleInputs(argc, argv);
    return 0;
    //
}