#include <iostream>
#include <unistd.h>
#include <chrono>
#include <thread>

int main() {
    while(true) {
        std::cout << "This is PID: " << getpid() << std::endl;
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }
}