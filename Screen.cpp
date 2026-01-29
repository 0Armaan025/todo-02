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

  inputField = InputField(400, 150, 500, 50);
  screenRect = {x, y, width, height};
}

void Screen::update(const SDL_Event &e, Text &text) {
  if (e.type == SDL_MOUSEBUTTONDOWN) {
    int mx = e.button.x;
    int my = e.button.y;

    if (mx >= screenRect.x && mx <= screenRect.x + screenRect.w &&
        my >= screenRect.y && my <= screenRect.y + screenRect.h) {
      cout << "Screen clicked 💥" << endl;
    }
  }

  inputField.handleEvent(e, text);
}

void Screen::render(Text &text) {

  SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
  SDL_RenderFillRect(renderer, &screenRect);

  SDL_Color black = {0, 0, 0, 255};
  SDL_Color white = {255, 255, 255, 255};

  if (home) {
    text.render("THE HOME WORKS YAY", white, screenRect.w / 2,
                screenRect.h / 2);
  }

  else {
    cout << "not home" << endl;

    inputField.render(renderer, text);
  }
}
