#include <iostream>
#include <csignal>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if(pid == 0) {
        while(true) {
            sleep(1);
        }
    }

    else if(pid > 0) {
        sleep(2);
        kill(pid, SIGKILL);
    }
}