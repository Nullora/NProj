#pragma once
#include<config.hpp>

namespace out{

    inline std::string GetBool(const bool& val){
        if(val) return "true";
        return "false";
    }



    inline std::string GetProjectDetail(const config::Project& proj){
        std::string ret;
        ret += "-------- Project Details ---------- \n";
        ret += "Project Name:    " + proj.projName + "\n";
        ret += "C++ Standard:    " + proj.cpp + "\n";
        ret += "Auto Dirs:       " + GetBool(proj.auto_dirs) + " (version: " + proj.dirs + ")\n";
        ret += "Auto Gitignore:  " + GetBool(proj.auto_gitignore) + " (version: " + proj.gitignore + ")\n";
        ret += "Auto Makefile:   " + GetBool(proj.auto_mkfile) + " (version: " + proj.mkfile + ")\n";

        ret += "Libraries (" + std::to_string(proj.ndepLibs.size()) + "):\n";
        for (const auto& lib : proj.ndepLibs) {
            ret += "  - Name: " + lib.name
                    + ", Version: " + lib.version
                    + ", Active: " + GetBool(lib.active)
                    + ", Valid(any): " + GetBool(config::isLibValid(lib, false))
                    + ", Valid(active): " + GetBool(config::isLibValid(lib, true))
                    + "\n";
        }
        return ret;
    }

    inline std::string GetNdepConfigDetail(const config::NdepConfig& conf){
        std::string ret;
        ret += "\n-------------- NDep Config --------------- \n";
        ret += "VS-Solution: "+GetBool(conf.vs_solution)+'\n';
        ret += "DIR_DEBUG: "+ GetBool(conf.dir_debug)+'\n';
        ret += "MDATA_DEBUG: "+GetBool(conf.mdata_debug)+'\n';
        ret += "Force Sign: "+GetBool(conf.force_sign)+'\n'; 
        return ret;
    }
}