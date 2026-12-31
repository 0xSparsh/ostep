#include <iostream>
#include <unistd.h>

int main() {
    char arg0[] = "ls";
    char arg1[] = "-l";

    char* argv[] = {
        arg0,
        arg1,
        nullptr
    };

    execvp("ls", argv);

    perror("execvp");
    return 1;
}