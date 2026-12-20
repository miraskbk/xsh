#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <string>
#include <sys/wait.h>

#include "tokenizer.hpp"

int main(int argc, char **argv) {
    std::string input;


    while (true) {
        std::cout << "xsh> " << std::flush;
        if (!std::getline(std::cin, input)) {
            std::cout << std::endl;
            break;
        }

        if (input.empty()) {
            continue;
        }
        if (input == "exit") {
            break;
        }


        auto words = tokenize(input);

        if (words.empty()) {
            continue;
        }

        pid_t pid = fork();


        if (pid < 0) {
            perror("fork failed");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            std::vector<char *> command;

            for (const auto &word: words) {
                command.push_back(const_cast<char *>(word.c_str()));
            }
            command.push_back(nullptr);
            execvp(words[0].c_str(), command.data());
            perror("No such file or directory");
            std::_Exit(1);
        } else {
            wait(NULL);
        }
    }


    return 0;
}
