#include<iostream>
#include<vector>
#include<string>
#include<sstream>
#include<filesystem>
#include<fstream>
#include<SDL3/SDL_main.h>
#include<SDL3/SDL.h>

struct variables{
    std::string typed_text; // test being typed
    std::vector<std::string> lines; // list containing all the previously used commands
    std::string upper_text;  // text above typing area
    bool running = true;
    std::filesystem::path currentDir =  std::filesystem::current_path(); // path of current working directory
};

std::string enter(variables& state, std::string& temp_text, float& y, float& temp_y){
    std::string result;
    if (!state.typed_text.empty() && (state.lines.empty() || state.lines.back() != state.typed_text)){
        state.lines.push_back(state.typed_text);
    }
    if (state.typed_text == "clear"){ 
        result.clear();
        state.upper_text.clear();
        temp_text.clear();
        y = 40.0f;
        temp_y = 40.0f;
    }
    else if (state.typed_text == "exit"){
        state.running = false;
    }
    else if (state.typed_text == "pwd"){
        result = state.currentDir.string();
    }
    else if (state.typed_text == "sel" || state.typed_text.rfind("sel ", 0) == 0){
        std::string target = (state.typed_text.size() > 4) ? state.typed_text.substr(4) : "";

        size_t first = target.find_first_not_of(' ');
        target = (first == std::string::npos) ?  "" : target.substr(first);
        
        if (target.empty() || target == "~"){
            const char* home = std::getenv("HOME");
            if (home) target = home;
        }

        std::error_code ec;
        std::filesystem::current_path(target, ec);
        
        if (!ec){
            state.currentDir = std::filesystem::current_path();
        } else{
           result = "sel: '" + target +  "' " + ec.message();
        }
    }
    else if (state.typed_text == "show" || state.typed_text.rfind("show ", 0) == 0){
        std::string target = (state.typed_text.size() > 5) ? state.typed_text.substr(5) : "";

        size_t first = target.find_first_not_of(' ');
        target = (first == std::string::npos) ? "" : target.substr(first);

        std::filesystem::path dir;
        if (target.empty()){
            dir = state.currentDir;
        } else{
            dir = target;
        }
        
        std::error_code ec;
        auto it = std::filesystem::directory_iterator(dir, ec);
        if (!ec){
            for (const auto& entry : it){
                if (std::filesystem::is_directory(entry)){
                    result += "[dir] "+ entry.path().filename().string() + '\n';
                }
                else if (std::filesystem::is_regular_file(entry)){
                    result += "[file] "+ entry.path().filename().string() + '\n';
                }
                else{
                    result += "[other] "+ entry.path().filename().string() + '\n';
                } 
            }
        } else{
            result = "show: '" + target + "' " + ec.message();
        }
    }
    else if ( state.typed_text.rfind("del ", 0) == 0){
        std::string target = (state.typed_text.size() > 4) ? state.typed_text.substr(4) : "";

        size_t first = target.find_first_not_of(' ');
        target = (first == std::string::npos) ? "" : target.substr(first);
        
        std::error_code ec;
        bool active = std::filesystem::is_directory(target, ec);
        if (target == "."){
            result = "del: cannot delete the same directory you are in please go back first";
        }
        else if (target == ""){
            result = "del: connot delete nothing";
        }
        else if (active){
            std::filesystem::remove_all(target, ec);
        } else{
            std::filesystem::remove(target, ec);
        }

        if (ec){
            result = "del: '" + target + "' " + ec.message();
        }
    }
    else if ( state.typed_text.rfind("makefile ", 0) == 0){
        std::string target = (state.typed_text.size() > 9) ? state.typed_text.substr(9) : "";
        
        size_t first = target.find_first_not_of(' ');
        target =  (first == std::string::npos) ? "" : target.substr(first);

        std::filesystem::path filePath = target;
        std::ofstream file(filePath);

        if (file.is_open()){
            file.close();
        } else{
            result = "makefile: error creating file";
        }
    }
    else if (state.typed_text.rfind("makefolder ", 0) == 0) {
        std::string target = (state.typed_text.size() > 11) ? state.typed_text.substr(11) : "";

        size_t first = target.find_first_not_of(' ');
        target = (first == std::string::npos) ? "" : target.substr(first);

        std::error_code ec;
        bool created = std::filesystem::create_directories(target, ec);
        
        if (ec){
            result = "makefolder: '" + target + "' " + ec.message();
        } else if (!created){
            result = "makefolder: '" + target + "' already exists";
        }
    }
    else if (state.typed_text.rfind("read ", 0) == 0){
        std::string target = (state.typed_text.size() > 5) ? state.typed_text.substr(5) : "";

        size_t first = target.find_first_not_of(' ');
        target = (first == std::string::npos) ? "" : target.substr(first);

        std::error_code ec;
        if (!std::filesystem::exists(state.currentDir / target, ec)){
            if (ec){
                result = "read: '" + target + "' " + ec.message();
            }
        }
        std::filesystem::path filePath = target;
        std::ifstream file(filePath);

        if (file.is_open()){
            std::stringstream buffer;
            buffer << file.rdbuf();
            result = buffer.str();
            file.close();
        } else{
            result = "read: '" + target + "' could not open file";
        }
    }
    else if (state.typed_text == "help"){
       result = "There are some terminal commands you should know. For now it has less i will keep adding it. This is my termianl so it contains command that are beginner friendly. Here are some of it:\n\nclear: It clears your screen.\nshow <destination>: shows all files and folders of that destination(you can leave destination blank if want to see files of same directory).\nsel <destination>: gets you to an destinated folder. No destination mean home directory.\nexit: exits terminal.\ndel <destination>: delete the file or folder. Complete wipes out folder too.\npwd: shows your current working directory.\nmakefile <destination/name>: create a file in given directory or destination given. It only take directories from the folder you are in. for eg, typing /home/home/makefile.txt will result in error if you are at /home.\nmakefolder <destination/name>: creates a folder in given directory or destination given. It only take directories from the folder you are in. Rember it can create multiple folders at one. for eg, command hi/hello/howareyou will create all these three directories.\nread <destination>: reads a file and tell what's inside it.\nhelp: tells all commands";
    }
    else{
        result = "unknown command: " + state.typed_text;
    }
    state.typed_text.clear();
    return result;
}


