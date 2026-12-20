#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <string>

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

        std::cout << input << std::endl;
    }


    return 0;
}
