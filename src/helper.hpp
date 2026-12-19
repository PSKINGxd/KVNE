#pragma once
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <windows.h>
#include <string>

inline const char* Cname = "KVN Engine"; // Char Name
inline LPCSTR Lname = "KVN Engine";      // LPCSTR Name
inline std::string Sname = "KVN Engine"; // String Name

inline static SDL_Window* window = nullptr;
inline static SDL_Renderer* renderer = nullptr;

inline static bool initialization = false;

namespace Reorite{
    static void msgBoxA(LPCSTR msg = "ERROR", UINT type = MB_ICONERROR){
        MessageBoxA(NULL, msg, Lname, type);
    }

    static void errorCleanup(LPCSTR msg, SDL_Window* window = nullptr, SDL_Renderer* renderer = nullptr, bool termination = true){
        msgBoxA(msg);
        if(renderer) SDL_DestroyRenderer(renderer);
        if(window) SDL_DestroyWindow(window);

        renderer = nullptr;
        window = nullptr;
        if(termination){ 
            IMG_Quit();
            SDL_Quit();
        };
    }

    class Color{
    public:
        inline static int colorR = 0;
        inline static int colorG = 0;
        inline static int colorB = 0;
        inline static int Alpha  = 255;
    };

    class MainRectColor{
    public:
        inline static int colorR = 0;
        inline static int colorG = 0;
        inline static int colorB = 0;
        inline static int Alpha  = 255;
    };

    class Window{
    public:
        inline static std::string name = "Reorite Engine";
        inline static int width = 800;
        inline static int height = 600;
    };
    class System{
    public:
        inline static bool Vsync = true;
        inline static bool GPU = false;
    };
}