#include "tokenizer.hpp"


#include <string>
#include <vector>
#include <sstream>


std::vector<std::string> tokenize(const std::string &input) {
    std::istringstream iss(input);
    std::string indiv_word;

    std::vector<std::string> output;

    while (iss >> indiv_word) {
        output.push_back(indiv_word);
    }


    return output;
}
