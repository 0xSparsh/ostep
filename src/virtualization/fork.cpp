#include <iostream>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    std::cout << pid << "\t";

    if(pid == 0) {
        std::cout << "Child process\n";
    }
    else if(pid > 0) {
        std::cout << "Parent process\n";
    }
    else{
        std::cerr << "fork failed\n";
    }

    return 0;
}