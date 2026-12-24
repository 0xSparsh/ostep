#include <iostream>
#include <thread>
#include <unistd.h>
#include <chrono>

int main(int argc, char* argv[]) {
    if(argc != 2) {
        std::cerr << "Usage: ./cpu <string>\n";
        return 1;
    }

    const char* message = argv[1];

    while(true) {
        std::cout
            << "PID: " << getpid()
            << " Message: " << message
            << std::endl;

        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }
}