#include <iostream>
#include <thread>
#include <atomic>
#include <cstdlib>

std::atomic<long long> counter{0};

void worker(long long loops) {
    for(long long i = 0; i < loops; ++i) {
        counter.fetch_add(1, std::memory_order_relaxed);
    }
}

int main(int argc, char* argv[]) {
    if(argc != 2) {
        std::cerr << "Usage: ./threads <loops>\n";
        return 1;
    }

    long long loops = std::atoll(argv[1]);

    std::cout << "Initial counter: " << counter.load() << std::endl;

    std::thread t1(worker, loops);
    std::thread t2(worker, loops);

    t1.join();
    t2.join();

    std::cout << "Final Counter: " << counter.load() << std::endl;

    return 0;
}