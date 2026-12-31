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

    execvpe("env", args, env);

    perror("execvpe");

    return 1;
}