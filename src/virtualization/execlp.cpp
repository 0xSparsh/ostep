#include <iostream>
#include <unistd.h>

int main() {
    execlp(
        "ls",
        "ls",
        "-l",
        nullptr
    );

    perror("execlp");
    return 1;
}