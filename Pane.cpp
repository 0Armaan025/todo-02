#include "Pane.h"
#include "Tile.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_mouse.h>
#include "Screen.h"
#include <iostream>
#include <vector>
using namespace std;

Pane::Pane(vector<Tile *> myTiles, SDL_Renderer *myRenderer) {

  tiles = myTiles;
  paneRect = {0, 0, 300, 700};
  renderer = myRenderer;

  cout << "Pane constructor initalized" << endl;
  defaultCursor = SDL_GetDefaultCursor();
  SDL_SetCursor(defaultCursor);
}

Pane::~Pane() {
  cout << "destruct" << endl;

  for (auto *tile : tiles) {
    delete tile;
  }
}

void Pane::update(const SDL_Event &e, Screen& screen) {

  if (e.type == SDL_MOUSEBUTTONDOWN) {
    int mx = e.button.x;
    int my = e.button.y;

    if (mx >= paneRect.x && mx <= paneRect.x + paneRect.w && my >= paneRect.y &&
        my <= paneRect.y + paneRect.h) {
      cout << "Pane clicked 💥" << endl;
    }
  }

  for (auto *item : tiles) {
    item->update(e, screen);
  }
}

void Pane::render() {

  SDL_RenderFillRect(renderer, &paneRect);
  for (auto &item : tiles) {
    item->render();
  }
}
