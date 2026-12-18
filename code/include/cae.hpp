// Config Automatic Execution Module. (makes the auto actions: auto_gitignore, auto_makefile, auto_directory)
#pragma once
#include "statics.hpp"
#include "config.hpp"
#include <iostream>
#include <unordered_map>
#include <filesystem>
#include <fstream>

struct Sep_cord{
    size_t sep, sep_end;
};

class cae{
public:
    //store last error for debug and bs
    static inline CAE_LE lasterr = CAE_LE::UNK;
    //Return makefile template string. fed into the string manipulated + autocompleter based on proj details
    //default path_in = "/def/", if an input is put, its used as the template instead. custom templates are otw once i finish the actual parsing
    static inline std::string ImportMakeFile(const std::string& path_in = "/def/"){
        //copy path reference into changeably copy, theres a better way to do this but idk it lol
        std::string path;
        if(path_in=="/def/") path = "/NFramework/.np/temps/mkfile/def.nt";
        else {path="/NFramework/.np/temps/mkfile/"+path_in+".nt";}
        if(!std::filesystem::exists(path)){ lasterr = CAE_LE::NON_EXISTANT_IMPORT; return "/unk/"; }

        //get content as string for later string manipulation and autocompleting based on project details.
        std::ifstream file(path, std::ios::binary);
        const auto size = std::filesystem::file_size(path);
        std::string bytes(size, '\0');
        file.read(bytes.data(), static_cast<std::streamsize>(size));
        bytes.resize(static_cast<size_t>(file.gcount()));
        bytes.erase(std::remove(bytes.begin(), bytes.end(), '\r'), bytes.end()); //remove \r so editing software stops adding bitchy extra lines.
        return bytes;
    }

    static inline std::string ImportCompileFlags(const std::string& path_in = "/def/"){
        std::string path;
        if(path_in=="/def/") path = "/NFramework/.np/temps/compileflags/def.nt";
        else{path="/NFramework/.np/temps/compileflags/"+path_in+".nt";}
        if(!std::filesystem::exists(path)){ lasterr = CAE_LE::NON_EXISTANT_IMPORT; return "/unk/"; }

        std::ifstream file(path, std::ios::binary);
        const auto size = std::filesystem::file_size(path);
        std::string bytes(size, '\0');
        file.read(bytes.data(), static_cast<std::streamsize>(size));
        bytes.resize(static_cast<size_t>(file.gcount()));
        bytes.erase(std::remove(bytes.begin(), bytes.end(), '\r'), bytes.end());
        return bytes;
    }

    //just a copy of ImportMakeFile.
    //Return gitignore template string. fed into the string manipulator + autocompleter based on proj details
    static inline std::string ImportGitIgnore(const std::string& path_in = "/def/"){
        std::string path;
        if(path_in=="/def/") path = "/NFramework/.np/temps/gitignore/def.nt";
        else {path="/NFramework/.np/temps/gitignore/"+path_in+".nt";}
        if(!std::filesystem::exists(path)) { lasterr = CAE_LE::NON_EXISTANT_IMPORT; return "/unk/";}

        std::ifstream file(path, std::ios::binary);
        const auto size = std::filesystem::file_size(path);
        std::string bytes(size, '\0');
        file.read(bytes.data(), static_cast<std::streamsize>(size));
        bytes.resize(static_cast<size_t>(file.gcount()));
        bytes.erase(std::remove(bytes.begin(), bytes.end(), '\r'), bytes.end());
        return bytes;
    }

    static inline bool AutomakeDirs(){
        std::error_code ec;
        std::filesystem::create_directory("data", ec);
        std::filesystem::create_directory("docs", ec);
        std::filesystem::create_directories("code/build", ec);
        std::filesystem::create_directories("code/include", ec);
        std::filesystem::create_directories("code/src", ec);
        std::filesystem::create_directories("code/libs", ec);
        if (ec) {
             std::cerr << "Error: " << ec.message() << '\n';
             return false;
         }
        return true;
    }

    static inline bool NewFile(const std::string& name, const std::string& val){
        std::ofstream out(name, std::ios::out | std::ios::trunc);
        if (!out) {
            std::cerr << "Failed to open file\n";
            return false;
        }
        out << val;
        out.close();
        return true;
    }

    //autofill makefile with values.
    static inline bool AutofillMakefile(std::string& makefile_str, const config::Project& proj){
        if(makefile_str=="/unk/") {lasterr = CAE_LE::INVALID_MAKEFILE_STRING; return false; }
        std::string line;
        std::stringstream ss(makefile_str);
        std::ostringstream out;
        bool first_line = true;
        while(std::getline(ss, line)){
            if(!first_line) out << '\n';
            first_line = false;
            //get keyword_string
            std::string keyword;
            Sep_cord cords;
            size_t len;
            if(GetAutofillKeyword(line, keyword, cords)){
            //get keyword enum.
                MAKEFILE_KEYWORD keyword_enum = GetKeyWord(keyword, len);
                len += 4; // +4 cz we wanna get rid of the delimiters !{.....}! and only way im bothering with that is magic numbers. if you have a problem suck my dick
                if(keyword_enum!=MAKEFILE_KEYWORD::UNK){

                    switch(keyword_enum){
                        case MAKEFILE_KEYWORD::CPPSTD:
                            line.replace(cords.sep, len ,proj.cpp);
                            break;
                        case MAKEFILE_KEYWORD::PROJNAME:
                            line.replace(cords.sep, len, proj.projName);
                            break;
                        case MAKEFILE_KEYWORD::RUN_ARGS:
                            line.replace(cords.sep, len, "placeholder!");
                            break;
                        case MAKEFILE_KEYWORD::LIBS:
                            line.replace(cords.sep, len, ""); //empty for now until i deal with linking libs, prob manual for now
                            break;
                        case MAKEFILE_KEYWORD::UNK: //jst to shut clang up, gcc didnt complain abt this but im on zed and forced to use clang (not rly forced but wtvr)
                            break;
                    }
                }
            }
            out << line;

        }
        if(!makefile_str.empty() && makefile_str.back()=='\n'){
            out<<'\n';
        }
        makefile_str = std::move(out).str();
        return true;
    }
private:
    static inline bool GetAutofillKeyword(const std::string& line, std::string& out, Sep_cord& cords){
            const size_t sep = line.find("!{");
            if(sep==std::string::npos) return false;
            const size_t sep_e = line.find("}!");
            if(sep_e==std::string::npos) return false;
            size_t len = sep_e - (sep+2);
            //get autofill keyword
            out = line.substr(sep+2, len);
            cords = {sep, sep_e};
            return true;
    }

    static inline MAKEFILE_KEYWORD GetKeyWord(const std::string& keyword, size_t& size_out){
        auto it = statics::makefile_keywords.find(keyword);
        if(it==statics::makefile_keywords.end()){size_out = 0; return MAKEFILE_KEYWORD::UNK; }
        size_out = keyword.size(); // not rly reliable cz counts emojis as 2 bytes, but its not like anyone is gonna use emojis (i think :p)
        return it->second;
    }

};
