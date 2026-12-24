#include <iostream>
#include <unistd.h>

int main(int argc, char* argv[]) {
    int x = 100;
    int* ptr = &x;

    std::cout << "PID: " << getpid() << std::endl;
    std::cout << "Value of x: " << x << std::endl;
    std::cout << "Address of x: " << static_cast<void*>(ptr) << std::endl;
    
    while(true) {
        x++;

        std::cout << "Current Value: " << x << std::endl;

        sleep(1);
    }

    return 0;
}