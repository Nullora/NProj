#pragma once
#include<statics.hpp>
#include<config.hpp>
#include<string>
#include<vector>
#include<filesystem>

class parser{
public:
    static inline std::string handleInputs(int& argc, char* argv[]){
        if (argc < 2) return "No command. \n";
        //get variables
        std::vector<std::string> variables(argv + 2, argv + argc);
        //remove flags from variables and put them in seperate vector
        std::vector<std::string> flags= {};
        for(auto it = variables.begin(); it != variables.end();){
            if(it->starts_with("-")){
                if(GetFlagLog(*it).flag==FLAGS::UNK) continue;
                flags.push_back(*it);
                it = variables.erase(it);
            }else{
                ++it;
            }
        }

        // identify command
        CMDS command = GetCommand(argv[1]);
        std::string out = "";
        switch(command){
            case CMDS::UNK:
                return "Unknown command [" + std::string(argv[1]) + "] \n";
            
            case CMDS::INIT:
                if(variables.size() < 1) return "Usage: `np init {projname}`";
                if(!config::WriteDefaultFile(".nframe/proj.n", variables[0], 1)){
                     out += "Unable to make new project file. \n";
                     out += "Last config error: " + config::GetLastErrorMessage() + "\n";
                     return out;
                }
                return "Successfully made project [" + std::string(variables[0]) + "] \n";
            
        }
        return "SEVERR? \n";
    }

private:
    typedef struct FlagLog{
        FLAGS flag;
        std::string value;
    }FlagLog;

    static inline FlagLog GetFlagLog(const std::string& flag){
        if(!flag.starts_with("-")) return {FLAGS::UNK};
        std::size_t inc = flag.find('=');
        if(inc==std::string::npos) return {FLAGS::UNK};
        std::string flag_str = flag.substr(1,inc-1);
        std::string value = flag.substr(inc+1);
        auto it = statics::flags.find(flag_str);
        if (it == statics::flags.end()) return {FLAGS::UNK, value};
        return {it->second, value};
    }

    static inline CMDS GetCommand(const std::string& cmd_str){
        auto it = statics::commands.find(cmd_str);
        if(it == statics::commands.end()) return CMDS::UNK;
        return it->second;
    }
};