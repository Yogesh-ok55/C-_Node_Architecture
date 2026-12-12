
#include <iostream>
#include <thread>
#include <atomic>

class data {
public:
    int arr[10];

    std::atomic<int> count{0}; 
    std::atomic<int> iter{0};

    void add() {
        while (true) {
            int write = count.load(std::memory_order_relaxed);
            int next = (write + 1) % 10;

            // Buffer full
            if (next == iter.load(std::memory_order_acquire)) {
                continue;
            }

            // Write data
            arr[write] = 10;

            // Publish written data
            count.store(next, std::memory_order_release);
        }
    }

    void consume() {
        while (true) {
            int read = iter.load(std::memory_order_relaxed);

            // Buffer empty
            if (read == count.load(std::memory_order_acquire)) {
                continue;
            }

            // Read data
            std::cout << arr[read] << std::endl;

            iter.store((read + 1) % 10,
                       std::memory_order_release);
        }
    }
};

int main() {
    data d1, d2, d3, d4, d5;

    std::thread t1(&data::add, std::ref(d1));
    std::thread t2(&data::add, std::ref(d2));
    std::thread t3(&data::add, std::ref(d3));
    std::thread t4(&data::add, std::ref(d4));
    std::thread t5(&data::add, std::ref(d5));

    while (true) {
        d1.consume();
        d2.consume();
        d3.consume();
        d4.consume();
        d5.consume();
    }

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();

    return 0;
}
