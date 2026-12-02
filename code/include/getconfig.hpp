#pragma once 
#include<pugi/pugixml.hpp>
#include<iostream>
#include<vector>
#include<unordered_map>

namespace config{

    enum Config{
        CPP, //cpp20, cpp17, wtvr
        MKFILE
    };


    static std::unordered_map<Config, std::string> GetConfigs(const std::string& path){
        std::unordered_map<Config, std::string> values {};
        pugi::xml_document doc;
        pugi::xml_parse_result result = doc.load_file(path.c_str());
        if(!result) {
            std::cerr << "config load failed [pugixml]: "<<result.description() << "\n";
            doc.append_child("config");
        }
        pugi::xml_node root = doc.child("config");
        if (!root){ std::cerr << "Missing <config> root element\n"; return values;}

        const char* version = root.attribute("version").as_string("1.0"); //default 1.0
        std::string proj_name = root.child("projectName").text().as_string("/unnamed/"); //default /unnamed/
        int projid = root.child("projId").text().as_int(0);//default 0000

    }
};