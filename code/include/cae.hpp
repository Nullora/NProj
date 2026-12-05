// Config Automatic Execution Module. (makes the auto actions: auto_gitignore, auto_makefile, auto_directory)
#pragma once
#include <statics.hpp>
#include <config.hpp>
#include <vector>
#include <unordered_map>
#include <filesystem>
#include <fstream>

class cae{
public:
    //store last error for debug and bs 
    static inline CAE_LE lasterr = CAE_LE::UNK;
    //Return makefile template string. fed into the string manipulated + autocompleter based on proj details
    //default path_in = "/def/", if an input is put, its used as the template instead. custom templates are otw once i finish the actual parsing
    static inline std::string ImportMakeFile(const std::string& path_in = "/def/"){
        //copy path reference into changeably copy, theres a better way to do this but idk it lol
        std::string path;
        if(path_in=="/def/") path = "/NFramework/.np/temps/mkfile/makefile.nt";
        else {path=path_in;}
        if(!std::filesystem::exists(path)){ lasterr = CAE_LE::NON_EXISTANT_IMPORT; return "/unk/"; }

        //get content as string for later string manipulation and autocompleting based on project details.
        std::ifstream file(path, std::ios::binary);
        std::string bytes(std::filesystem::file_size(path), '\0');
        file.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        file.close();
        return bytes;
    }

    //just a copy of ImportMakeFile.
    //Return gitignore template string. fed into the string manipulator + autocompleter based on proj details
    static inline std::string ImportGitIgnore(const std::string& path_in = "/def/"){
        std::string path;
        if(path_in=="/def/") path = "/NFramework/.np/temps/gitignore/gitignore.nt";
        else {path = path_in;}
        if(!std::filesystem::exists(path)) { lasterr = CAE_LE::NON_EXISTANT_IMPORT; return "/unk/";}
        
        std::ifstream file(path, std::ios::binary);
        std::string bytes(std::filesystem::file_size(path), '\0');
        file.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        file.close();
        return bytes;
    }

};