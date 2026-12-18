#pragma once
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <windows.h>
#include <string>

const char* Cname = "KVNE"; // Char Name
LPCSTR Lname = "KVNE";      // LPCSTR Name
std::string Sname = "KVNE"; // String Name

namespace KVNE{
    static void msgBoxA(LPCSTR msg = "ERROR", UINT type = MB_ICONERROR){
        MessageBoxA(NULL, msg, Lname, type);
    }

    static void errorCleanup(LPCSTR msg, SDL_Window* window = nullptr, SDL_Renderer* renderer = nullptr, bool termination = true){
        msgBoxA(msg);
        if(renderer) SDL_DestroyRenderer(renderer);
        if(window) SDL_DestroyWindow(window);
        if(termination) SDL_Quit();
    }
}