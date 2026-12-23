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
    P_L_CURL_BRACKET,
    P_R_CURL_BRACKET,
    P_L_PARANTHESES,
    P_R_PARANTHESES,

    OP_EQUAL,
    OP_DOUBLE_EQUAL,

    IDENTIFIER,

    END_OF_FILE
};

struct Token{
    TokenType token_type;
    std::string value;
    size_t line;
    size_t place;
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
                char_num++;
                return file_data[cursor++];
            }
            return '\0';
        }

    public:
        std::vector<Token> result_data;
        size_t char_num = 0;
        size_t line_num = 1;
        explicit Lexer(const std::string& data) : file_data(data) {};

        Token string(char quote){
            advance();
            std::string string_val;
            bool completed = false;
            while (peek() != quote && peek() != '\0'){
                string_val += advance();
            }
            if (peek() == quote){
                completed = true;
            }
            advance();
            return {TokenType::STRING_LIT, string_val, line_num, char_num};
        }

        Token identifier(){
            std::string iden_val;
            while (peek() != ' '){
                iden_val += advance();
            }
            return {TokenType::IDENTIFIER, iden_val, line_num, char_num};
        }

        Token integer(){
            std::string num_str;
            while (peek() >= '0' && peek() <= '9'){
                num_str += advance();
            }
            if (peek() == '.'){
                num_str += advance();
                while (peek() >= '0' && peek() <= '9'){
                    num_str += advance();
                }
                return {TokenType::FLOAT_LIT, num_str, line_num, char_num};
            }
            return {TokenType::INT_LIT, num_str, line_num, char_num};
        }
        
        void tokenize(){
            while(cursor < file_data.size()){
                char current = peek();
                
                if (current == '\n'){
                    line_num += 1;
                    char_num = 0;
                    advance();
                }
                else if (current == ' ' || current == '\t' || current == '\r'){
                    advance();
                }
                else if (current == '~'){
                    while(peek() != '\n'){
                        advance();
                        ++line_num;
                    }
                }
                else if ((current >= '0' && current <= '9') || current == '.'){
                    result_data.push_back(integer());
                }
                else if (current == 'i'){
                    advance();
                    if(peek() == 'f'){
                        advance();
                        result_data.push_back({TokenType::KW_IF, "if", line_num, char_num});
                    }
                }
                else if (current == '='){
                    advance();
                    if (peek() == '='){
                        result_data.push_back({TokenType::OP_DOUBLE_EQUAL, "==", line_num, char_num});
                        advance();
                    } else{
                        result_data.push_back({TokenType::OP_EQUAL, "=", line_num, char_num});
                    }
                }
                else if (current == '"' || current == '\''){
                    result_data.push_back(string(current));
                } else{
                    switch(current){
                        case '(': advance(); result_data.push_back({TokenType::P_L_PARANTHESES, "(", line_num, char_num}); break;
                        case ')': advance(); result_data.push_back({TokenType::P_R_PARANTHESES, ")", line_num, char_num}); break;
                        case '{': advance(); result_data.push_back({TokenType::P_L_CURL_BRACKET, "{", line_num, char_num}); break;
                        case '}': advance(); result_data.push_back({TokenType::P_R_CURL_BRACKET, "{", line_num, char_num}); break;
                        case ';': advance(); result_data.push_back({TokenType::P_SEMICOLON, ";", line_num, char_num}); break;
                        default: result_data.push_back(identifier()); break;
                    }
                }
            }
            result_data.push_back({TokenType::END_OF_FILE, "EOF", line_num, char_num});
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
        std::cout << "Token Type: " << static_cast<int>(tok.token_type) << " | Value: '" << tok.value << "' | Line: '" << tok.line << "' | Place: '" << tok.place << "' \n";
    }
    return 0;
}
