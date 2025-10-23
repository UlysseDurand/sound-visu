#ifndef mpscqueue_h
#define mpscqueue_h

#include <Arduino.h>
#include <atomic>

template <typename T, size_t SIZE>
class MPSCQueue {
private:
    T buffer[SIZE];
    std::atomic<size_t> tail{0};
    size_t head{0};

public:
    // Producer: returns false if full
    bool push(const T& item) {
        size_t current_tail;
        size_t next_tail;
        do {
            current_tail = tail.load(std::memory_order_relaxed);
            next_tail = (current_tail + 1) % SIZE;
            if (next_tail == head) return false; // full
        } while (!tail.compare_exchange_weak(current_tail, next_tail,
                                             std::memory_order_release,
                                             std::memory_order_relaxed));
        buffer[current_tail] = item;
        return true;
    }

    // Consumer: returns false if empty
    bool pop(T& item) {
        if (head == tail.load(std::memory_order_acquire)) return false; // empty
        item = buffer[head];
        head = (head + 1) % SIZE;
        return true;
    }
};

#endif