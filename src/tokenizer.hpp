#pragma once

#include <string>
#include <vector>

enum class TokenType {
    word,
    pipe,
    redirect_out,
    append_out,
    redirect_in
};


struct Token {
    TokenType type;
    std::string value;
};


std::vector<Token> tokenize(const std::string &input);
