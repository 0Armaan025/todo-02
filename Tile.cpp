#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <string>

#include "Tile.h"
#include "utils.h"

using namespace std;

Tile::Tile(TTF_Font *myFont, string myText, int x, int y, int w, int h,
           SDL_Renderer *myRenderer) {
  font = myFont;
  text = myText;
  renderer = myRenderer;

  tileRect = {x, y, w, h};

  SDL_Color white = {255, 255, 255, 255};
  SDL_Color black = {0, 0, 0, 255};
  int textW = 72, textH = 72;
  textTexture = createTextTexture(renderer, font, text, black, textW, textH);

  tileRect.w = textW;
  tileRect.h = textH;
}

Tile::~Tile() {
  if (textTexture)
    SDL_DestroyTexture(textTexture);
  textTexture = nullptr;
}

void Tile::update(const SDL_Event &e) {
  if (e.type == SDL_MOUSEBUTTONDOWN) {
    int mx = e.button.x;
    int my = e.button.y;

    if (mx >= tileRect.x && mx <= tileRect.x + tileRect.w && my >= tileRect.y &&
        my <= tileRect.y + tileRect.h) {
      cout << "Tile clicked 💥" << endl;
    }
  }
}

void Tile::render() {
  if (!textTexture) {
    std::cout << "NO TEXTURE\n";
    return;
  }

  SDL_RenderCopy(renderer, textTexture, nullptr, &tileRect);
}