int main(int argc, char *argv[]) {
    variables state;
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
    
    bool ouputed = true;  // if enter is pressed or not
    SDL_Event event;
    int line_num = 0;
    int blinking = 0;
    float y = 40.0f;
    float temp_y = y;

    while (state.running){
        while (SDL_PollEvent(&event)){
            if (event.type == SDL_EVENT_QUIT){
                state.running = false;
            }
            if (event.type == SDL_EVENT_MOUSE_WHEEL){
                y += 10 * event.wheel.y;
                if (y > 40.0f) y = 40.0f;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                y = temp_y;
                if (event.key.key == SDLK_BACKSPACE && !state.typed_text.empty()){
                    state.typed_text.pop_back();
                }

                else if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER){
                    std::string temp_text = prompt_symbol + state.typed_text;
                    std::string out = enter(state, temp_text, y, temp_y);
                    if(!temp_text.empty()){
                        state.upper_text += temp_text + "\n\n" + out +  "\n";
                    }
                    line_num = state.lines.size();
                }

                else if ((event.key.mod & SDL_KMOD_CTRL) != 0 && event.key.key == SDLK_C){
                    state.typed_text.clear();
                }

                else if (event.key.key == SDLK_DOWN){
                    if (!state.lines.empty() && line_num < (int)state.lines.size()){
                        ++line_num;
                        if (line_num == (int)state.lines.size()){
                            state.typed_text.clear();
                        } else{
                            state.typed_text = state.lines[line_num];
                        }
                    }
                }

                else if (event.key.key == SDLK_UP){
                    if (!state.lines.empty() && line_num > 0){
                        --line_num;
                        state.typed_text = state.lines[line_num];
                    }
                }
            }
            if (event.type == SDL_EVENT_TEXT_INPUT){
                if (event.text.text){
                    state.typed_text += event.text.text; 
                }
            }
        }

        // cursor blinking logic
        if (blinking < 15){
            cursor = "_";
            ++blinking;
        } else if (blinking >= 15 && blinking < 30) {
            cursor = "";
            ++blinking;
        } else{
            blinking = 0;
        }
        std::string main_text = state.upper_text + "\n" + prompt_symbol + state.typed_text + cursor;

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
        int text_line = 1;
        int win_w = 0;
        int win_h = 0;
        int row = 10;
        bool win_height = SDL_GetWindowSize(window, &win_w, &win_h);

        SDL_SetRenderScale(renderer, scale, scale);

        while (std::getline(iss, line)){
            SDL_RenderDebugText(renderer, x / scale, (y / scale) + (row * text_line), line.c_str());
            if (win_height){
                if (y + 50 + (row * text_line * scale) >= win_h){
                    --y;
                    temp_y = y;
                } else{
                    ++text_line;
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
