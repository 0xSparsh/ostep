#include <iostream>
#include <vector>
#include <string>
#include <sstream>

int main() {
    std::string command;

    while(true) {
        std::cout << "$ ";
        std::getline(std::cin, command);

        if(command == "exit") {
            break;
        }

        if(command.empty()) {
            continue;
        }

        std::stringstream ss(command);
        std::string arg;
        std::vector<std::string> args;
        
        while(ss >> arg) {
            args.push_back(arg);
        }

        std::vector<char*> argv;

        for(auto& a : args) {
            argv.push_back(a.data());
        }

        pid_t pid = fork();

        if(pid == -1) {
            perror("fork");
            continue;
        }

        if(pid == 0) {
            execvp(argv[0], argv.data());

            // Only reached if execvp fails
            perror("execvp");
            _exit(127);
        }
        else {
            int status;
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}