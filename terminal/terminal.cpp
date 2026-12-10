#include<iostream>
#include<vector>
#include<string>
#include<sstream>
#include<SDL3/SDL_main.h>
#include<SDL3/SDL.h>

std::string enter(std::string& input, bool& running, std::vector<std::string>& lines, std::string& upper_text, std::string& temp_text){
    if (!input.empty() && (lines.empty() || lines.back() != input)){
        lines.push_back(input);
    }
    std::string result = "Still working on";
    if (input == "clear"){ 
        result.clear();
        upper_text.clear();
        temp_text.clear();
    }
    else if (input == "exit"){
        running = false;
    }
    input.clear();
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
    
    std::string typed_text; // test being typed
    std::string main_text;  // line being typed on
    std::vector<std::string> lines; // list containing all the previously used commands
    std::string upper_text;  // text above typing area
    bool running = true;  // if running
    bool ouputed = true;  // if enter is pressed or not
    SDL_Event event;
    int line_num = 0;
    int blinking = 0;
    
    while (running){
        while (SDL_PollEvent(&event)){
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_BACKSPACE && !typed_text.empty()){
                    typed_text.pop_back();
                }

                else if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER){
                    std::string* temp_text = new std::string(prompt_symbol + typed_text);
                    upper_text += *temp_text + "\n\n" + enter(typed_text, running, lines, upper_text, *temp_text) +  "\n\n";
                    line_num = lines.size();
                    delete temp_text;
                    temp_text = nullptr;
                }

                else if ((event.key.mod & SDL_KMOD_CTRL) != 0 && event.key.key == SDLK_C){
                    typed_text.clear();
                }

                else if (event.key.key == SDLK_DOWN){
                    if (!lines.empty() && line_num < (int)lines.size()){
                        ++line_num;
                        if (line_num == (int)lines.size()){
                            typed_text.clear();
                        } else{
                            typed_text = lines[line_num];
                        }
                    }
                }

                else if (event.key.key == SDLK_UP){
                    if (!lines.empty() && line_num > 0){
                        --line_num;
                        typed_text = lines[line_num];
                    }
                }
            }
            if (event.type == SDL_EVENT_TEXT_INPUT){
                if (event.text.text){
                    typed_text += event.text.text; 
                }
            }
        }

        // cursor blinking logic
        if (blinking < 30){
            cursor = "_";
            ++blinking;
        } else if (blinking > 29 && blinking < 61) {
            cursor = "";
            ++blinking;
        } else{
            blinking = 0;
        }
        main_text = upper_text + "\n" + prompt_symbol + typed_text + cursor;

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        float old_scale_x = 1.0f, old_scale_y = 1.0f;
        SDL_GetRenderScale(renderer, &old_scale_x, &old_scale_y);

        // cursor and text moving up or down logic
        std::istringstream iss(main_text);
        std::string line;
        float x = 40.0f;
        float scale = 2.0f;
        float y = 40.0f;
        int text_line = 1;
        int win_w = 0;
        int win_h = 0;
        int row = 10;
        
        SDL_SetRenderScale(renderer, scale, scale);
        while (std::getline(iss, line)){
            SDL_RenderDebugText(renderer, x / scale, (y / scale) + (row * text_line), line.c_str());
            if (SDL_GetWindowSize(window, &win_w, &win_h)){
                if ((y/scale) + (1.2 * row * text_line * scale) >= win_h){
                    y--;
                    std::cout << win_h << "height" << std::endl;
                } else{
                    ++text_line;
                    std::cout << win_h << "never" << 1.2*(y/scale) + (row * text_line * scale) << std::endl;
                }
            }
        }
        SDL_SetRenderScale(renderer, old_scale_x, old_scale_y);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
