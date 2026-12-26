#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <string>
#include <sys/wait.h>
#include <fcntl.h>

#include "tokenizer.hpp"
#include "parser.hpp"

int main(int argc, char **argv) {
    //main loop for getting user input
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


        //get the arguments passed to the shell

        auto words = tokenize(input);


        if (words.empty()) {
            continue;
        }

        auto cmd = parse(words);
        if (!cmd ) continue;

        for (const auto& arg : cmd ->args) {
            std::cout << "arg [" << arg << "]\n";
        }


        continue;

        if (words[0].value == "exit") {
            break;
        }


        //handle cd

        if (words[0].value == "cd") {
            std::string target;

            if (words.size() == 1) {
                const char *home = std::getenv("HOME");
                if (!home) {
                    std::cerr << "xsh: HOME not set" << std::endl;
                    continue;
                }

                target = home;
            } else if (words.size() == 2) {
                target = words[1].value;
            } else {
                std::cerr << "xsh: too many arguments" << std::endl;
                continue;
            }

            if (chdir(target.c_str()) != 0) {
                perror("xsh: cd failed");
            }
            continue;
        }


        //fallthrough to fork to handle processes by copying the shell

        pid_t pid = fork();


        if (pid < 0) {
            perror("fork failed");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            std::vector<char *> command;

            for (const auto &word: words) {
                command.push_back(const_cast<char *>(word.value.c_str()));
            }
            command.push_back(nullptr);
            execvp(words[0].value.c_str(), command.data());
            perror("xsh");
            std::_Exit(1);
        } else {
            wait(NULL);
        }
    }


    return 0;
}
