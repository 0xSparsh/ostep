#include <iostream>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    pid_t  pid = fork();
    pthread_t t1;

    if(pid == 0) {
        std::cout << "Child is working\n";
        sleep(2);
        return 0;
    }

    if(pid > 0) {
        int status;

        // waitpid blocks parent process until the child terminates.
        waitpid(pid, &status, 0);

        if(WIFEXITED(status)) {
            std::cout << "Child exit code: "
                      << WEXITSTATUS(status)
                      << '\n';
        }
    }
}