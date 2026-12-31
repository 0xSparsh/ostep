#include <unistd.h>
#include <cstdio>

int main() {

    char arg0[] = "env";

    char* args[] = {
        arg0,
        nullptr
    };

    char env1[] = "MY_VARIABLE=Hello";
    char env2[] = "PATH=/bin:/usr/bin";

    char* env[] = {
        env1,
        env2,
        nullptr
    };

    execve(
        "/usr/bin/env",
        args,
        env
    );

    perror("execve");

    return 1;
}