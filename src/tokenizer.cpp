#include "tokenizer.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <sstream>


std::vector<Token> tokenize(const std::string &input) {
    std::vector<Token> words;
    std::string curr;
    bool in_quotes = false;

    for (std::size_t i = 0; i < input.size(); ++i) {
        char c = input[i];
        if (c == '"') {
            in_quotes = !in_quotes;
        } else if (c == ' ' && !in_quotes) {
            if (!curr.empty()) {
                words.push_back({.type = TokenType::word, .value = curr});
                curr.clear();
            }
        } else if (c == '|' && !in_quotes) {
            if (!curr.empty()) {
                words.push_back({.type = TokenType::word, .value = curr});
                curr.clear();
            }
            words.push_back({.type = TokenType::pipe});
        } else if (c == '>' && !in_quotes) {
            if (!curr.empty()) {
                words.push_back({.type = TokenType::word, .value = curr});
                curr.clear();
            }
            if (i + 1 < input.size() && input[i + 1] == '>') {
                words.push_back({.type = TokenType::append_out});
                ++i;
            } else {
                words.push_back({.type = TokenType::redirect_out});
            }
        } else if (c == '<' && !in_quotes) {
            if (!curr.empty()) {
                words.push_back({.type = TokenType::word, .value = curr});
                curr.clear();
            }

            words.push_back({.type = TokenType::redirect_in});
        } else {
            curr += c;
        }
    }

    if (in_quotes) {
        std::cerr << "xsh: unclosed quote" << std::endl;
        return {};
    }

    if (!curr.empty()) {
        words.push_back({.type = TokenType::word, .value = curr});
    }

    return words;
}
