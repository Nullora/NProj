#pragma once
#include<statics.hpp>
#include<config.hpp>
#include<cae.hpp>
#include<string>
#include<vector>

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
                if(GetFlagLog(*it).flag==FLAGS::UNK){ ++it; continue; }
                flags.push_back(*it);
                it = variables.erase(it);
            }else{
                ++it;
            }
        }

        // identify command
        CMDS command = GetCommand(argv[1]);
        std::string out = "";
        std::string makefile;
        switch(command){
            case CMDS::UNK:
                return "Unknown command [" + std::string(argv[1]) + "] \n";

            // --------- INIT / EXEC COMMANDS --------------
            case CMDS::INIT:
                if(variables.size() < 1) return "Usage: `np init {projname}` \n";
                if(!config::WriteDefaultFile(".nframe/proj.n", variables[0], 1)){
                     out += "Unable to make new project file. \n";
                     out += "Last config error: " + config::GetLastErrorMessage() + "\n";
                     return out;
                }
                return "Successfully made project [" + std::string(variables[0]) + "] \n";
            case CMDS::EXEC:
                //ik reading the same file 4 times is probably not the quickest way to do this, but idm waiting 1 extra millisecond lol
                makefile = cae::ImportMakeFile(config::ReadFile(".nframe/proj.n").project.mkfile);
                if(!cae::AutofillMakefile(makefile, config::ReadFile(".nframe/proj.n").project)) return "error autofilling makefile. \n";
                if(!cae::AutomakeDirs())return "error making directories. \n";
                if(!cae::NewFile("Makefile", makefile)) return "error copying autofilled makefile into new file. \n";
                if(!cae::NewFile(".gitignore", cae::ImportGitIgnore(config::ReadFile(".nframe/proj.n").project.gitignore))) return "error copying template gitignore. \n";
                makefile = cae::ImportCompileFlags(config::ReadFile(".nframe/proj.n").project.compileflags);
                //cae::AutofillMakefile is a misleading name now cz its autofilling other stuff using the same delimiters/keywords, will fix when i give enough of a fuck
                if(!cae::AutofillMakefile(makefile, config::ReadFile(".nframe/proj.n").project)) return "error autofilling compile_flags.txt \n";
                if(!cae::NewFile("compile_flags.txt", makefile)) return "error copying template compile_flags.txt \n";
                return "Successfully executed NP template. \n";
            case CMDS::FIX:
                return "not added yet. \n";

            // ---------- SET COMMANDS -----------
            case CMDS::SETCPP:
                if(variables.size()<1) return "Usage: `np setcpp {version number}` \n";
                if(!config::ModifyField(".nframe/proj.n", "cpp", variables[0])) return "Could not set CPP version. \n";
                return "CPP version set to cpp" + variables[0] + "\n";

            case CMDS::SETMKF:
                if(variables.size()<1) return "Usage: `np setmkf {makefile template name}` \n";
                if(!config::ModifyField(".nframe/proj.n", "mkfile", variables[0])) return "Could not set MKF template name. \n";
                return "MKF template set to `"+variables[0]+"` \n";

            case CMDS::SETGIG:
                if(variables.size()<1) return "Usage: `np setgig {gitignore template name}` \n";
                if(!config::ModifyField(".nframe/proj.n", "gitignore", variables[0])) return "Could not set GIG template name. \n";
                return "GIG template set to `"+variables[0]+"` \n";

        }
        return "SEV_ERR? \n";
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
