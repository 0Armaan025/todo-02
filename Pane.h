#pragma once
#include "Tile.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <vector>

class Pane {
public:
  int width = 40;
  int height = 700; // screen_height
  SDL_Color color = {255, 100, 100, 255};
  SDL_Rect paneRect;

  vector<Tile *> tiles;
  SDL_Renderer *renderer;
  Pane(vector<Tile *> myTiles,
       SDL_Renderer *myRenderer); // will call render fxn only

  ~Pane(); // destruct

  void render();
  void update(const SDL_Event &e);
};
