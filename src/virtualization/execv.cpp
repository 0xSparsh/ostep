#include <iostream>
#include <unistd.h>

int main() {
    char arg0[] = "ls";
    char arg1[] = "-l";

    char* args[] = {
        arg0,
        arg1,
        nullptr
    };

    execv("/bin/ls", args);

    perror("execv");

    return 1;
}