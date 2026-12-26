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

        auto commands = parse(words);

        if (!commands) continue;


        const Command &cmd = commands->front();

        if (cmd.args.empty()) continue;


        if (cmd.args[0] == "exit") {
            break;
        }


        //handle cd

        if (cmd.args[0] == "cd") {
            std::string target;

            if (cmd.args.size() == 1) {
                const char *home = std::getenv("HOME");
                if (!home) {
                    std::cerr << "xsh: HOME not set" << std::endl;
                    continue;
                }

                target = home;
            } else if (cmd.args.size() == 2) {
                target = cmd.args[1];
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
            if (cmd.output_file) {
                int flags = O_WRONLY | O_CREAT | (cmd.append ? O_APPEND : O_TRUNC);
                int fd = open(cmd.output_file->c_str(), flags, 0644);
                if (fd < 0) {
                    perror("xsh: open");
                    std::_Exit(1);
                }
                if (dup2(fd, STDOUT_FILENO) < 0) {
                    perror("xsh: dup2");
                    std::_Exit(1);
                }
                close(fd);
            }

            if (cmd.input_file) {
                int fd = open(cmd.input_file->c_str(), O_RDONLY);
                if (fd < 0) {
                    perror("xsh: open");
                    std::_Exit(1);
                }
                if (dup2(fd, STDIN_FILENO) < 0) {
                    perror("xsh: dup2");
                    std::_Exit(1);
                }
                close(fd);
            }

            std::vector<char *> command;

            for (const auto &word: cmd.args) {
                command.push_back(const_cast<char *>(word.c_str()));
            }
            command.push_back(nullptr);
            execvp(cmd.args[0].c_str(), command.data());
            perror("xsh");
            std::_Exit(1);
        } else {
            wait(NULL);
        }
    }


    return 0;
}
