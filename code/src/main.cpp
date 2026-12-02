#include <config.hpp>
#include <iostream>

int main() {
    config::Project proj = config::GetConfigs("data/test.xml");

    std::cout << std::boolalpha;
    std::cout << "Read Version:    " << proj.ReadVersion << "\n";
    std::cout << "Project Name:    " << proj.projName << "\n";
    std::cout << "C++ Standard:    " << proj.cpp << "\n";
    std::cout << "Auto Dirs:       " << proj.auto_dirs << " (version: " << proj.dirs << ")\n";
    std::cout << "Auto Gitignore:  " << proj.auto_gitignore << " (version: " << proj.gitignore << ")\n";
    std::cout << "Auto Makefile:   " << proj.auto_mkfile << " (version: " << proj.mkfile << ")\n";

    std::cout << "Libraries (" << proj.ndepLibs.size() << "):\n";
    for (const auto& lib : proj.ndepLibs) {
        std::cout << "  - Name: " << lib.name
                  << ", Version: " << lib.version
                  << ", Active: " << lib.active
                  << ", Valid(any): " << config::isLibValid(lib, false)
                  << ", Valid(active): " << config::isLibValid(lib, true)
                  << "\n";
    }

    return 0;
}