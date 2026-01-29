#include "Pane.h"
#include "Screen.h"
#include "Tile.h"
#include "utils.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_video.h>
#include <iostream>
#include <vector>
using namespace std;

int seconds_left_in_day() {
  time_t now = time(NULL);
  struct tm *local = localtime(&now);

  int seconds_today = local->tm_hour * 60 + local->tm_min;

  return 1440 - seconds_today;
}

int main() {

  int HEIGHT = 700, WIDTH = 1400;

  TTF_Font *font, *smallFont;

  vector<Tile *> tiles;

  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    cout << "sdl error: " << SDL_GetError() << endl;
  }

  SDL_Window *window = SDL_CreateWindow("todo - 02", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT,
                                        SDL_WINDOW_RESIZABLE);

  SDL_Renderer *renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  if (!renderer || !window) {
    cout << "SDL error" << SDL_GetError() << endl;
  }

  if (TTF_Init() < 0) {
    cout << "ttf error: " << TTF_GetError() << endl;
  }

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
  font = TTF_OpenFont("font.ttf", 48);

  Screen screen = Screen(1000, 550, 350, 120, renderer);

  smallFont = TTF_OpenFont("JetBrainsMono.ttf", 28);
  bool running = true;
  SDL_Event e;

  // TEXTURES ----------------------------------------
  // MAIN HEADER TEXTURES

  SDL_Texture *headerTexture = nullptr;

  SDL_Texture *currencyTexture = nullptr;
  // TEXTURES ----------------------------------------

  // RECTS --------------------------------------------------
  // MAIN HEADER RECT

  SDL_Rect headerRect = {WIDTH / 2 - 300, 30, 600, 80};
  SDL_Rect currencyRect = {WIDTH - 150, 30, 150, 40};

  // RECTS --------------------------------------------------

  SDL_Color white = {255, 255, 255, 255};
  SDL_Color black = {0, 0, 0, 255};

  int textW = 36, textH = 36;
  headerTexture =
      createTextTexture(renderer, font, "CodeReaper", black, textW, textH);
  headerRect.w = textW;
  headerRect.h = textH;

  tiles.push_back(new Tile(smallFont, "Home", 40, 30, 100, 40, renderer));
  tiles.push_back(new Tile(smallFont, "Todo", 40, 80, 100, 40, renderer));
  Text text = Text(renderer);
  Pane pane = Pane(tiles, renderer);
  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) {
        running = false;
      }

      screen.update(e, text);
      pane.update(e, screen);

      if (e.type == SDL_WINDOWEVENT &&
          e.window.event == SDL_WINDOWEVENT_RESIZED) {
        WIDTH = e.window.data1;
        HEIGHT = e.window.data2;
      }
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    SDL_RenderFillRect(renderer, &headerRect); // destination rect
    headerRect.x = WIDTH / 2 - headerRect.w / 2;
    SDL_RenderCopy(renderer, headerTexture, nullptr, &headerRect);
    if (currencyTexture)
      SDL_DestroyTexture(currencyTexture);
    currencyTexture =
        createTextTexture(renderer, smallFont, to_string(seconds_left_in_day()),
                          white, textW, textH);
    currencyRect.w = textW;
    currencyRect.h = textH;

    pane.render();

    screen.render(text);
    SDL_RenderCopy(renderer, currencyTexture, nullptr, &currencyRect);
    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  if (headerTexture) {

    SDL_DestroyTexture(headerTexture);
  }

  TTF_Quit();

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
