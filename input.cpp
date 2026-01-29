#include "input.h"
#include <SDL2/SDL_keycode.h>

InputField::InputField(int x, int y, int w, int h) { box = {x, y, w, h}; }

InputField::InputField() {}

std::string InputField::getValue() { return value; }

void InputField::handleEvent(const SDL_Event &e, Text &textRenderer) {
  if (e.type == SDL_MOUSEBUTTONDOWN) {
    int mx = e.button.x;
    int my = e.button.y;

    focused = mx >= box.x && mx <= box.x + box.w && my >= box.y &&
              my <= box.y + box.h;

    if (focused)
      SDL_StartTextInput();
    else
      SDL_StopTextInput();
  }

  if (!focused)
    return;

  if (e.type == SDL_TEXTINPUT) {
    value += e.text.text;
  }

  if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_BACKSPACE &&
      !value.empty() && !e.key.repeat) {
    value.pop_back();
  }
}
void InputField::render(SDL_Renderer *renderer, Text &textRenderer) {
  SDL_SetRenderDrawColor(renderer, focused ? 180 : 120, focused ? 180 : 120,
                         focused ? 180 : 120, 255);
  SDL_RenderFillRect(renderer, &box);

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderDrawRect(renderer, &box);

  if (!value.empty()) {
    SDL_Color black = {0, 0, 0, 255};
    int textY = box.y + (box.h / 2) - 10;
    textRenderer.render(value, black, box.x + 10, textY - 10, 12, 12);
  }
}
