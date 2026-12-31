#include <iostream>
#include <unistd.h>

int main() {
    execl(
        "/bin/ls",
        "ls",
        "-l",
        nullptr
    );

    perror("execl");

    return 1;
}