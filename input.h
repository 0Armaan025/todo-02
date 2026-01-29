#pragma once

#include "Text.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
using namespace std;

class InputField {
public:
  InputField(int x, int y, int w, int h);
  InputField();

  void handleEvent(const SDL_Event &e, Text &textRenderer);
  void render(SDL_Renderer *renderer, Text &textRenderer);
  std::string getValue();

private:
  SDL_Rect box;
  std::string value;
  bool focused = true;
};
