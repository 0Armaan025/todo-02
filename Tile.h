#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <string>

#include "Screen.h"
using namespace std;

class Tile {
public:
  TTF_Font *font = nullptr;
  string text;
  // no image for now guyz
  SDL_Rect tileRect;
  SDL_Texture *textTexture = nullptr;
  int x, y, w, h;

  bool isHovering = false;
  SDL_Renderer *renderer = nullptr;

  Tile(TTF_Font *myFont, string myText, int x, int y, int w, int h,
       SDL_Renderer *myRenderer);
  ~Tile();
  void render();

  SDL_Cursor *handCursor = nullptr;
  SDL_Cursor *arrowCursor = nullptr;
  void update(const SDL_Event &e, Screen &screen);
};
