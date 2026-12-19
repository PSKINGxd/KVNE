#pragma once

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>

#include "src/helper.hpp"

namespace Reorite{
    namespace Image{
        class Texture{
        private:
            SDL_Surface* image = nullptr;
            SDL_Texture* tex = nullptr;
            int& width = Reorite::Window::width;
            int& height= Reorite::Window::height;
        public:
            void Load(std::string& file){
                image = IMG_Load(file.c_str());
                if(!image){
                    Reorite::msgBoxA(IMG_GetError());
                    return;
                }

                tex = SDL_CreateTextureFromSurface(renderer, image);
                SDL_FreeSurface(image);
                if(!tex){
                    Reorite::msgBoxA(SDL_GetError());
                }
            }

            void Draw(int x, int y){
                if(!tex || !renderer) return;

                SDL_Rect destination = {x, y, width, height};

                SDL_RenderCopy(renderer, tex, nullptr, &destination);
            }

            void Draw(int x, int y, int w, int h){
                if(!tex || !renderer) return;

                SDL_Rect destination = {x, y, w, h};

                SDL_RenderCopy(renderer, tex, nullptr, &destination);
            }

            void Unload(){
                if(tex) SDL_DestroyTexture(tex);
                tex = nullptr;
            }
        };
    }
}