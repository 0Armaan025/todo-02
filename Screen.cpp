#include "Screen.h"
#include <SDL2/SDL.h>
#include <iostream>
#include <string>
using namespace std;

Screen::Screen(int w, int h, int xPos, int yPos, SDL_Renderer *myRenderer) {
  width = w;
  height = h;
  x = xPos;
  y = yPos;
  renderer = myRenderer;

  screenRect = {x, y, width, height};
}

void Screen::update(const SDL_Event &e) {
  if (e.type == SDL_MOUSEBUTTONDOWN) {
    int mx = e.button.x;
    int my = e.button.y;

    if (mx >= screenRect.x && mx <= screenRect.x + screenRect.w &&
        my >= screenRect.y && my <= screenRect.y + screenRect.h) {
      cout << "Screen clicked 💥" << endl;
    }
  }
}

void Screen::render() {

  SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
  SDL_RenderFillRect(renderer, &screenRect);

  if (home) {
    cout << "home" << endl;
  }

  else {
    cout << "not home" << endl;
  }
}
