#include<iostream>
#include<sstream>
#include<string>
#include<fstream>
#include<vector>

enum class TokenType{
    INT_LIT,
    FLOAT_LIT,
    STRING_LIT,
    
    KW_IF,
    KW_ELSE,
    P_SEMICOLON,
    P_L_PARANTHESES,
    P_R_PARANTHESES,

    END_OF_FILE
};

struct Token{
    TokenType token_type;
    std::string value;
};

class Lexer{
    private:
        const std::string& file_data;
        size_t cursor = 0;

        char peek() const{
            if (cursor >= file_data.size()){
                return '\0';
            }
            return file_data[cursor];
        }

        char advance(){
            if (cursor < file_data.size()){
                return file_data[cursor++];
            }
            return '\0';
        }

    public:
        std::vector<Token> result_data;
        explicit Lexer(const std::string& data) : file_data(data) {}

        Token string(char quote){
            advance();
            std::string string_val;
            while (peek() != quote && peek() != '\0'){
                string_val += peek();
                advance();
            }
            advance();
            return {TokenType::STRING_LIT, string_val};
        }

        Token integer(){
            std::string num_str;
            while (peek() >= '0' && peek() <= '9'){
                num_str += peek();
                advance();
            }
            return {TokenType::INT_LIT, num_str};
        }
        
        void tokenize(){
            while(cursor < file_data.size()){
                char current = peek();
                
                if (current == ' ' || cursor == '\t' || cursor == '\n' || cursor == '\r'){
                    advance();
                }
                
                else if (current >= '0' && current <= '9'){
                    result_data.push_back(integer());
                }

                else if (current == 'i'){
                    advance();
                    if(peek() == 'f'){
                        advance();
                        result_data.push_back({TokenType::KW_IF, "if"});
                    }
                }

                else if (current == '"' || current == '\''){
                    result_data.push_back(string(current));
                } else{
                    switch(current){
                        case '(': advance(); result_data.push_back({TokenType::P_L_PARANTHESES, "("}); break;
                        case ')': advance(); result_data.push_back({TokenType::P_R_PARANTHESES, ")"}); break;
                        case ';': advance(); result_data.push_back({TokenType::P_SEMICOLON, ";"}); break;
                        default: advance(); break;
                    }
                }
            }
            result_data.push_back({TokenType::END_OF_FILE, "EOF"});
        }
};

int main(){
    std::string file_data;
    std::ifstream file("testing.am");

    if (!file.is_open()) { std::cerr << "Cannot open file\n"; return 1; }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file_data = buffer.str();
    file.close();

    std::cout << file_data;
    Lexer lexer(file_data);
    lexer.tokenize();
    for (const auto& tok : lexer.result_data) {
        std::cout << "Token Type: " << static_cast<int>(tok.token_type) << " | Value: '" << tok.value << "' \n";
    }
    return 0;
}
