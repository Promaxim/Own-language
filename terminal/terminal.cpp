#include<iostream>
#include<string>
#include<SDL3/SDL_main.h>
#include<SDL3/SDL.h>

std::string enter(std::string input){
    std::string result = "still in progress";
    return result;
}

int main(int argc, char *argv[]) {
    // variables that can be changed if necessary:
    std::string cursor = "_";
    std::string prompt_symbol = "$ ";


    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    
    if (!SDL_CreateWindowAndRenderer("Hello World", 320, 240, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        std::cerr << "Window/Renderer creation failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }
    SDL_StartTextInput(window);
    
    std::string typed_text;
    std::string main_text;
    std::string output;
    bool running = true;
    bool output_pressed = false;
    SDL_Event event;

    while (running){
        while (SDL_PollEvent(&event)){
            if (event.type == SDL_EVENT_QUIT){ running = false;}
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE){
                    running = false;
                }
                else if (event.key.key == SDLK_BACKSPACE && !typed_text.empty()){
                    typed_text.pop_back();
                }
                else if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER){
                    std::cout << enter(typed_text) << std::endl;
                    output = enter(typed_text);
                    output_pressed = true;
                }
                else if ((event.key.mod & SDL_KMOD_CTRL) != 0 && event.key.key == SDLK_C){
                    typed_text.clear();
                }
            }
            if (event.type == SDL_EVENT_TEXT_INPUT){
                if (event.text.text){
                    typed_text += event.text.text; 
                }
            }
        }
        if (!output_pressed){ 
            main_text = prompt_symbol + typed_text + cursor;
        }

        else { 
            main_text = output; 
            output_pressed = false;
        }

        SDL_SetRenderDrawColor(renderer, 123, 234, 214, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 45, 76, 255);

        float old_scale_x = 1.0f, old_scale_y = 1.0f;
        SDL_GetRenderScale(renderer, &old_scale_x, &old_scale_y);

        float scale = 2.0f;
        float x = 40.0f;
        float y = 40.0f;

        SDL_SetRenderScale(renderer, scale, scale);
        SDL_RenderDebugText(renderer, x / scale, y / scale, main_text.c_str());
        SDL_SetRenderScale(renderer, old_scale_x, old_scale_y);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
