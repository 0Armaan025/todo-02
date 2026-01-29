#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <string>
using namespace std;

class Text {
public:
  string text;
  SDL_Color color;
  SDL_Rect textRect;
  SDL_Texture *textTexture = nullptr;
  SDL_Renderer *renderer = nullptr;
  TTF_Font *font = nullptr;

  int fontW = 36, fontH = 36;

  int x, y, height, width;
  Text(SDL_Renderer *myRenderer);
  Text();
  ~Text();

  void update(const SDL_Event &e);
  void render(string myText, SDL_Color myColor, int xPos, int yPos,
              int fontW = 36, int fontH = 36);
};
