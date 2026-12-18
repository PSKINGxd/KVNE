#pragma once

#include <fstream>
#include <filesystem>

#include "src/helper.hpp"
#include "lib/json.hpp"

using json = nlohmann::ordered_json;

namespace KVNEsystem{
    static bool CreateDir(std::filesystem::path path = "KVNE"){
        std::error_code mkdir;
        std::string er;
        std::filesystem::create_directories(path, mkdir);
        if(mkdir){
            er = mkdir.message();
            KVNE::msgBoxA(er.c_str());
            return false;
        }
        return true;
    }
    static void Save(){
        json save;
        std::filesystem::path savepath = "KVNE JSON";
        CreateDir(savepath);

        std::ofstream savefile(savepath / "Renderer Configuration.json");
        if(!savefile){
            KVNE::msgBoxA("Cannot Create a Save File");
            return;
        }

        save["Screen"]["Title"] = KVNE::Window::name;
        save["Screen"]["Width"] = KVNE::Window::width;
        save["Screen"]["Height"]= KVNE::Window::height;
        save["Screen"]["Vsync"] = KVNE::System::Vsync;
        save["Screen"]["GPU"]   = KVNE::System::GPU;

        savefile << save.dump(4);
        savefile.close();
    }

    static void Load(){
        json load;
        std::filesystem::path loadpath = "KVNE JSON/Renderer Configuration.json";

        std::ifstream loadfile(loadpath);

        if(!loadfile.is_open()){
            std::cout << "No Save File Found Creating One" << std::endl;
            KVNEsystem::Save();
            return;
        }

        loadfile >> load;
        loadfile.close();
        KVNE::Window::name  = load["Screen"]["Title"];
        KVNE::Window::width = load["Screen"]["Width"];
        KVNE::Window::height= load["Screen"]["Height"];
        KVNE::System::Vsync = load["Screen"]["Vsync"];
        KVNE::System::GPU   = load["Screen"]["GPU"];
    }
}