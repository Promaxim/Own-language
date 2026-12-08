#include<iostream>
#include<string>
#include<SDL3/SDL_main.h>
#include<SDL3/SDL.h>

std::pair<std::string, std::string> enter(std::string input, std::string upper_text){
    std::string result = "Still working on";
    if (input == "clear"){ upper_text.clear();}
    return {result, upper_text};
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
    
    std::string typed_text; // test being typed
    std::string main_text;  // line being typed on
    std::string upper_text;  // text above typing area
    std::string output;   
    bool running = true;  // if running
    bool ouputed = true;  // if enter is pressed or not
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
                    std::tie(output, upper_text) = enter(typed_text, upper_text);
                    upper_text =  main_text + output + '\n';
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

        main_text = upper_text + "\n" + prompt_symbol + typed_text + cursor;

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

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
