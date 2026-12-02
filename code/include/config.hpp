#pragma once 
#include<pugi/pugixml.hpp>
#include<iostream>
#include<vector>

namespace config{

    typedef struct Lib{
        bool active;
        std::string name;
        std::string version;
    }Lib;

    typedef struct Project{
        //expected np version.
        std::string ReadVersion;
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


    bool isLibValid(const Lib lib, bool active=0){
        if(lib.name!="/unk/" && lib.version!="/unk/"){ 
            if(active) {if(lib.active) return 1;}
            return 1;
        }
        return 0;
    }

    inline Project GetConfigs(const std::string& path){
        Project proj{"/unk/"};
        pugi::xml_document doc;
        pugi::xml_parse_result result = doc.load_file(path.c_str());
        if(!result) {
            std::cerr << "config load failed [pugixml]: "<<result.description() << "\n";
            return proj;
        }
        pugi::xml_node root = doc.child("nproj");
        if (!root){ std::cerr << "Missing <nproj> root element\n";}

        //header + project name.
        proj.ReadVersion = root.attribute("version").as_string("/unk/"); //default /unk/
        proj.projName = root.child("projectName").text().as_string("/unk/"); //default /unk/

        //build data
        proj.cpp = root.child("cpp").text().as_string("/unk/");
        //auto configs
        proj.auto_dirs = root.child("dirs").attribute("active").as_bool(false);
        proj.auto_gitignore = root.child("gitignore").attribute("active").as_bool(false);
        proj.auto_mkfile = root.child("mkfile").attribute("active").as_bool(false);
        //auto configs preferred versions
        proj.dirs = root.child("dirs").text().as_string("/def/"); // /def/ = default global version. 
        proj.gitignore = root.child("gitignore").text().as_string("/def/");
        proj.mkfile = root.child("mkfile").text().as_string("/def/"); 

        //get ndep libs.
        for(pugi::xml_node lib : root.child("nlibs").children("lib")){
            Lib ndeplib{};
            ndeplib.version = lib.attribute("version").as_string("/unk/");
            ndeplib.active = lib.attribute("active").as_bool(false);
            ndeplib.name = lib.text().as_string("/unk/");
            proj.ndepLibs.push_back(ndeplib);
        }
        return proj;
    }
};