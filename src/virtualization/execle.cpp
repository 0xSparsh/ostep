#include <unistd.h>
#include <iostream>

int main() {
    char env1[] = "MY_VARIABLE=Hello";
    char env2[] = "PATH=/bin:/usr/bin";

    char* env[] = {
        env1,
        env2,
        nullptr
    };

    execle(
        "/usr/bin/env",
        "env",
        nullptr,
        env
    );

    perror("execle");
    return 1;
}