#include "Screen.h"
#include <SDL2/SDL.h>
#include <algorithm>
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
  arrowCursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
  handCursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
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

  int mouseX, mouseY;

  SDL_GetMouseState(&mouseX, &mouseY);

  bool nowHovering =
      mouseX >= addBtnRect.x && mouseX <= addBtnRect.x + addBtnRect.w &&
      mouseY >= addBtnRect.y && mouseY <= addBtnRect.y + addBtnRect.h;

  if (nowHovering && !isHovering) {
    SDL_SetCursor(handCursor);

    isHovering = true;
  }

  else if (!nowHovering && isHovering) {
    SDL_SetCursor(arrowCursor);
    isHovering = false;
  }

  if (e.type == SDL_MOUSEBUTTONDOWN && nowHovering) {
    cout << "button clicked" << endl;
    if (find(tasks.begin(), tasks.end(), inputField.getValue()) !=
        tasks.end()) {
      cout << "You already have that task!" << endl;
    } else {
      tasks.push_back(inputField.getValue());
    }
  }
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
    addBtnRect = {950, 150, 120, 40};

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &addBtnRect);

    text.render("Add", white, addBtnRect.x + 30, addBtnRect.y, 30, 30);

    int textXPos = 400;
    int textYPos = 200;

    int xThrashhold = 0;
    int yThrashold = 20;

    if (!tasks.empty()) {
      for (auto &item : tasks) {
        text.render(item, white, textXPos + xThrashhold, textYPos + yThrashold,
                    20, 20);

        yThrashold += 40;
      }
    }
  }
}
