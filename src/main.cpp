/*https://llvm.org/docs/tutorial/MyFirstLanguageFrontend/LangImpl01.html*/
#include <print>
#include <string>
#include <vector>

using std::print, std::println;

enum class Token {
    eof_ = 1,
    def_ = 2,
    if_ = 3,
    else_ = 4,
    then_ = 5,
    extern_ = 6,
    plus_ = 7,
    minus_ = 8,
    le_ = 9,
    ge_ = 10,
    numeric_ = 11,
};

std::vector<std::string> split_whitespace(std::string code) {
    std::vector<std::string> words;
    size_t idx = 0;
    while (idx < code.size()) {
        std::string word;
        while (idx < code.size() && (code[idx] != '\n' && code[idx] != ' ')) {
            word += code[idx];
            ++idx;
        }
        if (word.size() > 0) {
            // println("{} ({})", word, word.size());
            words.push_back(word);
        }
        ++idx;
    }
    return words;
}

int main() {
    std::string code = R"(
def fib(x)
  if x < 3 then
    1
  else
    fib(x-1)+fib(x-2)
)";
    std::vector<std::string> words = split_whitespace(code);
    std::vector<Token> tokens;
    tokens.resize(words.size());

    size_t idx = 0;
    while (idx < words.size()) {
        std::string word = words[idx];
        // Keyword parsing
        if (word == "def") {
            tokens.push_back(Token::def_);
        } else if (word == "if") {
            tokens.push_back(Token::if_);
        } else if (word == "else") {
            tokens.push_back(Token::else_);
        } else if (word == "then") {
            tokens.push_back(Token::then_);
        } else if (word == "extern") {
            tokens.push_back(Token::extern_);
        }

        ++idx;
    }
}