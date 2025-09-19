#include <thread>
#include <iostream>
#include <atomic>
#include <chrono>

class VisualSpinlock {
    std::atomic<bool> locked{ false };
public:
    void lock(const std::string& thread_name) {
        std::cout << thread_name << ": Trying to get lock..." << std::endl;

        auto start = std::chrono::high_resolution_clock::now();

        while (locked.exchange(true, std::memory_order_acquire)) {
            // This is the SPINNING part!
            std::cout << thread_name << ": SPINNING... 🌀" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Slow it down so we can see
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        std::cout << thread_name << ": 🎉 GOT LOCK! (waited " << duration.count() << "ms)" << std::endl;
    }

    void unlock(const std::string& thread_name) {
        std::cout << thread_name << ": 🔓 Releasing lock..." << std::endl;
        locked.store(false, std::memory_order_release);
    }
};

VisualSpinlock spin;
int counter = 0;

void thread_func(const std::string& name) {
    for (int i = 0; i < 3; ++i) {  // Just 3 times so output is readable

        spin.lock(name);

        // Simulate some work while holding the lock
        std::cout << name << ": Working... counter = " << counter;
        ++counter;
        std::cout << " -> " << counter << std::endl;

        // Hold the lock for a bit (this makes other threads spin!)
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        spin.unlock(name);

        // Take a small break before trying again
        std::cout << name << ": Taking a break..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    std::cout << name << ": ✅ FINISHED!" << std::endl;
}

int main() {
    std::cout << "🚀 Visual Spinlock Demo!" << std::endl;
    std::cout << "Watch threads spin when they can't get the lock!\n" << std::endl;

    std::thread alice(thread_func, "ALICE");
    std::thread bob(thread_func, "BOB  ");  // Extra space for alignment

    alice.join();
    bob.join();

    std::cout << "\n🏁 Final counter: " << counter << std::endl;
    std::cout << "Notice how threads SPIN when waiting!" << std::endl;

    return 0;
}
