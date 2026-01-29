#pragma once

#include <SDL2/SDL.h>
#include <iostream>
#include <string>
using namespace std;

class Screen {
public:
  int width, height, x, y;
  bool home = false;

  SDL_Renderer *renderer = nullptr;
  SDL_Color color = {100, 100, 100, 255};
  Screen(int w, int h, int xPos, int yPos, SDL_Renderer *myRenderer);
  Screen();

  SDL_Rect screenRect;

  void update(const SDL_Event &e);
  void render();
};
