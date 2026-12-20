#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <string>
#include <sys/wait.h>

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

        pid_t pid = fork();
        char const *args[] = {"ls", nullptr};

        if (pid < 0) {
            perror("fork failed");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            if (input == "ls") {
                execvp("ls", const_cast<char * const *>(args));
            }
            perror("process failed");
            std::_Exit(1);
        } else {
            wait(NULL);
        }
    }


    return 0;
}
