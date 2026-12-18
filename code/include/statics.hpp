#pragma once
#include<unordered_map>
#include<string>

enum class CMDS{
    INIT,
    FIX,
    EXEC,
    SETCPP, //setcpp 'version'
    SETMKF, //setmkf 'version'
    SETGIG, //setgig `version`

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
    INVALID_MAKEFILE_STRING,
    UNK
};

enum class MAKEFILE_KEYWORD{

    CPPSTD,
    LIBS,
    PROJNAME,
    RUN_ARGS,

    UNK
};

class statics{
public:
    static inline const std::unordered_map<std::string, CMDS> commands = []{
        std::unordered_map<std::string, CMDS> m;
        m["init"] = CMDS::INIT;
        m["fix"] = CMDS::FIX;
        m["exec"] = CMDS::EXEC;
        m["setcpp"] = CMDS::SETCPP;
        m["setmkf"] = CMDS::SETMKF;
        m["setgig"] = CMDS::SETGIG;
        return m;
    }();


    static inline const std::unordered_map<std::string, MAKEFILE_KEYWORD> makefile_keywords = []{
        std::unordered_map<std::string, MAKEFILE_KEYWORD> m;
        m["CPPSTD"] = MAKEFILE_KEYWORD::CPPSTD;
        m["LIBS"] = MAKEFILE_KEYWORD::LIBS;
        m["PROJNAME"] = MAKEFILE_KEYWORD::PROJNAME;
        m["RUN_ARG"] = MAKEFILE_KEYWORD::RUN_ARGS;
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
