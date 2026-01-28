#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

SDL_Texture *createTextTexture(SDL_Renderer *renderer, TTF_Font *font,
                               const std::string &text, SDL_Color color,
                               int &outW, int &outH);
