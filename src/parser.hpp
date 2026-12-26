#pragma once
#include <vector>
#include <string>
#include <optional>

#include "tokenizer.hpp"


struct Command {
    std::vector<std::string> args;
    std::optional<std::string> input_file;
    std::optional<std::string> output_file;
    bool append = false;

};


std::optional<std::vector<Command>> parse(const std::vector<Token>& tokens);