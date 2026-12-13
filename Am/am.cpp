#include<iostream>
#include<sstream>
#include<string>
#include<fstream>

enum class TokenType{
    INT_LIT,
    FLOAT_LIT,
    STRING_LIT,
    
    KW_IF,
    KW_ELSE,
    KW_SEMICOLON,
    KE_L_PARANTHESES,
    KW_R_PARANTHESES
};

struct Token{
    enum TokenType token_type;
};

class Lexer{
    private:
        std::string& file_data;
    public:
        std::string result;
        std::vector<std::string> result_vector;
        int size = file_data.size();
        int cursor = 0;
        int pos = file_data.at(cursor);
        Token token;
        void advance(){
            if (cursor < size()){
                ++cursor;
            }
            else{
                return '\0';
                exit(0);
            }
        }
        void integer(){
            if (pos : number){
                token_type.INT_LIT;
            }
};

int main(){
    std::string file_data;
    std::ifstream file("testing.am");

    std::stringstream buffer;
    buffer << file.rdbuf();
    file_data = buffer.str();
    file.close();

    Lexer lexer;

    std::cout << file_data;
    return 0;
}
