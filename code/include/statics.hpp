#pragma once 
#include<unordered_map>
#include<string>

enum class CMDS{
    INIT,
    FIX,
    EXEC,
    UNK
};

enum class FLAGS{
    CC,
    UNK
};

enum class CONFIG_LE{
    PROJECT_FILE_ALREADY_EXISTS,
    XML_SAVE_ERROR,
    UNK
};

enum class CAE_LE{
    NON_EXISTANT_IMPORT,
    UNK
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
    static inline const std::unordered_map<std::string, FLAGS> flags = []{
        std::unordered_map<std::string, FLAGS> m;
        m["cc"] = FLAGS::CC;
        return m;
    }();
    static inline const std::unordered_map<CONFIG_LE, std::string> config_em = []{
        std::unordered_map<CONFIG_LE, std::string> m;
        m[CONFIG_LE::PROJECT_FILE_ALREADY_EXISTS] = "Project file already exists. \n";
        m[CONFIG_LE::UNK] = "Unkown error. \n";
        return m;
    }();
};