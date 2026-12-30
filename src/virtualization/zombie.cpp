#include <unistd.h>
#include <iostream>

int main() {
    pid_t pid = fork();

    // The child process doesnot have a pid of 0.
    // Its pid is a positive number assigned by the OS.
    // The 0 is simply the value that fork() returns to the child to let it know it is the child process.

    if(pid == 0) {
        std::cout << "Child exiting\n";
        return 0;
    }

    if(pid > 0) {
        std::cout << "Parent PID: " << getpid() << '\n';
        std::cout << "Child PID: " << pid << '\n';

        sleep(20);
    }
    return 0;
}