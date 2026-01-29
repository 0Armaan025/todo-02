#include "Text.h"
#include "utils.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

Text::Text(SDL_Renderer *myRenderer) {
  renderer = myRenderer;
  font = TTF_OpenFont("font.ttf", 36);

  if (!font) {
    SDL_Log("Font load failed: %s", TTF_GetError());
  }

  textTexture = nullptr;
}

Text::~Text() {
  if (textTexture) {
    SDL_DestroyTexture(textTexture);
    textTexture = nullptr;
  }

  if (font) {
    TTF_CloseFont(font);
    font = nullptr;
  }
}
void Text::update(const SDL_Event &e) {
  // some stuff here if I want to have
}

void Text::render(string myText, SDL_Color myColor, int xPos, int yPos,
                  int fontW, int fontH) {

  text = myText;
  color = myColor;

  x = xPos;
  y = yPos;

  TTF_SizeText(font, text.c_str(), &fontW, &fontH);
  if (textTexture) {
    SDL_DestroyTexture(textTexture);
    textTexture = nullptr;
  }
  textTexture = createTextTexture(renderer, font, text, color, fontW, fontH);
  textRect = {x, y, fontW, fontH};

  // instead of creating texture every frame, I could shift this stuff to
  // constructor tho, ANYWAYS
  SDL_RenderCopy(renderer, textTexture, nullptr, &textRect);
}
