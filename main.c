#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(){
  SDL_Window *window;
  bool done = false;
  
  SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");
  SDL_Init(SDL_INIT_VIDEO);

  window = SDL_CreateWindow(
    "Minha Janela",
    640,
    480,
    0
  );
  

  if (window == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
    return 1;
  }

  SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

  while (!done) {
    SDL_Event event;
  
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderLine(renderer, 0, 0, 640, 480);
    SDL_RenderPresent(renderer);
    
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT){
        done = true;
      }
    }
  }
  
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  
  SDL_Quit();
  return 0;
}
