#include <iostream>

#include "parser.hpp"
#include "tokenizer.hpp"


std::optional<Command> parse(const std::vector<Token> &tokens) {
    Command cmd;
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const Token &tok = tokens.at(i);

        if (tok.type == TokenType::word) {
            cmd.args.push_back(tok.value);
        } else if (tok.type == TokenType::redirect_out || tok.type == TokenType::append_out) {
            if (i + 1 >= tokens.size() || tokens[i + 1].type != TokenType::word) {
                std::cerr << "xsh: syntax error/unexpected token" << std::endl;
                return std::nullopt;
            }
            cmd.output_file = tokens[++i].value;
            cmd.append = (tok.type == TokenType::append_out);
        } else if (tok.type == TokenType::redirect_in) {
            if (i + 1 >= tokens.size() || tokens[i + 1].type != TokenType::word) {
                std::cerr << "xsh: syntax error/unexpected token" << std::endl;
                return std::nullopt;
            }
            cmd.input_file = tokens[++i].value;
        }
    }
    return cmd;
}
