#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;
static TTF_Font *font = NULL;

char Usertext[1024] = ">";
bool text_input_complete = false;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]){

  SDL_Color color = {255, 255, 255, SDL_ALPHA_OPAQUE};
  SDL_Surface *text;

  if (!SDL_CreateWindowAndRenderer("Hello World", 800, 600, 0, &window, &renderer)) {
    SDL_Log("Couldn't create window and renderer: %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!SDL_StartTextInput(window)) {
    SDL_Log("Couldn't start text input: %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!TTF_Init()) {
    SDL_Log("Couldn't initialize SDL_tff: %s\n: ", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  font = TTF_OpenFont("fonts/Goldman_Regular.ttf", 18.0f);
  
  if (!font) { 
    SDL_Log("Couldn't open font: %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  text = TTF_RenderText_Blended(font, Usertext, 0, color);

  if (text) {
    texture = SDL_CreateTextureFromSurface(renderer, text);
    SDL_DestroySurface(text);
  }

  if (!texture) {
    SDL_Log("Couldn't create text: %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {

  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  
  SDL_Event e = *event;

  if (e.type == SDL_EVENT_KEY_DOWN) {
    if (e.key.key == SDLK_ESCAPE || e.key.key == SDLK_RETURN) {
      SDL_StopTextInput(window);
      text_input_complete = true;
    }
    
  } else if (e.type == SDL_EVENT_TEXT_INPUT) {
      SDL_strlcat(Usertext, e.text.text, sizeof(Usertext));
    }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {

  int w = 0, h = 0;
  SDL_FRect dst;
  const float scale = 1.0f;

  SDL_GetRenderOutputSize(renderer, &w, &h);
  SDL_SetRenderScale(renderer, scale, scale);
  SDL_GetTextureSize(texture, &dst.w, &dst.h);
  dst.x = 10;
  dst.y = 10;

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, texture, NULL, &dst);
  SDL_RenderPresent(renderer);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result){

  if (font) {
    TTF_CloseFont(font);
  }

  TTF_Quit();
}
