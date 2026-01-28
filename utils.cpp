#include "utils.h"
#include <SDL2/SDL_ttf.h>
#include <iostream>

SDL_Texture *createTextTexture(SDL_Renderer *renderer, TTF_Font *font,
                               const std::string &text, SDL_Color color,
                               int &outW, int &outH) {
  SDL_Surface *surface = TTF_RenderText_Blended(font, text.c_str(), color);
  if (!surface) {
    std::cout << "TTF error: " << TTF_GetError() << std::endl;
    return nullptr;
  }

  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  if (!texture) {
    std::cout << "SDL error: " << SDL_GetError() << std::endl;
    SDL_FreeSurface(surface);
    return nullptr;
  }

  outW = surface->w;
  outH = surface->h;

  SDL_FreeSurface(surface);
  return texture;
}
