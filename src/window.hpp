#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <string>

#include "helper.hpp"
#include "lib/initializer.hpp"

namespace KVNE{
    class Window{
    public:
        inline static std::string name = "KiiZExd Visual Novel Engine";
        inline static int width = 800;
        inline static int height = 600;
    };
    class System{
    public:
        inline static bool Vsync = true;
        inline static bool GPU = false;
    };
}

namespace KVNE{
    class Start : private KVNEinit{
    public:
        static bool Init(bool saveConfig = true, bool loadConfig = false){
            if(!KVNEinit::Initializer()){
                KVNE::msgBoxA("Initialization Process Failed");
                return KVNEinit::Initializer();
            }

            if(saveConfig) KVNEsystem::Save();
            if(loadConfig) KVNEsystem::Load();

            if(SDL_Init(SDL_INIT_VIDEO) != 0){
                KVNE::msgBoxA("SDL Init Failed");
                return false;
            }

            window = SDL_CreateWindow(KVNE::Window::name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, KVNE::Window::width, KVNE::Window::height, SDL_WINDOW_SHOWN);
            if(!window){
                KVNE::errorCleanup("Window Creation Failed");
                return false;
            }

            renderer = SDL_CreateRenderer(window, -1, (KVNE::System::GPU ? SDL_RENDERER_ACCELERATED : SDL_RENDERER_SOFTWARE) | (KVNE::System::Vsync ? SDL_RENDERER_PRESENTVSYNC : 0));
            if(!renderer){
                KVNE::errorCleanup("Renderer Failed", window);
                return false;
            }

            return true;
        }
    };

    static void cleanup(){
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    static bool Running(){
        SDL_Event e;
        while(SDL_PollEvent(&e)) if(e.type == SDL_QUIT) return false;

        return true;
    }

    static void Update(){
        // Clamp Color
        KVNE::Color::colorR = SDL_clamp(KVNE::Color::colorR, 0, 255);
        KVNE::Color::colorG = SDL_clamp(KVNE::Color::colorG, 0, 255);
        KVNE::Color::colorB = SDL_clamp(KVNE::Color::colorB, 0, 255);
        KVNE::Color::Alpha  = SDL_clamp(KVNE::Color::Alpha, 0, 255);
        SDL_SetRenderDrawColor(renderer, KVNE::Color::colorR, KVNE::Color::colorG, KVNE::Color::colorB, KVNE::Color::Alpha);
        SDL_RenderClear(renderer);
    }
    static void Render(){
        SDL_RenderPresent(renderer);
    }
}