#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <string>

#include "helper.hpp"

namespace KVNE{
    class Window{
    public:
        inline static std::string name = "KiiZExd VN Engine";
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
    static void Init(){
        if(SDL_Init(SDL_INIT_VIDEO) != 0){
            KVNE::msgBoxA("SDL Init Failed");
            return;
        }

        window = SDL_CreateWindow(KVNE::Window::name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, KVNE::Window::width, KVNE::Window::height, SDL_WINDOW_SHOWN);
        if(!window){
            KVNE::errorCleanup("Window Creation Failed");
            return;
        }

        renderer = SDL_CreateRenderer(window, -1, (KVNE::System::GPU ? SDL_RENDERER_ACCELERATED : SDL_RENDERER_SOFTWARE) | (KVNE::System::Vsync ? SDL_RENDERER_PRESENTVSYNC : 0));
        if(!renderer){
            KVNE::errorCleanup("Renderer Failed", window);
            return;
        }
    }

    static void cleanup(){
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    static bool Running(){
        SDL_Event e; bool quit = false;
        while(!quit){
            while(SDL_PollEvent(&e)) if(e.type == SDL_QUIT) quit = true;
        }

        return true;
    }

    static void Update(){
        SDL_SetRenderDrawColor(renderer, KVNE::Color::colorR, KVNE::Color::colorG, KVNE::Color::colorB, KVNE::Color::Alpha);
        SDL_RenderClear(renderer);
    }
    static void Render(){
        SDL_RenderPresent(renderer);
    }
}