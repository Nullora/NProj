#pragma once 
#include<pugi/pugixml.hpp>
#include<iostream>
#include<vector>

namespace config{

    //ndep lib
    typedef struct Lib{
        bool active;
        std::string name;
        std::string version;
    }Lib;

    typedef struct Project{
        //name
        std::string projName;
        //imported libs
        std::vector<Lib> ndepLibs;
        //build data. (auto makefile, auto gitignore, auto dirs, cpp version, ...)
        //  auto config flags
        bool auto_mkfile;
        bool auto_gitignore;
        bool auto_dirs;
        //  auto config versions
        std::string mkfile;
        std::string gitignore;
        std::string dirs;


        std::string cpp; // /unk/ = not cpp proj. only added to index, not actively managed.
    }Project;

    typedef struct NdepConfig{
        bool vs_solution;
        bool dir_debug;
        bool mdata_debug;
        bool force_sign;
    }NdepConfig;

    typedef struct NpConfig{
        bool cc_allowed; //cross-communication allowed with this project. {default = true};
    }NpConfig;

    typedef struct ConfigFile{
        Project project;
        NpConfig np_config;
        NdepConfig ndep_config;
    }ConfigFile;


    bool isLibValid(const Lib lib, bool active=0){
        if(lib.name!="/unk/" && lib.version!="/unk/"){ 
            if(active) {if(lib.active) return 1;}
            return 1;
        }
        return 0;
    }

    inline ConfigFile GetFile(const std::string& path){
        Project proj{"/unk/"};
        NpConfig np_config;
        NdepConfig ndep_config;

        bool mod = false;
        pugi::xml_document doc;
        pugi::xml_parse_result result = doc.load_file(path.c_str());
        if(!result) {
            std::cerr << "[XML] config load failed: "<<result.description() << "\n";
            return {proj, np_config, ndep_config};
        }
        pugi::xml_node proj_root = doc.child("proj"); //project data.
        pugi::xml_node np_config_root = doc.child("npconfig"); //for np local config file.
        pugi::xml_node ndep_config_root = doc.child("ndepconfig"); //for ndep local config file.
        //check for roots.
        if (!proj_root){ std::cerr << "[XML] Missing <proj> root element. \n";}
        if (!np_config_root) { std::cerr << "[XML] Missing <npconfig> root element. \n";}
        if (!ndep_config_root) { std::cerr << "[XML] Missing <ndepconfig> root element. \n";}

        bool autofix = np_config_root.child("autoFix").text().as_bool(false);

        //header + project name.
        proj.projName = proj_root.child("projectName").text().as_string("/unk/"); //default /unk/

        //build data
        proj.cpp = proj_root.child("cpp").text().as_string("/unk/");
        //auto configs
        proj.auto_dirs = proj_root.child("dirs").attribute("active").as_bool(false);
        proj.auto_gitignore = proj_root.child("gitignore").attribute("active").as_bool(false);
        proj.auto_mkfile = proj_root.child("mkfile").attribute("active").as_bool(false);
        //auto configs preferred versions
        proj.dirs = proj_root.child("dirs").text().as_string("/def/"); // /def/ = default global version. 
        proj.gitignore = proj_root.child("gitignore").text().as_string("/def/");
        proj.mkfile = proj_root.child("mkfile").text().as_string("/def/"); 

        //get ndep libs.
        for(pugi::xml_node lib : proj_root.child("nlibs").children("lib")){
            Lib ndeplib{};
            ndeplib.version = lib.attribute("version").as_string("/unk/");
            ndeplib.active = lib.attribute("active").as_bool(false);
            ndeplib.name = lib.text().as_string("/unk/");
            proj.ndepLibs.push_back(ndeplib);
        }

        if(mod){
            if(!doc.save_file(path.c_str())) std::cerr << "[XML] Failed to autofill/save xml. \n";
        }

        return {proj, np_config, ndep_config};
    }
};