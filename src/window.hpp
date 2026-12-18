#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <string>

#include "helper.hpp"
#include "lib/initializer.hpp"

namespace Reorite{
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

namespace Reorite{
    class Start : private ReoriteInit{
    public:
        static bool Init(bool saveConfig = true, bool loadConfig = false){
            if(!ReoriteInit::Initializer()){
                Reorite::msgBoxA("Initialization Process Failed");
                return ReoriteInit::Initializer();
            }

            if(saveConfig) ReoriteSystem::Save();
            if(loadConfig) ReoriteSystem::Load();

            if(SDL_Init(SDL_INIT_VIDEO) != 0){
                Reorite::msgBoxA("SDL Init Failed");
                return false;
            }

            window = SDL_CreateWindow(Reorite::Window::name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Reorite::Window::width, Reorite::Window::height, SDL_WINDOW_SHOWN);
            if(!window){
                Reorite::errorCleanup("Window Creation Failed");
                return false;
            }

            renderer = SDL_CreateRenderer(window, -1, (Reorite::System::GPU ? SDL_RENDERER_ACCELERATED : SDL_RENDERER_SOFTWARE) | (Reorite::System::Vsync ? SDL_RENDERER_PRESENTVSYNC : 0));
            if(!renderer){
                Reorite::errorCleanup("Renderer Failed", window);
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
        Reorite::Color::colorR = SDL_clamp(Reorite::Color::colorR, 0, 255);
        Reorite::Color::colorG = SDL_clamp(Reorite::Color::colorG, 0, 255);
        Reorite::Color::colorB = SDL_clamp(Reorite::Color::colorB, 0, 255);
        Reorite::Color::Alpha  = SDL_clamp(Reorite::Color::Alpha, 0, 255);
        SDL_SetRenderDrawColor(renderer, Reorite::Color::colorR, Reorite::Color::colorG, Reorite::Color::colorB, Reorite::Color::Alpha);
        SDL_RenderClear(renderer);
    }
    static void Render(){
        SDL_RenderPresent(renderer);
    }
}