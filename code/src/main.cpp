#include <config.hpp>
#include <iostream>

int main() {
    config::WriteDefaultFile("data/test.xml", "nexus");
    config::ConfigFile file = config::ReadFile("data/test.xml");
    config::Project proj = file.project;

    std::cout << std::boolalpha;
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

    std::cout << "\n--- NProj Config: \n";
    std::cout << "Cross-Communication: "<< file.np_config.cc_allowed << std::endl;

    std::cout << "\n--- NDep Config: \n";
    std::cout << "VS-Solution: "<<file.ndep_config.vs_solution<<std::endl;
    std::cout << "DIR_DEBUG: "<<file.ndep_config.dir_debug<<std::endl;
    std::cout << "MDATA_DEBUG: "<<file.ndep_config.mdata_debug<<std::endl;
    std::cout << "Force Sign: "<<file.ndep_config.force_sign<<std::endl; 
    return 0;
}