#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <string>

#include "Screen.h"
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

  arrowCursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
  handCursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
}

Tile::~Tile() {
  if (textTexture)
    SDL_DestroyTexture(textTexture);
  textTexture = nullptr;
}

void Tile::update(const SDL_Event &e, Screen &screen) {

  int mouseX, mouseY;

  SDL_GetMouseState(&mouseX, &mouseY);

  bool nowHovering = mouseX >= tileRect.x &&
                     mouseX <= tileRect.x + tileRect.w &&
                     mouseY >= tileRect.y && mouseY <= tileRect.y + tileRect.h;

  if (nowHovering && !isHovering) {
    SDL_SetCursor(handCursor);

    isHovering = true;
  }

  else if (!nowHovering && isHovering) {
    SDL_SetCursor(arrowCursor);
    isHovering = false;
  }
  if (e.type == SDL_MOUSEBUTTONDOWN && nowHovering) {

    if (text == "Todo") {
      screen.home = false;
    } else {
      screen.home = true;
    }
    cout << "Tile clicked 💥" << endl;
  }
}

void Tile::render() {
  if (!textTexture) {
    std::cout << "NO TEXTURE\n";
    return;
  }

  SDL_RenderCopy(renderer, textTexture, nullptr, &tileRect);
}
