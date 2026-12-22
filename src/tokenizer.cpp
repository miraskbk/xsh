#include "tokenizer.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <sstream>


std::vector<std::string> tokenize(const std::string &input) {
    std::vector<std::string> words;
    std::string curr_str;
    bool in_quotes = false;

    for (char c: input) {
        if (c == '"') {
            in_quotes = !in_quotes;
        } else if (c == ' ' && !in_quotes) {
            if (!curr_str.empty()) {
                words.push_back(curr_str);
                curr_str.clear();
            }
        } else {
            curr_str += c;
        }
    }
    if (in_quotes) {
        std::cerr << "xsh: unclosed quote" << std::endl;
        return {};
    }

    if (!curr_str.empty()) {
        words.push_back(curr_str);
    }

    return words;
}
