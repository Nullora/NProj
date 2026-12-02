#pragma once 
#include<unordered_map>
#include<string>

enum class CMDS{
    INIT,
    FIX,
    EXEC
};

class statics{
public:
    static inline const std::unordered_map<std::string, CMDS> commands = []{
        std::unordered_map<std::string, CMDS> m;
        m["init"] = CMDS::INIT;
        m["fix"] = CMDS::FIX;
        m["exec"] = CMDS::EXEC;
        return m;
    }();
};