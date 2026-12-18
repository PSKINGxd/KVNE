
#pragma once

#include <SDL2/SDL.h>
#include "src/helper.hpp"

namespace KVNE{
    class Draw{
    public:
        static void Rectangle(int x, int y, int w, int h){
            SDL_SetRenderDrawColor(renderer, KVNE::MainRectColor::colorR, KVNE::MainRectColor::colorG, KVNE::MainRectColor::colorB, KVNE::MainRectColor::Alpha);

            SDL_Rect rex = {x, y, w, h};

            SDL_RenderFillRect(renderer, &rex);
        }
        static void RectangleBound(int x, int y, int w, int h){
            SDL_SetRenderDrawColor(renderer, KVNE::MainRectColor::colorR, KVNE::MainRectColor::colorG, KVNE::MainRectColor::colorB, KVNE::MainRectColor::Alpha);

            SDL_Rect rex = {x, y, w, h};

            SDL_RenderDrawRect(renderer, &rex);
        }
    };
}
