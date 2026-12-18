#pragma once

#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

#include "src/helper.hpp"

class KVNEinit{
protected:
    static bool Initializer(){
        //Variables
        std::string Er;
        std::error_code mkDir;
        std::error_code delDir;
        std::filesystem::path temp = "KVNEstartupInitializer";
        
        std::filesystem::create_directories(temp, mkDir);
        if(mkDir){
            Er = mkDir.message();
            KVNE::msgBoxA(Er.c_str());
            return false;
        }

        std::ofstream tempfile(temp / "KVNETEMP.kvne");
        if(!tempfile){
            KVNE::msgBoxA("Cannot Create any Files");
            return false;
        }
        tempfile << "PS";
        tempfile.close();
        std::filesystem::remove_all(temp, delDir);
        if(delDir){
            Er = delDir.message();
            KVNE::msgBoxA(Er.c_str());
            return false;
        }

        return true;
    }
};