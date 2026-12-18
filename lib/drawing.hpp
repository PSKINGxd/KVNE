#pragma once

#include <SDL2/SDL.h>
#include "src/helper.hpp"

namespace KVNE{
    class Draw{
    protected:
        SDL_Rect rex;        
    public:
        static void Rectangle(int x, int y, int w, int h){
            SDL_SetRenderDrawColor(renderer, KVNE::MainRectColor::colorR, KVNE::MainRectColor::colorG, KVNE::MainRectColor::colorB, KVNE::MainRectColor::Alpha);
            rex = {x, y, w, h};
            SDL_RenderFillRect(renderer, &rex);
        }
    };
}