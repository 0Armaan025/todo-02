#pragma once

#include "Text.h"
#include "input.h"
#include <SDL2/SDL.h>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Screen {
public:
  int width, height, x, y;
  bool home = false;

  bool isHovering = false;
  vector<string> tasks;
  SDL_Rect addBtnRect;
  SDL_Renderer *renderer = nullptr;
  SDL_Color color = {100, 100, 100, 255};
  Screen(int w, int h, int xPos, int yPos, SDL_Renderer *myRenderer);
  Screen();

  SDL_Rect screenRect;

  SDL_Cursor *handCursor, *arrowCursor;
  InputField inputField;
  void update(const SDL_Event &e, Text &text);
  void render(Text &text);
};
