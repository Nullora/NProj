#pragma once
#include<pugi/pugixml.hpp>
#include<statics.hpp>
#include<iostream>
#include<filesystem>
#include<vector>
#include <fstream>

class config{
public:

    //ndep lib
    typedef struct Lib{
        bool active = false;
        std::string name = "/unk/";
        std::string version = "/unk/";
    }Lib;

    typedef struct Project{
        //name
        std::string projName = "/unk/";
        //imported libs
        std::vector<Lib> ndepLibs;
        //build data. (auto makefile, auto gitignore, auto dirs, cpp version, ...)
        //  auto config flags
        bool auto_mkfile = false;
        bool auto_gitignore = false;
        bool auto_dirs = false;
        bool auto_compileflags = false;
        //  auto config versions
        std::string mkfile = "/def/";
        std::string gitignore = "/def/";
        std::string dirs = "/def/";
        std::string compileflags = "/def/";


        std::string cpp = "/unk/"; // /unk/ = not cpp proj. only added to file, not actively handled.
    }Project;

    typedef struct NdepConfig{
        bool vs_solution = false;
        bool dir_debug = false;
        bool mdata_debug = false;
        bool force_sign = false;
    }NdepConfig;

    typedef struct NpConfig{
        bool cc_allowed = true; //cross-communication allowed with project {default = true};
    }NpConfig;

    typedef struct ConfigFile{
        Project project;
        NpConfig np_config;
        NdepConfig ndep_config;
    }ConfigFile;

    //store last errors for later fix / debug.
    static inline CONFIG_LE lasterr = CONFIG_LE::UNK;



    static inline std::string GetLastErrorMessage(){
        auto it = statics::config_em.find(lasterr);
        if(it==statics::config_em.end()) return "[FATAL] Unkown error enum. \n";
        return it->second;
    }


    static inline bool isLibValid(const Lib lib, bool active=0){
        if(lib.name!="/unk/" && lib.version!="/unk/"){
            if(active) {if(lib.active) return 1;}
            return 1;
        }
        return 0;
    }

    static inline ConfigFile ReadFile(const std::string& path){
        Project proj{};
        NpConfig np_config;
        NdepConfig ndep_config;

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


        // -------- project config
        proj.projName = proj_root.child("projectName").text().as_string("/unk/"); //default /unk/

        proj.cpp = proj_root.child("cpp").text().as_string("/unk/");
        //auto configs
        proj.auto_dirs = proj_root.child("dirs").attribute("active").as_bool(true);
        proj.auto_gitignore = proj_root.child("gitignore").attribute("active").as_bool(true);
        proj.auto_mkfile = proj_root.child("mkfile").attribute("active").as_bool(true);
        proj.auto_compileflags = proj_root.child("compileflags").attribute("active").as_bool(true);
        //auto configs preferred versions
        proj.dirs = proj_root.child("dirs").text().as_string("/def/"); // /def/ = default global version.
        proj.gitignore = proj_root.child("gitignore").text().as_string("/def/");
        proj.mkfile = proj_root.child("mkfile").text().as_string("/def/");
        proj.compileflags = proj_root.child("compileflags").text().as_string("/def/");

        //get ndep libs + their configs.
        for(pugi::xml_node lib : proj_root.child("nlibs").children("lib")){
            Lib ndeplib{};
            ndeplib.version = lib.attribute("version").as_string("/unk/");
            ndeplib.active = lib.attribute("active").as_bool(false);
            ndeplib.name = lib.text().as_string("/unk/");
            proj.ndepLibs.push_back(ndeplib);
        }

        //--------- np config
        np_config.cc_allowed = np_config_root.child("cc").text().as_bool(true);

        //---------- ndep config
        ndep_config.vs_solution = ndep_config_root.child("vs_solution").text().as_bool(false);
        ndep_config.dir_debug = ndep_config_root.child("dir_debug").text().as_bool(false);
        ndep_config.mdata_debug = ndep_config_root.child("mdata_debug").text().as_bool(false);
        ndep_config.force_sign = ndep_config_root.child("force_sign").text().as_bool(false);

        return {proj, np_config, ndep_config};
    }

    static inline bool ModifyField(const std::string& path, const std::string& field, const std::string& value, const std::string& parent="proj"){
        pugi::xml_document doc;
        if (!doc.load_file(path.c_str())) {
            std::cerr << "Failed to load XML\n";
            return false;
        }
        pugi::xml_node field_node = doc.child(parent).child(field);
        if (!field_node) {
            std::cerr << "Field not found\n";
            return false;
        }
        field_node.text().set(value);
        if (!doc.save_file(path.c_str(), "  ")) { //
            std::cerr << "Failed to save XML\n";
            return false;
        }
        return true;
    }

    //write default file, np init {projname} || np init
    static inline bool WriteDefaultFile(const std::string& path, const std::string& defaultProjName = "/unk/", bool automake=0) {
        if(automake){
            if(!MakeDefaultFile(path)){
                lasterr = CONFIG_LE::PROJECT_FILE_ALREADY_EXISTS;
                return false;
            }
        }
        pugi::xml_document doc;

        pugi::xml_node decl = doc.prepend_child(pugi::node_declaration);
        decl.append_attribute("version") = "1.0";
        decl.append_attribute("encoding") = "UTF-8";

        // <proj>
        pugi::xml_node proj = doc.append_child("proj");
        proj.append_child("projectName").text().set(defaultProjName.c_str());
        proj.append_child("cpp").text().set("/unk/");

        pugi::xml_node dirs = proj.append_child("dirs");
        dirs.append_attribute("active") = true;
        dirs.text().set("/def/");

        pugi::xml_node gitignore = proj.append_child("gitignore");
        gitignore.append_attribute("active") = true;
        gitignore.text().set("/def/");

        pugi::xml_node mkfile = proj.append_child("mkfile");
        mkfile.append_attribute("active") = true;
        mkfile.text().set("/def/");

        pugi::xml_node compileflags = proj.append_child("compileflags");
        compileflags.append_attribute("active") = true;
        compileflags.text().set("/def/");

        proj.append_child("nlibs");

        // <npconfig>
        pugi::xml_node np = doc.append_child("npconfig");
        np.append_child("cc_allowed").text().set(true);

        // <ndepconfig>
        pugi::xml_node ndep = doc.append_child("ndepconfig");
        ndep.append_child("vs_solution").text().set(false);
        ndep.append_child("dir_debug").text().set(false);
        ndep.append_child("mdata_debug").text().set(false);
        ndep.append_child("force_sign").text().set(false);

        if (!doc.save_file(path.c_str())) {
            std::cerr << "[XML] Failed to write default config: " << path << "\n";
            lasterr = CONFIG_LE::XML_SAVE_ERROR;
            return false;
        }
        return true;
    }

private:
    static inline bool MakeDefaultFile(const std::string& file){
        if(std::filesystem::exists(file)) return false;
        std::filesystem::create_directories(std::filesystem::path(file).parent_path());
        std::ofstream file0(file, std::ios::out);
        return file0.is_open();
    }
};
